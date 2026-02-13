#include "./../include/tokenizador.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h> 

using namespace std;

#define likely(x)       __builtin_expect(!!(x), 1)
#define unlikely(x)     __builtin_expect(!!(x), 0)

// MÉTODOS PRIVADOS
void Tokenizador::generarMapaPropiedades() {
    // Rellena el mapa de propiedades haciendo OR con las propiedades que cumple.

    std::memset(propiedades, 0, sizeof(propiedades)); // Poner todo a 0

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

    propiedades['\n'] |= ES_DELIMITADOR;
    propiedades['\r'] |= ES_DELIMITADOR;

    if (casosEspeciales) {
        propiedades[' '] |= ES_DELIMITADOR;
    }
}

unsigned char Tokenizador::mapaConversion[256];

void Tokenizador::regenerarMapaConversion() {

    for (int i = 0; i < 256; ++i) {
        mapaConversion[i] = (unsigned char)i;
    }

    for (int i = 'A'; i <= 'Z'; ++i) {
        mapaConversion[i] = i + 32;
    }
    
    // --- GRUPO A (À-Å, à-å) ---
    mapaConversion[192] = 'a'; // À
    mapaConversion[193] = 'a'; // Á
    mapaConversion[194] = 'a'; // Â
    mapaConversion[195] = 'a'; // Ã
    mapaConversion[196] = 'a'; // Ä
    mapaConversion[197] = 'a'; // Å
    mapaConversion[224] = 'a'; // à
    mapaConversion[225] = 'a'; // á
    mapaConversion[226] = 'a'; // â
    mapaConversion[227] = 'a'; // ã
    mapaConversion[228] = 'a'; // ä
    mapaConversion[229] = 'a'; // å

    // --- GRUPO E (È-Ë, è-ë) ---
    mapaConversion[200] = 'e'; // È
    mapaConversion[201] = 'e'; // É
    mapaConversion[202] = 'e'; // Ê
    mapaConversion[203] = 'e'; // Ë
    mapaConversion[232] = 'e'; // è
    mapaConversion[233] = 'e'; // é
    mapaConversion[234] = 'e'; // ê
    mapaConversion[235] = 'e'; // ë

    // --- GRUPO I (Ì-Ï, ì-ï) ---
    mapaConversion[204] = 'i'; // Ì
    mapaConversion[205] = 'i'; // Í
    mapaConversion[206] = 'i'; // Î
    mapaConversion[207] = 'i'; // Ï
    mapaConversion[236] = 'i'; // ì
    mapaConversion[237] = 'i'; // í
    mapaConversion[238] = 'i'; // î
    mapaConversion[239] = 'i'; // ï

    // --- GRUPO O (Ò-Ö, Ø, ò-ö, ø) ---
    mapaConversion[210] = 'o'; // Ò
    mapaConversion[211] = 'o'; // Ó
    mapaConversion[212] = 'o'; // Ô
    mapaConversion[213] = 'o'; // Õ
    mapaConversion[214] = 'o'; // Ö
    // 215 es el signo de multiplicación (×), no se toca o se considera delimitador según configuración
    mapaConversion[216] = 'o'; // Ø (O barrada) -> o
    mapaConversion[242] = 'o'; // ò
    mapaConversion[243] = 'o'; // ó
    mapaConversion[244] = 'o'; // ô
    mapaConversion[245] = 'o'; // õ
    mapaConversion[246] = 'o'; // ö
    // 247 es división (÷)
    mapaConversion[248] = 'o'; // ø

    // --- GRUPO U (Ù-Ü, ù-ü) ---
    mapaConversion[217] = 'u'; // Ù
    mapaConversion[218] = 'u'; // Ú
    mapaConversion[219] = 'u'; // Û
    mapaConversion[220] = 'u'; // Ü
    mapaConversion[249] = 'u'; // ù
    mapaConversion[250] = 'u'; // ú
    mapaConversion[251] = 'u'; // û
    mapaConversion[252] = 'u'; // ü

    // --- GRUPO Y (Ý, ý, ÿ) ---
    mapaConversion[221] = 'y'; // Ý
    mapaConversion[253] = 'y'; // ý
    mapaConversion[255] = 'y'; // ÿ

    // --- CASOS ESPECIALES (Ñ y Ç) ---
    // Conservamos la letra pero la pasamos a minúscula
    mapaConversion[209] = 241; // Ñ -> ñ (241)
    mapaConversion[199] = 231; // Ç -> ç (231)
}

char Tokenizador::normalizar(unsigned char &c) const {
    // Pasa a minúsculas y quita acentos si se pide.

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

// CONSTRUCTORES y OPERADORES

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

// MÉTODOS PÚBLICOS

void Tokenizador::DelimitadoresPalabra(const string& nuevoDelimiters) {
    // Establece los delimitadores sin repretidos

    string filtrados;
    filtrados.reserve(nuevoDelimiters.length());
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
    // Añade nuevos delimitadores sin repetir

    string temp;
    temp.reserve(delimiters.length() + nuevoDelimiters.length());
    temp.append(this->delimiters);
    for (unsigned char c : nuevoDelimiters) {
        if (!(propiedades[c] & ES_DELIMITADOR)) {
            temp.push_back((char)c);
        }
    }
    DelimitadoresPalabra(temp);
}

string Tokenizador::DelimitadoresPalabra() const { return delimiters; }
void Tokenizador::CasosEspeciales(const bool& nuevoCasosEspeciales) {
    if (casosEspeciales != nuevoCasosEspeciales) {
        casosEspeciales = nuevoCasosEspeciales;
        generarMapaPropiedades();
    }
}
bool Tokenizador::CasosEspeciales() { return casosEspeciales; }
void Tokenizador::PasarAminuscSinAcentos(const bool& nuevoPasarAminuscSinAcentos) { pasarAminuscSinAcentos = nuevoPasarAminuscSinAcentos; }
bool Tokenizador::PasarAminuscSinAcentos() { return pasarAminuscSinAcentos; }

// TOKENIZAR

void Tokenizador::Tokenizar(const string& str, list<string>& tokens) const {
    tokens.clear();
    string buffer;
    buffer.reserve(16); 

    int len = str.length();
    int i = 0;

    const unsigned char* mapaRapido = mapaConversion;

    while (i < len) {
        unsigned char c = (unsigned char)str[i];
        unsigned char mask = propiedades[c];

        bool esDelim = (mask & ES_DELIMITADOR);

        // No es delimitador -> guardar y siguiente
        if (likely(!esDelim)) {
            //buffer.push_back(mapaRapido[c]);
            buffer.push_back(!pasarAminuscSinAcentos? normalizar(c): c);
            i++;
            continue;
        }

        // Es limitador
        if (!casosEspeciales) { // Caso no especial
            if (!buffer.empty()) {
                tokens.push_back(buffer);
                buffer.clear();
            }
            i++;
            continue;
        }

        // Casos especiales
        bool consumido = false;

        // URL
        if ((mask & ES_URL_SAFE)) {
            // Comprobar si el buffer empieza como una URL: http, https o ftp
            size_t blen = buffer.length();
            bool esPrefijoUrl = false;
            if (blen >= 4 && buffer.compare(blen-4, 4, "http") == 0) esPrefijoUrl = true;
            else if (blen >= 5 && buffer.compare(blen-5, 5, "https") == 0) esPrefijoUrl = true;
            else if (blen >= 3 && buffer.compare(blen-3, 3, "ftp") == 0) esPrefijoUrl = true;

            if (esPrefijoUrl) { // Entonces se "come" todos los caracteres URL_SAFE siguientes hasta encontrar uno prohibido (espacio, salto de línea)
                if (i + 1 < len) {
                    unsigned char nextC = (unsigned char)str[i+1];
                    bool nextEsDelim = (propiedades[nextC] & ES_DELIMITADOR);
                    bool nextEsUrlSafe = (propiedades[nextC] & ES_URL_SAFE);

                    if (!nextEsDelim || nextEsUrlSafe) {
                        buffer.push_back(c); 
                        i++;
                        while(i < len) {
                            unsigned char nC = (unsigned char)str[i];
                            unsigned char nM = propiedades[nC];
                            
                            // Break si es delim Y NO es safe
                            if ((nM & ES_DELIMITADOR) && !(nM & ES_URL_SAFE)) break;

                            buffer.push_back(nC);
                            i++;
                        }
                        consumido = true;
                    }
                }
            }
        }

        // NÚMEROS
        if (!consumido && (mask & TRIGGER_NUM)) {
            // Mira si está rodeado de dígitos (atrás en el buffer y adelante
            bool inicioNumero = buffer.empty(); 
            bool anteriorEsDigito = (!buffer.empty() && std::isdigit(buffer.back()));
            bool siguienteEsDigito = (i + 1 < len && std::isdigit((unsigned char)str[i+1]));

            if ((anteriorEsDigito && siguienteEsDigito) || (inicioNumero && siguienteEsDigito)) {
                
                bool esNumeroValido = true;
                int k = i + 1;
                while (k < len) {
                    unsigned char look = (unsigned char)str[k];
                    
                    bool esDelimN = (propiedades[look] & ES_DELIMITADOR);
                    if (esDelimN && look != '.' && look != ',') break;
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

        // E-MAIL
        if (!consumido && (mask & TRIGGER_EMAIL)) { 
            if (!buffer.empty() && buffer.find('@') == string::npos && i + 1 < len) {
                
                // Comprobar prefijo sin delimitadores
                bool prefijoLimpio = true;
                for (char bChar : buffer) {
                    if (propiedades[(unsigned char)bChar] & ES_DELIMITADOR) {
                        prefijoLimpio = false;
                        break;
                    }
                }

                if (prefijoLimpio) {
                    bool esEmailValido = true;
                    
                    // Comprobar que no haya un delimitador en el siguiennte al @
                    unsigned char checkNext = (unsigned char)str[i+1];
                    bool nextIsDelimIni = (propiedades[checkNext] & ES_DELIMITADOR);
                    nextIsDelimIni = true;
                    if (nextIsDelimIni) esEmailValido = false;

                    // Revisar lo que viene para ver si es un email(como 2º @)
                    if (esEmailValido) {
                        int k = i + 1;
                        while (k < len) {
                            unsigned char look = (unsigned char)str[k];
                            if (look == '@') { esEmailValido = false; break; } 
                            
                            if (propiedades[look] & ES_DELIMITADOR) {
                                bool esExcep = (look == '.' || look == '-' || look == '_');
                                if (!esExcep) break;
                            }
                            k++;
                        }
                    }

                    // Ahora sí a consumir
                    if (esEmailValido) {
                        buffer.push_back(c);
                        i++;
                        while(i < len) {
                            unsigned char nC = (unsigned char)str[i];
                            
                            bool esDelimLocal = (propiedades[nC] & ES_DELIMITADOR);

                            if (esDelimLocal) {
                                bool esExcep = (nC == '.' || nC == '-' || nC == '_');
                                if (!esExcep) break; 
                                
                                // La excepción debe estar RODEADA
                                if (i + 1 >= len) break;
                                unsigned char nextC2 = (unsigned char)str[i+1];
                                bool nextIsDelim2 = (propiedades[nextC2] & ES_DELIMITADOR);
                                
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

        // ACRÓNIMOS
        if (!consumido && (mask & TRIGGER_ACRO)) { 
            if (!buffer.empty() && i + 1 < len) {
                if ((unsigned char)str[i+1] != '.') {
                    unsigned char nextC = (unsigned char)str[i+1];
                    bool nextEsDelim = (propiedades[nextC] & ES_DELIMITADOR);

                    if (!nextEsDelim) buffer.push_back(c);
                    i++;
                    consumido = true;
                 }
            }
        }

        // MULTIPALABRA
        if (!consumido && (mask & TRIGGER_MULTI)) { 
            if (!buffer.empty() && i + 1 < len) {
                unsigned char nextC = (unsigned char)str[i+1];
                bool nextEsDelim = (propiedades[nextC] & ES_DELIMITADOR);
                 
                if (!nextEsDelim) {
                    buffer.push_back(c);
                    i++;
                    consumido = true;
                }
            }
        }

        // Pushear token
        if (!consumido) {
            if (!buffer.empty()) {
                tokens.push_back(buffer);
                buffer.clear();
            }
            i++;
        }
    }

    if (!buffer.empty()) tokens.push_back(buffer);
}

// MÉTODOS DE FICHEROS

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
    
    /*
    string cadena;
    list<string> tokens;
    while (getline(i, cadena)) {
        if (cadena.length() != 0) {
            Tokenizar(cadena, tokens);
            for (const string& t : tokens) {
                f << t << '\n'; // MEJORA endl -> '\n'
            }
        }
    }
    */

    char bufferSalida[8192];  // En el stack, no en heap
    f.rdbuf()->pubsetbuf(bufferSalida, sizeof(bufferSalida));
    
    string cadena;
    while (getline(i, cadena)) {
        if (!cadena.empty()) {
            TokenizarStream(cadena, f);  // ← Sin lista intermedia
        }
    }
    return true;
}

bool Tokenizador::Tokenizar(const string& i) const {
    string f = i + ".tk";
    return Tokenizar(i, f);
}

void Tokenizador::TokenizarStream(const string& str, ostream& salida) const {
    string buffer;
    buffer.reserve(16);
    
    int len = str.length();
    int i = 0;

    while (i < len) {
        unsigned char c = (unsigned char)str[i];
        unsigned char mask = propiedades[c];
        bool esDelim = (mask & ES_DELIMITADOR);

        if (likely(!esDelim)) {
            buffer.push_back(!pasarAminuscSinAcentos? normalizar(c): c);
            i++;
            continue;
        }

        // ... TODA tu lógica de casos especiales ...
        bool consumido = false;

        // URL
        if ((mask & ES_URL_SAFE)) {
            // Comprobar si el buffer empieza como una URL: http, https o ftp
            size_t blen = buffer.length();
            bool esPrefijoUrl = false;
            if (blen >= 4 && buffer.compare(blen-4, 4, "http") == 0) esPrefijoUrl = true;
            else if (blen >= 5 && buffer.compare(blen-5, 5, "https") == 0) esPrefijoUrl = true;
            else if (blen >= 3 && buffer.compare(blen-3, 3, "ftp") == 0) esPrefijoUrl = true;

            if (esPrefijoUrl) { // Entonces se "come" todos los caracteres URL_SAFE siguientes hasta encontrar uno prohibido (espacio, salto de línea)
                if (i + 1 < len) {
                    unsigned char nextC = (unsigned char)str[i+1];
                    bool nextEsDelim = (propiedades[nextC] & ES_DELIMITADOR);
                    bool nextEsUrlSafe = (propiedades[nextC] & ES_URL_SAFE);

                    if (!nextEsDelim || nextEsUrlSafe) {
                        buffer.push_back(c); 
                        i++;
                        while(i < len) {
                            unsigned char nC = (unsigned char)str[i];
                            unsigned char nM = propiedades[nC];
                            
                            // Break si es delim Y NO es safe
                            if ((nM & ES_DELIMITADOR) && !(nM & ES_URL_SAFE)) break;

                            buffer.push_back(nC);
                            i++;
                        }
                        consumido = true;
                    }
                }
            }
        }

        // NÚMEROS
        if (!consumido && (mask & TRIGGER_NUM)) {
            // Mira si está rodeado de dígitos (atrás en el buffer y adelante
            bool inicioNumero = buffer.empty(); 
            bool anteriorEsDigito = (!buffer.empty() && std::isdigit(buffer.back()));
            bool siguienteEsDigito = (i + 1 < len && std::isdigit((unsigned char)str[i+1]));

            if ((anteriorEsDigito && siguienteEsDigito) || (inicioNumero && siguienteEsDigito)) {
                
                bool esNumeroValido = true;
                int k = i + 1;
                while (k < len) {
                    unsigned char look = (unsigned char)str[k];
                    
                    bool esDelimN = (propiedades[look] & ES_DELIMITADOR);
                    if (esDelimN && look != '.' && look != ',') break;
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

        // E-MAIL
        if (!consumido && (mask & TRIGGER_EMAIL)) { 
            if (!buffer.empty() && buffer.find('@') == string::npos && i + 1 < len) {
                
                // Comprobar prefijo sin delimitadores
                bool prefijoLimpio = true;
                for (char bChar : buffer) {
                    if (propiedades[(unsigned char)bChar] & ES_DELIMITADOR) {
                        prefijoLimpio = false;
                        break;
                    }
                }

                if (prefijoLimpio) {
                    bool esEmailValido = true;
                    
                    // Comprobar que no haya un delimitador en el siguiennte al @
                    unsigned char checkNext = (unsigned char)str[i+1];
                    bool nextIsDelimIni = (propiedades[checkNext] & ES_DELIMITADOR);
                    nextIsDelimIni = true;
                    if (nextIsDelimIni) esEmailValido = false;

                    // Revisar lo que viene para ver si es un email(como 2º @)
                    if (esEmailValido) {
                        int k = i + 1;
                        while (k < len) {
                            unsigned char look = (unsigned char)str[k];
                            if (look == '@') { esEmailValido = false; break; } 
                            
                            if (propiedades[look] & ES_DELIMITADOR) {
                                bool esExcep = (look == '.' || look == '-' || look == '_');
                                if (!esExcep) break;
                            }
                            k++;
                        }
                    }

                    // Ahora sí a consumir
                    if (esEmailValido) {
                        buffer.push_back(c);
                        i++;
                        while(i < len) {
                            unsigned char nC = (unsigned char)str[i];
                            
                            bool esDelimLocal = (propiedades[nC] & ES_DELIMITADOR);

                            if (esDelimLocal) {
                                bool esExcep = (nC == '.' || nC == '-' || nC == '_');
                                if (!esExcep) break; 
                                
                                // La excepción debe estar RODEADA
                                if (i + 1 >= len) break;
                                unsigned char nextC2 = (unsigned char)str[i+1];
                                bool nextIsDelim2 = (propiedades[nextC2] & ES_DELIMITADOR);
                                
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

        // ACRÓNIMOS
        if (!consumido && (mask & TRIGGER_ACRO)) { 
            if (!buffer.empty() && i + 1 < len) {
                if ((unsigned char)str[i+1] != '.') {
                    unsigned char nextC = (unsigned char)str[i+1];
                    bool nextEsDelim = (propiedades[nextC] & ES_DELIMITADOR);

                    if (!nextEsDelim) buffer.push_back(c);
                    i++;
                    consumido = true;
                 }
            }
        }

        // MULTIPALABRA
        if (!consumido && (mask & TRIGGER_MULTI)) { 
            if (!buffer.empty() && i + 1 < len) {
                unsigned char nextC = (unsigned char)str[i+1];
                bool nextEsDelim = (propiedades[nextC] & ES_DELIMITADOR);
                 
                if (!nextEsDelim) {
                    buffer.push_back(c);
                    i++;
                    consumido = true;
                }
            }
        }

        if (!consumido) {
            if (!buffer.empty()) {
                salida << buffer << '\n';
                buffer.clear();
            }
            i++;
        }
    }

    if (!buffer.empty()) {
        salida << buffer << '\n';
    }
}

bool Tokenizador::TokenizarListaFicheros(const string& i) const {
    // Tokeniza los archivos listados dentro del archivo pasado.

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
