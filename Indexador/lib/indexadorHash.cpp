#include "./../include/indexadorHash.h"
#include <filesystem>
#include <fstream>
#include <sys/stat.h>

#include <iostream>   // Para cerr y endl
#include <string>     // Para std::string, resize y append
#include <cstring>    // Para strcmp
#include <dirent.h>   // Para DIR, opendir, readdir, closedir y struct dirent
#include <sys/stat.h> // Para stat, struct stat y la macro S_ISDIR
#include <sys/types.h> // Tipos de datos para llamadas al sistema (recomendado)

namespace fs = std::filesystem;

//                    _     _                
//     /\            | |   (_)               
//    /  \   _ __ ___| |__  ___   _____  ___ 
//   / /\ \ | '__/ __| '_ \| \ \ / / _ \/ __|
//  / ____ \| | | (__| | | | |\ V / (_) \__ \
// /_/    \_\_|  \___|_| |_|_| \_/ \___/|___/
//______________________________________________________________

// Funciones para guardar y leer datos (Plain Old Data o strings)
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

static Fecha obtenerFecha(const string& ruta) {
    // Obtiene la última fecha de modificación de un archivo
    Fecha f;
    struct stat metadatos{};
    if (stat(ruta.c_str(), &metadatos) != 0) return f; // no existe o no hay permisos -> fecha vacía
    tm* t = localtime(&metadatos.st_mtime);
    if (!t) return f;
    f.dia     = t->tm_mday;
    f.mes     = t->tm_mon + 1;      // ajustes por como es la estructura tm y el tiempo Unix
    f.anyo    = t->tm_year + 1900;
    f.hora    = t->tm_hour;
    f.minuto  = t->tm_min;
    f.segundo = t->tm_sec;
    return f;
}


//   _____                 __   _         __  _                   _                                        
//  / ____|               / /  | |        \ \| |                 | |                                ______ 
// | |     ___  _ __  ___| | __| | ___  ___| | |_ _ __ _   _  ___| |_ ___  _ __ ___  ___     ___   |______|
// | |    / _ \| '_ \/ __| |/ _` |/ _ \/ __| | __| '__| | | |/ __| __/ _ \| '__/ _ \/ __|   / _ \   ______ 
// | |___| (_) | | | \__ \ | (_| |  __/\__ \ | |_| |  | |_| | (__| || (_) | | |  __/\__ \  |  __/  |______|
//  \_____\___/|_| |_|___/ |\__,_|\___||___/ |\__|_|   \__,_|\___|\__\___/|_|  \___||___/   \___|          
//                        \_\             /_/                                                              
//_____________________________________________________________________________________________________________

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

    // Pre-streamming de las stopwords una sola vez
    if (tipoStemmer != 0 && !stopWords.empty()) {
        stemmerPorter stem;
        unordered_set<string> swStemmed;
        swStemmed.reserve(stopWords.size());
        for (auto sw : stopWords) {  // no hay & porque no la modificamos directamente si no se rompen los hashes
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


//  _____           _                     _   __        
// |_   _|         | |                   (_) /_/        
//   | |  _ __   __| | _____  ____ _  ___ _  ___  _ __  
//   | | | '_ \ / _` |/ _ \ \/ / _` |/ __| |/ _ \| '_ \ 
//  _| |_| | | | (_| |  __/>  < (_| | (__| | (_) | | | |
// |_____|_| |_|\__,_|\___/_/\_\__,_|\___|_|\___/|_| |_|
//
// Reutilizado por Indexar e IndexarDirectorio para evitar duplicar lógica
// ─────────────────────────────────────────────────────────────────────────────

// Ficheros

void IndexadorHash::indexarFichero(const string& rutaDoc, stemmerPorter& stem) {
    if (indiceDocs.count(rutaDoc)) return;   // ya indexado -> ignorar

    // Extraer el contenido del archivo
    ifstream fDoc(rutaDoc);
    if (!fDoc.is_open()) {
        cerr << "Aviso: no se puede abrir: " << rutaDoc << endl;
        return;
    }
    fDoc.seekg(0, ios::end);
    size_t sz = fDoc.tellg();   // donde está el cursor -> tamaño del archivo
    fDoc.seekg(0);              // lo movemos al inicio
    string contenido(sz, '\0');     // crear el string del tamaño
    fDoc.read(contenido.data(), sz);// guardar de golpe
    fDoc.close();

    // Rellenar iformación del documento
    InfDoc infDoc;
    infDoc.idDoc             = (int)indiceDocs.size() + 1;
    infDoc.tamBytes          = (int)contenido.size();
    infDoc.fechaModificacion = obtenerFecha(rutaDoc);

    // Tokenizar
    list<string> tokens;
    tok.Tokenizar(contenido, tokens);
    unordered_set<string> distintos;
    distintos.reserve(tokens.size() / 2); // Prereservar (entre stopwords y repetidas ponemos la mitad por ejemplo)
    int pos = 0;

    // Indexar per se
    for (auto& tk : tokens) {

        string termino = move(tk);
        infDoc.numPal++;
        if (stopWords.count(termino)) { pos++; continue; } // si es stopword saltamos

        if (tipoStemmer != 0) stem.stemmer(termino, tipoStemmer); // stemming

        infDoc.numPalSinParada++;
        distintos.insert(termino); // no duplicados

        // Indexar con el operator[] crea la entrada si no existe (O(1) para find+insert)
        auto& infT  = indice[termino];
        infT.ftc++;
        auto& infTD = infT.l_docs[infDoc.idDoc];
        infTD.ft++;
        if (almacenarPosTerm) infTD.posTerm.push_back(pos);
        pos++;
    }

    infDoc.numPalDiferentes = (int)distintos.size();

    // Actualizar estadísticas de la colección
    informacionColeccionDocs.numDocs++;
    informacionColeccionDocs.numTotalPal              += infDoc.numPal;
    informacionColeccionDocs.numTotalPalSinParada     += infDoc.numPalSinParada;
    informacionColeccionDocs.numTotalPalDiferentes     = (int)indice.size(); // términos únicos globales
    informacionColeccionDocs.tamBytes                 += infDoc.tamBytes;

    indiceDocs.emplace(rutaDoc, move(infDoc));
}

bool IndexadorHash::Indexar(const string& ficheroDocumentos) {
    // Indexa los documentos listados en un archivo
    ifstream fLista(ficheroDocumentos);
    if (!fLista.is_open()) {
        cerr << "Error: no se puede abrir la lista: " << ficheroDocumentos << endl;
        return false;
    }

    // Indexar cada fichero
    stemmerPorter stem;
    string ruta;
    while (getline(fLista, ruta)) {
        if (!ruta.empty() && ruta.back() == '\r') ruta.pop_back();
        if (ruta.empty()) continue;
        indexarFichero(ruta, stem);
    }
    return true;
}

bool IndexadorHash::IndexarDirectorio(const string& dirAIndexar) {
    struct stat dir;
    // Compruebo la existencia del directorio
    int err=stat(dirAIndexar.c_str(), &dir);
    if(err==-1 || !S_ISDIR(dir.st_mode))
        return false;
    else {
        // Crea una lista en un fichero con find>fich
        string cmd="find "+dirAIndexar+" -type f -follow | sort > .lista_fich";
        system(cmd.c_str());
        return Indexar(".lista_fich");
    }
}

// Preguntas

bool IndexadorHash::IndexarPregunta(const string& preg) {
    VaciarIndicePreg();
    pregunta = preg;

    list<string> tokens;
    tok.Tokenizar(preg, tokens);

    stemmerPorter stem;
    unordered_set<string> distintos;
    int pos = 0;

    // Recorrer la pregunta
    for (auto& tk : tokens) {
        string termino = move(tk);

        infPregunta.numTotalPal++;
        if (stopWords.count(termino)) { pos++; continue; } // salta stopword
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


//   _____                      _ _            
//  / ____|                    | | |           
// | |     ___  _ __  ___ _   _| | |_ __ _ ___ 
// | |    / _ \| '_ \/ __| | | | | __/ _` / __|
// | |___| (_) | | | \__ \ |_| | | || (_| \__ \
//  \_____\___/|_| |_|___/\__,_|_|\__\__,_|___/
//_______________________________________________________

// Pregunta

bool IndexadorHash::DevuelvePregunta(string& preg) const {
    preg = pregunta;
    return !pregunta.empty();
}

bool IndexadorHash::DevuelvePregunta(const string& word, InformacionTerminoPregunta& inf) const {
    // Devuelve la información sobre un término en una pregunta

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

// Índice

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

// Borrar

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

// Getters

int    IndexadorHash::NumPalIndexadas()          const { return (int)indice.size(); }
string IndexadorHash::DevolverFichPalParada()    const { return ficheroStopWords; }
int    IndexadorHash::NumPalParada()             const { return (int)stopWords.size(); }
string IndexadorHash::DevolverDelimitadores()    const { return tok.DelimitadoresPalabra(); }
bool   IndexadorHash::DevolverCasosEspeciales()  const { return tok.CasosEspeciales(); }
bool   IndexadorHash::DevolverPasarAminuscSinAcentos() const { return tok.PasarAminuscSinAcentos(); }
bool   IndexadorHash::DevolverAlmacenarPosTerm() const { return almacenarPosTerm; }
string IndexadorHash::DevolverDirIndice()        const { return directorioIndice; }
int    IndexadorHash::DevolverTipoStemming()     const { return tipoStemmer; }

// Imprimir listas

void IndexadorHash::ListarPalParada() const {
    for (const auto& sw : stopWordsInit) cout << sw << "\n";
}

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

//    _____                     _                  __                                                
//  / ____|                   | |                / /                                                
// | |  __ _   _  __ _ _ __ __| | __ _ _ __     / /   _ __ ___  ___ _   _ _ __   ___ _ __ __ _ _ __ 
// | | |_ | | | |/ _` | '__/ _` |/ _` | '__|   / /   | '__/ _ \/ __| | | | '_ \ / _ \ '__/ _` | '__|
// | |__| | |_| | (_| | | | (_| | (_| | |     / /    | | |  __/ (__| |_| | |_) |  __/ | | (_| | |   
//  \_____|\__,_|\__,_|_|  \__,_|\__,_|_|    /_/     |_|  \___|\___|\__,_| .__/ \___|_|  \__,_|_|   
//                                                                       | |                        
//                                                                       |_|                        
//  Formato del índice en el archivo binario (indice.bin):
//
//    - header: ficheroStopWords , directorioIndice , tipoStemmer ,
//              almacenarPosTerm , delimitadores , casosEspeciales ,
//              pasarAminuscSinAcentos
//    - stopW:  N , sw0 , sw1 , …
//    - índice: N , (term , ftc , M , (docId , ft , P , pos0…)…)…
//    - docs:   N , (ruta , idDoc , numPal , numPalSinParada ,
//                    numPalDiferentes , tamBytes , Fecha)…
//    - colec:  numDocs , numTotalPal , numTotalPalSinParada ,
//              numTotalPalDiferentes , tamBytes
//    - preg:    pregunta , infPregunta , Np , (term , ft , P , pos0…)…
//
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
    // Abrir índice
    string ruta = directorioIndice + "/indice.bin";
    ofstream o(ruta, ios::binary | ios::trunc);
    if (!o.is_open()) {
        cerr << "Error al abrir para escritura: " << ruta << endl;
        return false;
    }

    // Header
    wStr(o, ficheroStopWords);
    wStr(o, directorioIndice);
    wPOD(o, tipoStemmer);
    wPOD(o, almacenarPosTerm);
    wStr(o, tok.DelimitadoresPalabra());
    bool ce  = const_cast<Tokenizador&>(tok).CasosEspeciales();
    bool pma = const_cast<Tokenizador&>(tok).PasarAminuscSinAcentos();
    wPOD(o, ce); wPOD(o, pma);

    // Stop words
    wPOD<uint32_t>(o, (uint32_t)stopWords.size());
    for (const auto& sw : stopWords) wStr(o, sw);

    // Índice principal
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

    // indiceDocs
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

    // InfColeccionDocs
    wPOD(o, informacionColeccionDocs.numDocs);
    wPOD(o, informacionColeccionDocs.numTotalPal);
    wPOD(o, informacionColeccionDocs.numTotalPalSinParada);
    wPOD(o, informacionColeccionDocs.numTotalPalDiferentes);
    wPOD(o, informacionColeccionDocs.tamBytes);

    // Pregunta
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

    // Header
    ficheroStopWords = rStr(i);
    directorioIndice = rStr(i);
    tipoStemmer      = rPOD<int>(i);
    almacenarPosTerm = rPOD<bool>(i);
    string delims    = rStr(i);
    bool ce          = rPOD<bool>(i);
    bool pma         = rPOD<bool>(i);
    tok = Tokenizador(delims, ce, pma);

    // Stop words
    uint32_t nsw = rPOD<uint32_t>(i);
    stopWords.clear(); stopWords.reserve(nsw);
    for (uint32_t k = 0; k < nsw; ++k) stopWords.insert(rStr(i));

    // Índice principal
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

    // indiceDocs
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

    // InfColeccionDocs
    informacionColeccionDocs.numDocs                  = rPOD<int>(i);
    informacionColeccionDocs.numTotalPal              = rPOD<int>(i);
    informacionColeccionDocs.numTotalPalSinParada     = rPOD<int>(i);
    informacionColeccionDocs.numTotalPalDiferentes    = rPOD<int>(i);
    informacionColeccionDocs.tamBytes                 = rPOD<int>(i);

    // Pregunta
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
