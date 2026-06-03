#include "buscador.h"
#include <fstream>
#include <cmath>
#include <algorithm>
#include <vector>
#include <utility>
#include <list>
#include <sstream>
#include <iomanip>

// ============================================================================
// Métodos de la clase ResultadoRI
// ============================================================================

ResultadoRI::ResultadoRI(const double& kvSimilitud, const long int& kidDoc, const int& np) 
    : vSimilitud(kvSimilitud), idDoc(kidDoc), numPregunta(np) {}

double ResultadoRI::VSimilitud() const { return vSimilitud; }
long int ResultadoRI::IdDoc() const { return idDoc; }
int ResultadoRI::NumPregunta() const { return numPregunta; }

bool ResultadoRI::operator< (const ResultadoRI& lhs) const {
    if (numPregunta == lhs.numPregunta) {
        return vSimilitud < lhs.vSimilitud; 
    }
    return numPregunta > lhs.numPregunta; 
}

ostream& operator<<(ostream &os, const ResultadoRI &res) {
    os << res.vSimilitud << "\t\t" << res.idDoc << "\t" << res.numPregunta << endl;
    return os;
}

// ============================================================================
// CONSTRUCTORES Y GESTIÓN DE CLASE (Buscador)
// ============================================================================

Buscador::Buscador() : IndexadorHash(""), formSimilitud(0), c(2.0), k1(1.2), b(0.75) {}

Buscador::Buscador(const string& directorioIndexacion, const int& f) 
    : IndexadorHash(directorioIndexacion), c(2.0), k1(1.2), b(0.75) {
    formSimilitud = (f == 0 || f == 1) ? f : 0;
}

Buscador::Buscador(const Buscador& busc) 
    : IndexadorHash(busc), formSimilitud(busc.formSimilitud), c(busc.c), k1(busc.k1), b(busc.b), docsOrdenados(busc.docsOrdenados) {}

Buscador::~Buscador() {}

Buscador& Buscador::operator=(const Buscador& busc) {
    if (this != &busc) {
        IndexadorHash::operator=(busc);
        formSimilitud = busc.formSimilitud;
        c = busc.c;
        k1 = busc.k1;
        b = busc.b;
        docsOrdenados = busc.docsOrdenados;
    }
    return *this;
}

// ============================================================================
// MOTOR DE BÚSQUEDA 100% INDEPENDIENTE Y COMPATIBLE
// ============================================================================

bool Buscador::Buscar(const int& numDocumentos) {
    if (indicePregunta.empty()) return false; 

    // 1. Limpiamos resultados anteriores
    while (!docsOrdenados.empty()) docsOrdenados.pop();

    // 2. Extraer variables globales de la colección
    long int N_docs = informacionColeccionDocs.numDocs;
    if (N_docs == 0) return false; 
    double avg_l = (double)informacionColeccionDocs.numTotalPalSinParada / (double)N_docs;

    int k_terminos_query = infPregunta.numTotalPalSinParada; //indicePregunta.size();
    if (k_terminos_query <= 0) k_terminos_query = 1; // por seguridad si solo tiene stopwords

    // 3. OPTIMIZACIÓN: Precalcular longitudes de documentos
    // Evita iterar o buscar en indiceDocs (que es O(N)) por cada palabra
    unordered_map<int, long int> longitudesDocs;
    for (const auto& [ruta, infD] : indiceDocs) {
        longitudesDocs[infD.idDoc] = infD.numPalSinParada;
    }

    // Mapa para acumular los scores reales de los documentos afectados
    unordered_map<int, double> scoresDirectos;

    // 4. BUCLE PRINCIPAL: Iteramos SOBRE LA PREGUNTA INDEXADA (ya limpia de comas/puntos)
    for (const auto& [termino, infTP] : indicePregunta) {
        int f_t_q = infTP.ft;

        InformacionTermino infT;
        // Si el término no existe en ningún documento del corpus, lo saltamos
        if (!Devuelve(termino, infT)) continue; 

        long int n_t = infT.l_docs.size();
        long int f_t = infT.ftc;

        // Cálculos comunes a todos los documentos para este término
        double idf_bm25 = 0.0;
        double lambda_t = 0.0;
        double log_lambda = 0.0;

        if (formSimilitud == 1) { // BM25
            idf_bm25 = log2((double)(N_docs - n_t + 0.5) / (double)(n_t + 0.5));
        } else { // DFR
            lambda_t = (double)f_t / (double)N_docs;
            log_lambda = log2((1.0 + lambda_t) / lambda_t);
        }

        // 5. LA MAGIA: Iteramos SOLO por los documentos que contienen la palabra
        for (const auto& [idDoc, infTD] : infT.l_docs) {
            int f_t_d = infTD.ft;
            long int l_d = longitudesDocs[idDoc];

            double scoreAportado = 0.0;

            if (formSimilitud == 1) { // BM25
                double numerador = (double)f_t_d * (k1 + 1.0);
                double denominador = (double)f_t_d + k1 * (1.0 - b + b * ((double)l_d / avg_l));
                scoreAportado = idf_bm25 * (numerador / denominador);
            } 
            else { // DFR
                double f_estrella = (double)f_t_d * log2(1.0 + (c * avg_l / (double)l_d));
                double w_t_d_p1 = log2(1.0 + lambda_t) + f_estrella * log_lambda;
                double w_t_d_p2 = (double)(f_t + 1.0) / ((double)n_t * (f_estrella + 1.0));
                
                scoreAportado = ((double)f_t_q / (double)k_terminos_query) * (w_t_d_p1 * w_t_d_p2);
            }

            // Acumulamos el score del documento
            scoresDirectos[idDoc] += scoreAportado;
        }

        cerr << "Termino: " << termino << "\n";
cerr << "f_t_q = " << f_t_q << "\n";
cerr << "n_t   = " << n_t << "\n";
cerr << "f_t   = " << f_t << "\n";

for (const auto& [idDoc, infTD] : infT.l_docs) {
    cerr << "  doc=" << idDoc
         << " f_t_d=" << infTD.ft
         << "\n";
}
    }

    // 6. ORDENACIÓN Y VOLCADO A LA COLA DE PRIORIDAD
    vector<ResultadoRI> candidatosOrdenados;
    candidatosOrdenados.reserve(scoresDirectos.size());
    
    for (const auto& [idDoc, finalScore] : scoresDirectos) {
        candidatosOrdenados.emplace_back(finalScore, idDoc, 0);
    }

    sort(candidatosOrdenados.begin(), candidatosOrdenados.end(), [](const ResultadoRI& a, const ResultadoRI& b) {
        if (a.VSimilitud() == b.VSimilitud()) return a.IdDoc() < b.IdDoc(); // Desempate
        return a.VSimilitud() > b.VSimilitud();
    });

    int totalAInsertar = min((int)candidatosOrdenados.size(), numDocumentos);
    for (int i = 0; i < totalAInsertar; ++i) {
        docsOrdenados.push(std::move(candidatosOrdenados[i]));
    }

    return true;
}

bool Buscador::Buscar(const string& dirPreguntas, const int& numDocumentos, 
                      const int& numPregInicio, const int& numPregFin) {
    
    while (!docsOrdenados.empty()) {
        docsOrdenados.pop();
    }

    try {
        string rutaFichero;
        rutaFichero.reserve(dirPreguntas.size() + 16); 

        for (int numPreg = numPregInicio; numPreg <= numPregFin; ++numPreg) {
            rutaFichero = dirPreguntas;
            if (rutaFichero.back() != '/') {
                rutaFichero += "/";
            }
            rutaFichero += to_string(numPreg) + ".txt";

            ifstream fPregunta(rutaFichero);
            if (!fPregunta.is_open()) {
                continue;
            }

            string contenidoPregunta, linea;
            while (getline(fPregunta, linea)) {
                contenidoPregunta += linea + " ";
            }
            fPregunta.close();

            if (!IndexarPregunta(contenidoPregunta)) {
                continue;
            }

            if (this->Buscar(numDocumentos)) {
                std::vector<ResultadoRI> tempBuffer;
                tempBuffer.reserve(docsOrdenados.size());

                while (!docsOrdenados.empty()) {
                    tempBuffer.push_back(std::move(const_cast<ResultadoRI&>(docsOrdenados.top())));
                    docsOrdenados.pop();
                }

                for (auto& res : tempBuffer) {
                    docsOrdenados.push(ResultadoRI(res.VSimilitud(), res.IdDoc(), numPreg));
                }
            }
        }
    } catch (const bad_alloc& e) {
        cerr << "ERROR: Falta de memoria en la ejecucion por lotes." << endl;
        return false;
    }

    return true;
}

// ============================================================================
// IMPRESIÓN DE RESULTADOS ADAPTADA AL FORMATO DE LOS TADS
// ============================================================================

void Buscador::ImprimirResultadoBusqueda(const int& numDocumentos) const {
    priority_queue<ResultadoRI> copiaDocs = docsOrdenados;
    const string formulaStr = (formSimilitud == 0) ? "DFR" : "BM25";
    
    string pregIndexada;
    DevuelvePregunta(pregIndexada);

    int pregActual = -1;
    int pos = 0;

    // MAGIA AQUI: Forzamos 6 decimales para que coincida con el .sal del profesor
    cout << fixed << setprecision(6);

    while (!copiaDocs.empty()) {
        const ResultadoRI& res = copiaDocs.top(); 

        if (res.NumPregunta() != pregActual) {
            pregActual = res.NumPregunta();
            pos = 0;
        }

        if (pos < numDocumentos) {
            string nombreLimpioDoc = "fichero" + to_string(res.IdDoc()); 
            const string& cadenaPreg = (res.NumPregunta() == 0) ? pregIndexada : "Conjunto De Preguntas";

            cout << res.NumPregunta() << " " 
                 << formulaStr << " " 
                 << nombreLimpioDoc << " " 
                 << pos << " " 
                 << res.VSimilitud() << " " 
                 << cadenaPreg << "\n";
            pos++;
        }
        copiaDocs.pop();
    }
}

bool Buscador::ImprimirResultadoBusqueda(const int& numDocumentos, const string& nombreFichero) const {
    ofstream f(nombreFichero);
    if (!f.is_open()) {
        cerr << "ERROR: No se pudo crear o abrir el fichero de salida: " << nombreFichero << endl;
        return false;
    }

    priority_queue<ResultadoRI> copiaDocs = docsOrdenados;
    const string formulaStr = (formSimilitud == 0) ? "DFR" : "BM25";
    
    string pregIndexada;
    DevuelvePregunta(pregIndexada);

    int pregActual = -1;
    int pos = 0;

    while (!copiaDocs.empty()) {
        const ResultadoRI& res = copiaDocs.top();

        if (res.NumPregunta() != pregActual) {
            pregActual = res.NumPregunta();
            pos = 0;
        }

        if (pos < numDocumentos) {
            string nombreLimpioDoc = "fichero" + to_string(res.IdDoc()); 
            const string& cadenaPreg = (res.NumPregunta() == 0) ? pregIndexada : "ConjuntoDePreguntas";

            f << res.NumPregunta() << " " 
              << formulaStr << " " 
              << nombreLimpioDoc << " " 
              << pos << " " 
              << res.VSimilitud() << " " 
              << cadenaPreg << "\n";
            pos++;
        }
        copiaDocs.pop();
    }

    f.close();
    return true;
}

// ============================================================================
// CONFIGURACIÓN DE PARÁMETROS (GETTERS Y SETTERS)
// ============================================================================

int Buscador::DevolverFormulaSimilitud() const { return formSimilitud; }

bool Buscador::CambiarFormulaSimilitud(const int& f) {
    if (f == 0 || f == 1) {
        formSimilitud = f;
        return true;
    }
    return false;
}

void Buscador::CambiarParametrosDFR(const double& kc) { c = kc; }
double Buscador::DevolverParametrosDFR() const { return c; }
void Buscador::CambiarParametrosBM25(const double& kk1, const double& kb) { k1 = kk1; b = kb; }
void Buscador::DevolverParametrosBM25(double& kk1, double& kb) const { kk1 = k1; kb = b; }
