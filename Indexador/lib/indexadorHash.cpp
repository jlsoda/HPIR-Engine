// ═══════════════════════════════════════════════════════════════════════════
//  indexadorHash.cpp
//
//  CAMBIOS NECESARIOS EN OTROS .h ANTES DE COMPILAR:
//
//  2. indexadorInformacion.h — bugs a corregir:
//     · extraerStopWords (en indexadorHash.h): cerr << … falta ";"
//
//  3. indexadorHash.h — en la sección private, declarar el helper:
//         void indexarFichero(const string& ruta, stemmerPorter& stem);
//
//  4. indexadorHash.h — constructor principal: quitar "return 1" (void) y
//     cambiar "this->tok = new Tokenizador(...)" por asignación directa
//     (tok ya es un value-member, no puntero).
// ═══════════════════════════════════════════════════════════════════════════

#include "./../include/indexadorHash.h"
#include <filesystem>
#include <fstream>
#include <sys/stat.h>

namespace fs = std::filesystem;

// ─────────────────────────────────────────────────────────────────────────────
//  HELPERS BINARIOS  (serialización zero-copy)
// ─────────────────────────────────────────────────────────────────────────────

static void wStr(ofstream& o, const string& s) {
    uint32_t n = (uint32_t)s.size();
    o.write(reinterpret_cast<const char*>(&n), sizeof n);
    o.write(s.data(), n);
}
static string rStr(ifstream& i) {
    uint32_t n; i.read(reinterpret_cast<char*>(&n), sizeof n);
    string s(n, '\0'); i.read(s.data(), n);
    return s;
}
template<class T> static void wPOD(ofstream& o, const T& v) {
    o.write(reinterpret_cast<const char*>(&v), sizeof(T));
}
template<class T> static T rPOD(ifstream& i) {
    T v; i.read(reinterpret_cast<char*>(&v), sizeof(T)); return v;
}

// ─────────────────────────────────────────────────────────────────────────────
//  HELPER: fecha de modificación de un fichero
// ─────────────────────────────────────────────────────────────────────────────

static Fecha obtenerFecha(const string& ruta) {
    Fecha f;
    struct stat st{};
    if (stat(ruta.c_str(), &st) != 0) return f;
    tm* t = localtime(&st.st_mtime);
    if (!t) return f;
    f.dia     = t->tm_mday;
    f.mes     = t->tm_mon + 1;
    f.anyo    = t->tm_year + 1900;
    f.hora    = t->tm_hour;
    f.minuto  = t->tm_min;
    f.segundo = t->tm_sec;
    return f;
}

// ─────────────────────────────────────────────────────────────────────────────
//  CONSTRUCTORES / DESTRUCTOR / OPERATOR=
// ─────────────────────────────────────────────────────────────────────────────

IndexadorHash::IndexadorHash(const string& fichStopWords, const string& delimitadores,
                             const bool& detectComp, const bool& minuscSinAcentos,
                             const string& dirIndice, const int& tStemmer,
                             const bool& almPosTerm)
    : tok(delimitadores, detectComp, minuscSinAcentos),
      directorioIndice(dirIndice.empty() ? "." : dirIndice),
      tipoStemmer(tStemmer),
      almacenarPosTerm(almPosTerm),
      ficheroStopWords(fichStopWords)
{
    if (!extraerStopWords(fichStopWords))
        cerr << "AVISO: sin stop words (continuando sin ellas)." << endl;

    // Optimización (doc4): pre-stemmear las stop words una sola vez aquí,
    // así el bucle de indexación solo hace una búsqueda directa.
    if (tipoStemmer != 0 && !stopWords.empty()) {
        stemmerPorter stem;
        unordered_set<string> swStemmed;
        swStemmed.reserve(stopWords.size());
        for (auto sw : stopWords) {           // copia intencionada: la modificamos
            stem.stemmer(sw, tipoStemmer);
            swStemmed.insert(move(sw));
        }
        stopWords = move(swStemmed);
    }
    
}

IndexadorHash::IndexadorHash(const string& directorioIndexacion) {
    if (!RecuperarIndexacion(directorioIndexacion))
        cerr << "Error: no se pudo recuperar la indexación de: "
             << directorioIndexacion << endl;
}

IndexadorHash::IndexadorHash(const IndexadorHash& o)
    : indice(o.indice), indiceDocs(o.indiceDocs),
      informacionColeccionDocs(o.informacionColeccionDocs),
      pregunta(o.pregunta), indicePregunta(o.indicePregunta),
      infPregunta(o.infPregunta), stopWords(o.stopWords),
      ficheroStopWords(o.ficheroStopWords), tok(o.tok),
      directorioIndice(o.directorioIndice),
      tipoStemmer(o.tipoStemmer), almacenarPosTerm(o.almacenarPosTerm)
{}

IndexadorHash::~IndexadorHash() {}

IndexadorHash& IndexadorHash::operator=(const IndexadorHash& o) {
    if (this != &o) {
        indice                   = o.indice;
        indiceDocs               = o.indiceDocs;
        informacionColeccionDocs = o.informacionColeccionDocs;
        pregunta                 = o.pregunta;
        indicePregunta           = o.indicePregunta;
        infPregunta              = o.infPregunta;
        stopWords                = o.stopWords;
        ficheroStopWords         = o.ficheroStopWords;
        tok                      = o.tok;
        directorioIndice         = o.directorioIndice;
        tipoStemmer              = o.tipoStemmer;
        almacenarPosTerm         = o.almacenarPosTerm;
    }
    return *this;
}

// ─────────────────────────────────────────────────────────────────────────────
//  HELPER PRIVADO: indexar un único fichero
//  (reutilizado por Indexar e IndexarDirectorio para evitar duplicar lógica)
// ─────────────────────────────────────────────────────────────────────────────

void IndexadorHash::indexarFichero(const string& rutaDoc, stemmerPorter& stem) {
    if (indiceDocs.count(rutaDoc)) return;   // ya indexado → ignorar

    ifstream fDoc(rutaDoc);
    if (!fDoc.is_open()) {
        cerr << "Aviso: no se puede abrir: " << rutaDoc << endl;
        return;
    }
    string contenido((istreambuf_iterator<char>(fDoc)), istreambuf_iterator<char>());
    fDoc.close();

    InfDoc infDoc;
    infDoc.idDoc             = (int)indiceDocs.size() + 1;   // ID secuencial
    infDoc.tamBytes          = (int)contenido.size();
    infDoc.fechaModificacion = obtenerFecha(rutaDoc);

    list<string> tokens;
    tok.Tokenizar(contenido, tokens);

    // Optimización (doc4): reservar capacidad estimada para evitar rehashing
    unordered_set<string> distintos;
    distintos.reserve(tokens.size() / 2);
    int pos = 0;

    for (auto& tk : tokens) {
        // Optimización (doc4): mover el string en lugar de copiarlo
        string termino = move(tk);
        infDoc.numPal++;
        if (stopWords.count(termino)) { pos++; continue; }
        
        if (tipoStemmer != 0) stem.stemmer(termino, tipoStemmer);

        infDoc.numPalSinParada++;
        distintos.insert(termino);

        // Optimización (doc4): operator[] crea la entrada si no existe (O(1) amortizado);
        // no hace falta buscar dos veces (find + insert).
        auto& infT  = indice[termino];
        infT.ftc++;
        auto& infTD = infT.l_docs[infDoc.idDoc];
        infTD.ft++;
        if (almacenarPosTerm) infTD.posTerm.push_back(pos);
        pos++;
    }

    infDoc.numPalDiferentes = (int)distintos.size();

    // Actualizar estadísticas globales
    informacionColeccionDocs.numDocs++;
    informacionColeccionDocs.numTotalPal              += infDoc.numPal;
    informacionColeccionDocs.numTotalPalSinParada     += infDoc.numPalSinParada;
    informacionColeccionDocs.numTotalPalDiferentes     = (int)indice.size(); // términos únicos globales
    informacionColeccionDocs.tamBytes                 += infDoc.tamBytes;

    // Optimización (doc4): emplace evita copiar la InfDoc
    indiceDocs.emplace(rutaDoc, move(infDoc));
}

// ─────────────────────────────────────────────────────────────────────────────
//  INDEXACIÓN
// ─────────────────────────────────────────────────────────────────────────────

bool IndexadorHash::Indexar(const string& ficheroDocumentos) {
    ifstream fLista(ficheroDocumentos);
    if (!fLista.is_open()) {
        cerr << "Error: no se puede abrir la lista: " << ficheroDocumentos << endl;
        return false;
    }

    // Optimización (doc4): un solo stemmer reutilizado en todos los documentos
    stemmerPorter stem;
    string ruta;
    while (getline(fLista, ruta)) {
        if (!ruta.empty() && ruta.back() == '\r') ruta.pop_back(); // trim \r Windows
        if (ruta.empty()) continue;
        indexarFichero(ruta, stem);
    }
    return true;
}

bool IndexadorHash::IndexarDirectorio(const string& dirAIndexar) {
    if (!fs::exists(dirAIndexar) || !fs::is_directory(dirAIndexar)) {
        return false;
    }
    stemmerPorter stem;
    for (const auto& entry : fs::recursive_directory_iterator(dirAIndexar)) {
        if (!entry.is_regular_file()) continue;
        indexarFichero(entry.path().string(), stem);
    }
    return true;
}

// ─────────────────────────────────────────────────────────────────────────────
//  INDEXACIÓN DE PREGUNTAS
// ─────────────────────────────────────────────────────────────────────────────

bool IndexadorHash::IndexarPregunta(const string& preg) {
    VaciarIndicePreg();
    pregunta = preg;

    list<string> tokens;
    tok.Tokenizar(preg, tokens);

    stemmerPorter stem;
    unordered_set<string> distintos;
    int pos = 0;

    for (auto& tk : tokens) {
        string termino = move(tk);

        infPregunta.numTotalPal++;
        if (stopWords.count(termino)) { pos++; continue; }
        if (tipoStemmer != 0) stem.stemmer(termino, tipoStemmer);

        infPregunta.numTotalPalSinParada++;
        distintos.insert(termino);

        auto& infTP = indicePregunta[termino];
        infTP.ft++;
        if (almacenarPosTerm) infTP.posTerm.push_back(pos);
        pos++;
    }

    infPregunta.numTotalPalDiferentes = (int)distintos.size();
    return true;
}

bool IndexadorHash::DevuelvePregunta(string& preg) const {
    preg = pregunta;
    return !pregunta.empty();
}

bool IndexadorHash::DevuelvePregunta(const string& word, InformacionTerminoPregunta& inf) const {
    string wordNorm = word;
    if (tok.PasarAminuscSinAcentos()) {
        list<string> tokens;
        tok.Tokenizar(word, tokens);
        if (tokens.empty()) return false;
        wordNorm = tokens.front();
    }
    auto it = indicePregunta.find(wordNorm);
    if (it == indicePregunta.end()) return false;
    inf = it->second;
    return true;
}

bool IndexadorHash::DevuelvePregunta(InformacionPregunta& inf) const {
    inf = infPregunta;
    return !pregunta.empty();
}

// ─────────────────────────────────────────────────────────────────────────────
//  CONSULTAS AL ÍNDICE
// ─────────────────────────────────────────────────────────────────────────────

bool IndexadorHash::Devuelve(const string& word, InformacionTermino& inf) const {
    string wordNorm = word;
    if (tok.PasarAminuscSinAcentos()) {
        list<string> tokens;
        tok.Tokenizar(word, tokens);
        if (tokens.empty()) return false;
        wordNorm = tokens.front();
    }
    auto it = indice.find(wordNorm);
    if (it == indice.end()) return false;
    inf = it->second;
    return true;
}

bool IndexadorHash::Devuelve(const string& word, const string& nomDoc, InfTermDoc& infTD) const {
    auto itT = indice.find(word);
    if (itT == indice.end()) return false;

    auto itD = indiceDocs.find(nomDoc);
    if (itD == indiceDocs.end()) return false;

    auto itTD = itT->second.l_docs.find(itD->second.idDoc);
    if (itTD == itT->second.l_docs.end()) return false;

    infTD = itTD->second;
    return true;
}

bool IndexadorHash::Existe(const string& word) const {
    return indice.count(word) > 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  BORRADO
// ─────────────────────────────────────────────────────────────────────────────

bool IndexadorHash::BorraDoc(const string& nomDoc) {
    auto itD = indiceDocs.find(nomDoc);
    if (itD == indiceDocs.end()) return false;

    int docId = itD->second.idDoc;

    // Revertir estadísticas globales
    informacionColeccionDocs.numDocs--;
    informacionColeccionDocs.numTotalPal          -= itD->second.numPal;
    informacionColeccionDocs.numTotalPalSinParada -= itD->second.numPalSinParada;
    informacionColeccionDocs.tamBytes             -= itD->second.tamBytes;

    // Actualizar índice: restar la frecuencia del doc y borrar su entrada
    vector<string> aEliminar;
    for (auto& [term, infT] : indice) {
        auto itTD = infT.l_docs.find(docId);
        if (itTD == infT.l_docs.end()) continue;

        infT.ftc -= itTD->second.ft;   // restar la frecuencia aportada por este doc
        infT.l_docs.erase(itTD);
        if (infT.l_docs.empty()) aEliminar.push_back(term);
    }
    for (const auto& t : aEliminar) indice.erase(t);

    informacionColeccionDocs.numTotalPalDiferentes = (int)indice.size();
    indiceDocs.erase(itD);
    return true;
}

void IndexadorHash::VaciarIndiceDocs() {
    indice.clear();
    indiceDocs.clear();
    informacionColeccionDocs = InfColeccionDocs();
}

void IndexadorHash::VaciarIndicePreg() {
    indicePregunta.clear();
    infPregunta   = InformacionPregunta();
    pregunta.clear();
}

// ─────────────────────────────────────────────────────────────────────────────
//  GETTERS SIMPLES
// ─────────────────────────────────────────────────────────────────────────────

int    IndexadorHash::NumPalIndexadas()          const { return (int)indice.size(); }
string IndexadorHash::DevolverFichPalParada()    const { return ficheroStopWords; }
int    IndexadorHash::NumPalParada()             const { return (int)stopWords.size(); }
string IndexadorHash::DevolverDelimitadores()    const { return tok.DelimitadoresPalabra(); }
bool   IndexadorHash::DevolverCasosEspeciales()  const { return tok.CasosEspeciales(); }
bool   IndexadorHash::DevolverPasarAminuscSinAcentos() const { return tok.PasarAminuscSinAcentos(); }
bool   IndexadorHash::DevolverAlmacenarPosTerm() const { return almacenarPosTerm; }
string IndexadorHash::DevolverDirIndice()        const { return directorioIndice; }
int    IndexadorHash::DevolverTipoStemming()     const { return tipoStemmer; }

void IndexadorHash::ListarPalParada() const {
    for (const auto& sw : stopWordsInit) cout << sw << "\n";
}

// ─────────────────────────────────────────────────────────────────────────────
//  LISTADO / IMPRESIÓN
// ─────────────────────────────────────────────────────────────────────────────

void IndexadorHash::ListarInfColeccDocs() const {
    cout << informacionColeccionDocs << endl;
}

void IndexadorHash::ListarTerminos() const {
    for (const auto& [term, inf] : indice)
        cout << term << "\t" << inf << "\n";
}

bool IndexadorHash::ListarTerminos(const string& nomDoc) const {
    auto itD = indiceDocs.find(nomDoc);
    if (itD == indiceDocs.end()) { 
        cerr << "Documento no indexado: " << nomDoc << endl;
        return false;
    }
    int docId = itD->second.idDoc;
    for (const auto& [term, infT] : indice) {
        auto itTD = infT.l_docs.find(docId);
        if (itTD != infT.l_docs.end())
            cout << term << "\t" << itTD->second << "\n";
    }
    return true;
}

void IndexadorHash::ListarDocs() const {
    for (const auto& [ruta, inf] : indiceDocs)
        cout << ruta << "\t" << inf << "\n";
}

bool IndexadorHash::ListarDocs(const string& nomDoc) const {
    auto it = indiceDocs.find(nomDoc);
    if (it == indiceDocs.end()) return false;
    cout << it->first << "\t" << it->second << "\n";
    return true;
}

void IndexadorHash::ImprimirIndexacion() const {
    cout << "Terminos indexados:" << endl;
    ListarTerminos();
    cout << "Documentos indexados:" << endl;
    ListarDocs();
}

// ─────────────────────────────────────────────────────────────────────────────
//  PERSISTENCIA BINARIA  (GuardarIndexacion / RecuperarIndexacion)
//
//  Formato del fichero "indice.bin":
//    [header]  ficheroStopWords · directorioIndice · tipoStemmer ·
//              almacenarPosTerm · delimitadores · casosEspeciales ·
//              pasarAminuscSinAcentos
//    [stops]   N  · sw₀ · sw₁ · …
//    [indice]  N  · (term · ftc · M · (docId · ft · P · pos₀…)…)…
//    [docs]    N  · (ruta · idDoc · numPal · numPalSinParada ·
//                    numPalDiferentes · tamBytes · Fecha)…
//    [colec]   numDocs · numTotalPal · numTotalPalSinParada ·
//              numTotalPalDiferentes · tamBytes
//    [preg]    pregunta · infPregunta ·
//              Np · (term · ft · P · pos₀…)…
// ─────────────────────────────────────────────────────────────────────────────

bool IndexadorHash::GuardarIndexacion() const {
    // Crear directorio si no existe
    if (!fs::exists(directorioIndice)) {
        error_code ec;
        fs::create_directories(directorioIndice, ec);
        if (ec) {
            cerr << "Error al crear directorio: " << directorioIndice << endl;
            return false;
        }
    }

    string ruta = directorioIndice + "/indice.bin";
    ofstream o(ruta, ios::binary | ios::trunc);
    if (!o.is_open()) {
        cerr << "Error al abrir para escritura: " << ruta << endl;
        return false;
    }

    // ── Header ──
    wStr(o, ficheroStopWords);
    wStr(o, directorioIndice);
    wPOD(o, tipoStemmer);
    wPOD(o, almacenarPosTerm);
    wStr(o, tok.DelimitadoresPalabra());
    bool ce  = const_cast<Tokenizador&>(tok).CasosEspeciales();
    bool pma = const_cast<Tokenizador&>(tok).PasarAminuscSinAcentos();
    wPOD(o, ce); wPOD(o, pma);

    // ── Stop words ──
    wPOD<uint32_t>(o, (uint32_t)stopWords.size());
    for (const auto& sw : stopWords) wStr(o, sw);

    // ── Índice principal ──
    wPOD<uint32_t>(o, (uint32_t)indice.size());
    for (const auto& [term, infT] : indice) {
        wStr(o, term);
        wPOD(o, infT.ftc);
        wPOD<uint32_t>(o, (uint32_t)infT.l_docs.size());
        for (const auto& [docId, infTD] : infT.l_docs) {
            wPOD(o, docId);
            wPOD(o, infTD.ft);
            wPOD<uint32_t>(o, (uint32_t)infTD.posTerm.size());
            for (int p : infTD.posTerm) wPOD(o, p);
        }
    }

    // ── indiceDocs ──
    wPOD<uint32_t>(o, (uint32_t)indiceDocs.size());
    for (const auto& [ruta_doc, inf] : indiceDocs) {
        wStr(o, ruta_doc);
        wPOD(o, inf.idDoc);
        wPOD(o, inf.numPal);
        wPOD(o, inf.numPalSinParada);
        wPOD(o, inf.numPalDiferentes);
        wPOD(o, inf.tamBytes);
        wPOD(o, inf.fechaModificacion);    // Fecha es un POD puro → volcado directo
    }

    // ── InfColeccionDocs ──
    wPOD(o, informacionColeccionDocs.numDocs);
    wPOD(o, informacionColeccionDocs.numTotalPal);
    wPOD(o, informacionColeccionDocs.numTotalPalSinParada);
    wPOD(o, informacionColeccionDocs.numTotalPalDiferentes);
    wPOD(o, informacionColeccionDocs.tamBytes);

    // ── Pregunta ──
    wStr(o, pregunta);
    wPOD(o, infPregunta.numTotalPal);
    wPOD(o, infPregunta.numTotalPalSinParada);
    wPOD(o, infPregunta.numTotalPalDiferentes);
    wPOD<uint32_t>(o, (uint32_t)indicePregunta.size());
    for (const auto& [term, infTP] : indicePregunta) {
        wStr(o, term);
        wPOD(o, infTP.ft);
        wPOD<uint32_t>(o, (uint32_t)infTP.posTerm.size());
        for (int p : infTP.posTerm) wPOD(o, p);
    }

    return o.good();
}

bool IndexadorHash::RecuperarIndexacion(const string& dir) {
    string ruta = dir + "/indice.bin";
    ifstream i(ruta, ios::binary);
    if (!i.is_open()) {
        cerr << "Error: no existe el fichero de indexación: " << ruta << endl;
        return false;
    }

    // ── Header ──
    ficheroStopWords = rStr(i);
    directorioIndice = rStr(i);
    tipoStemmer      = rPOD<int>(i);
    almacenarPosTerm = rPOD<bool>(i);
    string delims    = rStr(i);
    bool ce          = rPOD<bool>(i);
    bool pma         = rPOD<bool>(i);
    tok = Tokenizador(delims, ce, pma);

    // ── Stop words ──
    uint32_t nsw = rPOD<uint32_t>(i);
    stopWords.clear(); stopWords.reserve(nsw);
    for (uint32_t k = 0; k < nsw; ++k) stopWords.insert(rStr(i));

    // ── Índice principal ──
    uint32_t nTerms = rPOD<uint32_t>(i);
    indice.clear(); indice.reserve(nTerms);
    for (uint32_t k = 0; k < nTerms; ++k) {
        string term  = rStr(i);
        InformacionTermino infT;
        infT.ftc     = rPOD<int>(i);
        uint32_t nDocs = rPOD<uint32_t>(i);
        infT.l_docs.reserve(nDocs);
        for (uint32_t d = 0; d < nDocs; ++d) {
            int docId = rPOD<int>(i);
            InfTermDoc infTD;
            infTD.ft  = rPOD<int>(i);
            uint32_t np = rPOD<uint32_t>(i);
            for (uint32_t p = 0; p < np; ++p) infTD.posTerm.push_back(rPOD<int>(i));
            infT.l_docs.emplace(docId, move(infTD));
        }
        indice.emplace(move(term), move(infT));
    }

    // ── indiceDocs ──
    uint32_t nDocs = rPOD<uint32_t>(i);
    indiceDocs.clear(); indiceDocs.reserve(nDocs);
    for (uint32_t k = 0; k < nDocs; ++k) {
        string ruta_doc = rStr(i);
        InfDoc inf;
        inf.idDoc              = rPOD<int>(i);
        inf.numPal             = rPOD<int>(i);
        inf.numPalSinParada    = rPOD<int>(i);
        inf.numPalDiferentes   = rPOD<int>(i);
        inf.tamBytes           = rPOD<int>(i);
        inf.fechaModificacion  = rPOD<Fecha>(i);
        indiceDocs.emplace(move(ruta_doc), move(inf));
    }

    // ── InfColeccionDocs ──
    informacionColeccionDocs.numDocs                  = rPOD<int>(i);
    informacionColeccionDocs.numTotalPal              = rPOD<int>(i);
    informacionColeccionDocs.numTotalPalSinParada     = rPOD<int>(i);
    informacionColeccionDocs.numTotalPalDiferentes    = rPOD<int>(i);
    informacionColeccionDocs.tamBytes                 = rPOD<int>(i);

    // ── Pregunta ──
    pregunta = rStr(i);
    infPregunta.numTotalPal            = rPOD<int>(i);
    infPregunta.numTotalPalSinParada   = rPOD<int>(i);
    infPregunta.numTotalPalDiferentes  = rPOD<int>(i);
    uint32_t nPreg = rPOD<uint32_t>(i);
    indicePregunta.clear(); indicePregunta.reserve(nPreg);
    for (uint32_t k = 0; k < nPreg; ++k) {
        string term = rStr(i);
        InformacionTerminoPregunta infTP;
        infTP.ft    = rPOD<int>(i);
        uint32_t np = rPOD<uint32_t>(i);
        for (uint32_t p = 0; p < np; ++p) infTP.posTerm.push_back(rPOD<int>(i));
        indicePregunta.emplace(move(term), move(infTP));
    }

    return i.good();
}