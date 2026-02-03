/**
 * tokenizador.cpp
 * Versión Final Corregida - Heurísticas con Look-Ahead
 */

#include "tokenizador.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h> 

using namespace std;

#define likely(x)       __builtin_expect(!!(x), 1)
#define unlikely(x)     __builtin_expect(!!(x), 0)

// =========================================================================
// MÉTODOS PRIVADOS
// =========================================================================

void Tokenizador::generarMapaPropiedades() {
    std::memset(propiedades, 0, sizeof(propiedades));

    for (int i = '0'; i <= '9'; ++i) propiedades[i] |= ES_DIGITO;

    const string urlSafe = "_:/.?&-=#@";
    for (unsigned char c : urlSafe) propiedades[c] |= ES_URL_SAFE;

    for (unsigned char c : delimiters) {
        propiedades[c] |= ES_DELIMITADOR;
        if (c == '.') propiedades[c] |= (TRIGGER_ACRO | TRIGGER_NUM);
        if (c == ',') propiedades[c] |= TRIGGER_NUM;
        if (c == '@') propiedades[c] |= TRIGGER_EMAIL;
        if (c == '-') propiedades[c] |= TRIGGER_MULTI;
    }
}

char Tokenizador::normalizar(unsigned char c) const {
    if (!pasarAminuscSinAcentos) return c;
    if (c >= 'A' && c <= 'Z') return c + 32;

    switch (c) {
        case 192: case 193: case 194: case 195: case 196: case 197: return 'a';
        case 200: case 201: case 202: case 203: return 'e';
        case 204: case 205: case 206: case 207: return 'i';
        case 210: case 211: case 212: case 213: case 214: case 216: return 'o';
        case 217: case 218: case 219: case 220: return 'u';
        case 209: return 241; // ñ
        case 221: return 'y'; 
        case 224: case 225: case 226: case 227: case 228: case 229: return 'a';
        case 232: case 233: case 234: case 235: return 'e';
        case 236: case 237: case 238: case 239: return 'i';
        case 242: case 243: case 244: case 245: case 246: case 248: return 'o';
        case 249: case 250: case 251: case 252: return 'u';
        case 253: case 255: return 'y';
    }
    return c;
}

// =========================================================================
// CONSTRUCTORES & OPERADORES
// =========================================================================

Tokenizador::Tokenizador() {
    casosEspeciales = true;
    pasarAminuscSinAcentos = false;
    const string def = ",;:.-/+*\\ '\"{}[]()<>?!&#=\t@"; 
    DelimitadoresPalabra(def);
}

Tokenizador::Tokenizador(const string& delimitadoresPalabra, const bool& kcasosEspeciales, const bool& minuscSinAcentos) {
    casosEspeciales = kcasosEspeciales;
    pasarAminuscSinAcentos = minuscSinAcentos;
    DelimitadoresPalabra(delimitadoresPalabra);
}

Tokenizador::Tokenizador(const Tokenizador& copia) {
    *this = copia;
}

Tokenizador::~Tokenizador() {
    delimiters = "";
}

Tokenizador& Tokenizador::operator=(const Tokenizador& otro) {
    if (this != &otro) {
        this->delimiters = otro.delimiters;
        this->casosEspeciales = otro.casosEspeciales;
        this->pasarAminuscSinAcentos = otro.pasarAminuscSinAcentos;
        std::memcpy(this->propiedades, otro.propiedades, 256);
    }
    return *this;
}

// =========================================================================
// PUBLIC METHODS
// =========================================================================

void Tokenizador::DelimitadoresPalabra(const string& nuevoDelimiters) {
    string filtrados;
    bool yaVisto[256] = {false}; 
    for (unsigned char c : nuevoDelimiters) {
        if (!yaVisto[c]) {
            filtrados += (char)c;
            yaVisto[c] = true;
        }
    }
    this->delimiters = filtrados;
    generarMapaPropiedades();
}

void Tokenizador::AnyadirDelimitadoresPalabra(const string& nuevoDelimiters) {
    string temp = this->delimiters;
    for (unsigned char c : nuevoDelimiters) {
        if (!(propiedades[c] & ES_DELIMITADOR)) {
            temp += (char)c;
        }
    }
    DelimitadoresPalabra(temp);
}

string Tokenizador::DelimitadoresPalabra() const { return delimiters; }
void Tokenizador::CasosEspeciales(const bool& nuevoCasosEspeciales) { casosEspeciales = nuevoCasosEspeciales; }
bool Tokenizador::CasosEspeciales() { return casosEspeciales; }
void Tokenizador::PasarAminuscSinAcentos(const bool& nuevoPasarAminuscSinAcentos) { pasarAminuscSinAcentos = nuevoPasarAminuscSinAcentos; }
bool Tokenizador::PasarAminuscSinAcentos() { return pasarAminuscSinAcentos; }

// =========================================================================
// TOKENIZACIÓN (LOGICA PRINCIPAL CORREGIDA)
// =========================================================================

void Tokenizador::Tokenizar(const string& str, list<string>& tokens) const {
    tokens.clear();
    string buffer;
    buffer.reserve(200); 

    int len = str.length();
    int i = 0;

    while (i < len) {
        unsigned char c = (unsigned char)str[i];
        unsigned char mask = propiedades[c];

        // 1. Detectar si es delimitador base
        bool esDelim = (mask & ES_DELIMITADOR);
        if (c == '\n' || c == '\r') esDelim = true;
        if (casosEspeciales && c == ' ') esDelim = true;

        // --- CAMINO RÁPIDO: NO ES DELIMITADOR ---
        if (likely(!esDelim)) {
            buffer.push_back(normalizar(c));
            i++;
            continue;
        }

        // --- ES DELIMITADOR ---
        if (!casosEspeciales) {
            if (!buffer.empty()) {
                tokens.push_back(buffer);
                buffer.clear();
            }
            i++;
            continue;
        }

        // --- HEURÍSTICAS DE CASOS ESPECIALES ---
        bool consumido = false;

        // 1. URL
        if ((mask & ES_URL_SAFE)) {
            size_t blen = buffer.length();
            bool esPrefijoUrl = false;
            if (blen >= 4 && buffer.substr(blen-4) == "http") esPrefijoUrl = true; 
            else if (blen >= 5 && buffer.substr(blen-5) == "https") esPrefijoUrl = true;
            else if (blen >= 3 && buffer.substr(blen-3) == "ftp") esPrefijoUrl = true;

            if (esPrefijoUrl) {
                // REGLA CRÍTICA URL01: Debe haber un carácter válido DESPUÉS.
                // Si estamos al final del string (i + 1 >= len), NO se cumple la regla.
                if (i + 1 < len) {
                    unsigned char nextC = (unsigned char)str[i+1];
                    bool nextEsDelim = (propiedades[nextC] & ES_DELIMITADOR);
                    if (nextC == '\n' || nextC == '\r' || nextC == ' ') nextEsDelim = true;
                    bool nextEsUrlSafe = (propiedades[nextC] & ES_URL_SAFE);

                    // Si el siguiente es delimitador inseguro (ej: espacio), no entramos.
                    // Si el siguiente es delimitador seguro (ej: /), entramos.
                    if (!nextEsDelim || nextEsUrlSafe) {
                        buffer.push_back(c); 
                        i++;
                        while(i < len) {
                            unsigned char nC = (unsigned char)str[i];
                            unsigned char nM = propiedades[nC];
                            
                            // Break si es delim Y NO es safe
                            if ((nM & ES_DELIMITADOR) && !(nM & ES_URL_SAFE)) break;
                            if (nC == ' ' || nC == '\n' || nC == '\r') break;

                            buffer.push_back(nC);
                            i++;
                        }
                        consumido = true;
                    }
                }
            }
        }

        // 2. NÚMEROS
        if (!consumido && (mask & TRIGGER_NUM)) {
            bool inicioNumero = buffer.empty(); 
            bool anteriorEsDigito = (!buffer.empty() && std::isdigit(buffer.back()));
            bool siguienteEsDigito = (i + 1 < len && std::isdigit((unsigned char)str[i+1]));

            if ((anteriorEsDigito && siguienteEsDigito) || (inicioNumero && siguienteEsDigito)) {
                // Validación estricta de pureza hacia adelante
                bool esNumeroValido = true;
                int k = i + 1;
                while (k < len) {
                    unsigned char look = (unsigned char)str[k];
                    if (look == ' ' || look == '\n' || look == '\r') break;
                    
                    bool esDelimFuerte = (propiedades[look] & ES_DELIMITADOR);
                    // Si es delimitador y NO es separador numérico, corta el número
                    if (esDelimFuerte && look != '.' && look != ',') break; 
                    
                    // Si encontramos letras u otros símbolos NO numéricos, invalidamos
                    if (!std::isdigit(look) && look != '.' && look != ',') {
                        esNumeroValido = false;
                        break;
                    }
                    k++;
                }

                if (esNumeroValido) {
                    if (inicioNumero) buffer.push_back('0'); 
                    buffer.push_back(c);
                    i++;
                    while (i < len && std::isdigit((unsigned char)str[i])) {
                         buffer.push_back(str[i]);
                         i++;
                    }
                    consumido = true;
                }
            }
        }

        // 3. E-MAIL
        if (!consumido && (mask & TRIGGER_EMAIL)) { 
            if (!buffer.empty() && buffer.find('@') == string::npos && i + 1 < len) {
                
                // REGLA DE PUREZA DEL PREFIJO (SOLUCIÓN A NUMERO03 Y EMAIL01):
                // Si el buffer ya contiene delimitadores (ej: "10.00" tiene un punto),
                // significa que esos delimitadores fueron consumidos por otra regla 
                // de mayor prioridad (Números o Acrónimos).
                // El Email tiene menor prioridad, así que NO puede "robar" ese token.
                bool prefijoLimpio = true;
                for (char bChar : buffer) {
                    // Importante: Casteo a unsigned char para evitar índices negativos
                    if (propiedades[(unsigned char)bChar] & ES_DELIMITADOR) {
                        prefijoLimpio = false;
                        break;
                    }
                }

                if (prefijoLimpio) {
                    bool esEmailValido = true;
                    
                    // No puede empezar inmediatamente por delimitador inválido
                    unsigned char checkNext = (unsigned char)str[i+1];
                    bool nextIsDelimIni = (propiedades[checkNext] & ES_DELIMITADOR);
                    if (checkNext == ' ' || checkNext == '\n' || checkNext == '\r') nextIsDelimIni = true;
                    if (nextIsDelimIni) esEmailValido = false;

                    // No puede haber un segundo @ más adelante
                    if (esEmailValido) {
                        int k = i + 1;
                        while (k < len) {
                            unsigned char look = (unsigned char)str[k];
                            if (look == ' ' || look == '\n' || look == '\r') break;
                            if (look == '@') { esEmailValido = false; break; } 
                            
                            if (propiedades[look] & ES_DELIMITADOR) {
                                bool esExcep = (look == '.' || look == '-' || look == '_');
                                if (!esExcep) break;
                            }
                            k++;
                        }
                    }

                    if (esEmailValido) {
                        buffer.push_back(c);
                        i++;
                        while(i < len) {
                            unsigned char nC = (unsigned char)str[i];
                            
                            bool esDelimLocal = (propiedades[nC] & ES_DELIMITADOR);
                            if (nC == ' ' || nC == '\n' || nC == '\r') esDelimLocal = true;

                            if (esDelimLocal) {
                                bool esExcep = (nC == '.' || nC == '-' || nC == '_');
                                if (!esExcep) break; 
                                
                                // La excepción debe estar RODEADA
                                if (i + 1 >= len) break;
                                unsigned char nextC2 = (unsigned char)str[i+1];
                                bool nextIsDelim2 = (propiedades[nextC2] & ES_DELIMITADOR);
                                if (nextC2 == ' ' || nextC2 == '\n' || nextC2 == '\r') nextIsDelim2 = true;
                                
                                if (nextIsDelim2) break; 
                            }
                            buffer.push_back(nC);
                            i++;
                        }
                        consumido = true;
                    }
                }
            }
        }

        // 4. ACRÓNIMOS
        if (!consumido && (mask & TRIGGER_ACRO)) { 
            if (!buffer.empty() && i + 1 < len) {
                 if ((unsigned char)str[i+1] != '.') {
                     unsigned char nextC = (unsigned char)str[i+1];
                     bool nextEsDelim = (propiedades[nextC] & ES_DELIMITADOR);
                     if (nextC == ' ' || nextC == '\n' || nextC == '\r') nextEsDelim = true;

                     if (!nextEsDelim) {
                         buffer.push_back(c); 
                     }
                     i++; 
                     consumido = true;
                 }
            }
        }

        // 5. MULTIPALABRA
        if (!consumido && (mask & TRIGGER_MULTI)) { 
             if (!buffer.empty() && i + 1 < len) {
                 unsigned char nextC = (unsigned char)str[i+1];
                 bool nextEsDelim = (propiedades[nextC] & ES_DELIMITADOR);
                 if (nextC == ' ' || nextC == '\n' || nextC == '\r') nextEsDelim = true;
                 
                 if (!nextEsDelim) {
                     buffer.push_back(c);
                     i++;
                     consumido = true;
                 }
             }
        }

        // --- FINALIZACIÓN DE TOKEN ---
        if (!consumido) {
            if (!buffer.empty()) {
                tokens.push_back(buffer);
                buffer.clear();
            }
            i++;
        }
    }

    if (!buffer.empty()) {
         tokens.push_back(buffer);
    }
}

// =========================================================================
// MÉTODOS DE FICHEROS
// =========================================================================

bool Tokenizador::Tokenizar(const string& NomFichEntr, const string& NomFichSal) const {
    struct stat info;
    if (stat(NomFichEntr.c_str(), &info) == 0 && S_ISDIR(info.st_mode)) {
        cerr << "ERROR: El archivo de entrada es un directorio: " << NomFichEntr << endl;
        return false;
    }

    ifstream i(NomFichEntr.c_str());
    if (!i) {
        cerr << "ERROR: No existe el archivo: " << NomFichEntr << endl;
        return false;
    }
    ofstream f(NomFichSal.c_str());
    if (!f) {
        cerr << "ERROR: No se pudo crear el archivo: " << NomFichSal << endl;
        return false;
    }
    string cadena;
    list<string> tokens;
    while (getline(i, cadena)) {
        if (cadena.length() != 0) {
            Tokenizar(cadena, tokens);
            for (const string& t : tokens) {
                f << t << endl; 
            }
        }
    }
    return true;
}

bool Tokenizador::Tokenizar(const string& i) const {
    string f = i + ".tk";
    return Tokenizar(i, f);
}

bool Tokenizador::TokenizarListaFicheros(const string& i) const {
    ifstream lista(i.c_str());
    if (!lista) {
        cerr << "ERROR: No existe el archivo de lista: " << i << endl;
        return false;
    }
    string nombreArchivo;
    bool todoOk = true;
    while (getline(lista, nombreArchivo)) {
        if (!nombreArchivo.empty()) {
            struct stat info;
            if (stat(nombreArchivo.c_str(), &info) == 0 && S_ISDIR(info.st_mode)) {
                cerr << "ERROR: El archivo de la lista es un directorio: " << nombreArchivo << endl;
                todoOk = false;
                continue; 
            }
            if (!Tokenizar(nombreArchivo)) {
                todoOk = false;
            }
        }
    }
    return todoOk;
}

bool Tokenizador::TokenizarDirectorio(const string& dirAIndexar) const {
    DIR* dir = opendir(dirAIndexar.c_str());
    if (dir == NULL) {
        cerr << "ERROR: No existe el directorio: " << dirAIndexar << endl;
        return false;
    }
    struct dirent* entry;
    bool todoOk = true;
    while ((entry = readdir(dir)) != NULL) {
        string nombre = entry->d_name;
        if (nombre == "." || nombre == "..") continue;
        string rutaCompleta = dirAIndexar + "/" + nombre;
        struct stat info;
        if (stat(rutaCompleta.c_str(), &info) != 0) continue;
        if (S_ISDIR(info.st_mode)) {
            if (!TokenizarDirectorio(rutaCompleta)) todoOk = false;
        } else {
            if (!Tokenizar(rutaCompleta)) todoOk = false;
        }
    }
    closedir(dir);
    return todoOk;
}

ostream& operator<<(ostream& os, const Tokenizador& t) {
    os << "DELIMITADORES: " << t.delimiters 
       << " TRATA CASOS ESPECIALES: " << t.casosEspeciales 
       << " PASAR A MINUSCULAS Y SIN ACENTOS: " << t.pasarAminuscSinAcentos;
    return os;
}