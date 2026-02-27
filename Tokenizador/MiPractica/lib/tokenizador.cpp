#include "./../include/tokenizador.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h> 

#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>

using namespace std;

#define likely(x)       __builtin_expect(!!(x), 1)
#define unlikely(x)     __builtin_expect(!!(x), 0)

// CONSTRUCTORES y OPERADORES

Tokenizador::Tokenizador() {
    casosEspeciales = true;
    pasarAminuscSinAcentos = false;
    buffer.reserve(100);
    const string def = ",;:.-/+*\\ '\"{}[]()<>?!&#=\t@"; 
    DelimitadoresPalabra(def);
}

Tokenizador::Tokenizador(const string& delimitadoresPalabra, const bool& kcasosEspeciales, const bool& minuscSinAcentos) {
    casosEspeciales = kcasosEspeciales;
    pasarAminuscSinAcentos = minuscSinAcentos;
    buffer.reserve(16);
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

// setters
void Tokenizador::CasosEspeciales(const bool& nuevoCasosEspeciales) {
    if (casosEspeciales != nuevoCasosEspeciales) {
        casosEspeciales = nuevoCasosEspeciales;
        DelimitadoresPalabra(this->delimiters);
    }
}
void Tokenizador::PasarAminuscSinAcentos(const bool& nuevoPasarAminuscSinAcentos) { pasarAminuscSinAcentos = nuevoPasarAminuscSinAcentos; }
void Tokenizador::DelimitadoresPalabra(const string& nuevoDelimiters) {
    // Establece los delimitadores sin repretidos
    const string copiaDelimitadores = nuevoDelimiters;
    std::memset(propiedades, 0, sizeof(propiedades));

    // SIEMPRE IGUALES
    for (int i = '0'; i <= '9'; ++i) propiedades[i] |= ES_DIGITO;
    propiedades['\n'] |= ES_DELIMITADOR;
    propiedades['\r'] |= ES_DELIMITADOR;

    if (casosEspeciales) {
        propiedades[' '] |= ES_DELIMITADOR;
        const string urlSafe = "_:/.?&-=#@";
        for (unsigned char c : urlSafe) propiedades[c] |= ES_URL_SAFE;
        // Email safe aun siendo delimitadores
        propiedades['.'] |= ES_EMAIL_SAFE;
        propiedades['-'] |= ES_EMAIL_SAFE;
        propiedades['_'] |= ES_EMAIL_SAFE;
        // Triggers
        propiedades['@'] |= TRIGGER_EMAIL;
        propiedades['.'] |= (TRIGGER_ACRO | TRIGGER_NUM);
        propiedades[','] |= TRIGGER_NUM;
        propiedades['-'] |= TRIGGER_MULTI;
    }

    // VARÍAN
    this->delimiters.clear();
    this->delimiters.reserve(copiaDelimitadores.length());

    for (unsigned char c : copiaDelimitadores) {
        if (!(propiedades[c] & ES_DELIMITADOR)) {
            propiedades[c] |= ES_DELIMITADOR;
            this->delimiters += (char)c;
        }
    }
}

// getters
string Tokenizador::DelimitadoresPalabra() const { return delimiters; }
bool Tokenizador::CasosEspeciales() { return casosEspeciales; }
bool Tokenizador::PasarAminuscSinAcentos() { return pasarAminuscSinAcentos; }

// otros
void Tokenizador::AnyadirDelimitadoresPalabra(const string& nuevoDelimiters) {DelimitadoresPalabra(this->delimiters + nuevoDelimiters);}

// TOKENIZAR
template<typename Output>
void Tokenizador::TokenizarImpl(string_view str, Output& salida) const {   
    int len = str.length();
    int i = 0;
    buffer.clear();

    unsigned char mask;
    unsigned char c;

    while (i < len) {
        c = (unsigned char)str[i];
        mask = propiedades[c];

        if (likely(!(mask & ES_DELIMITADOR))) {
            buffer.push_back(pasarAminuscSinAcentos? tokDetail::mapaConversion[c]: c);
            i++;
            continue;
        }

        bool consumido = false;

        // URL
        if ((mask & ES_URL_SAFE)) {
            // Comprobar si el buffer empieza como una URL: http, https o ftp
            size_t blen = buffer.length();
            bool esPrefijoUrl = (blen >= 5 && std::memcmp(buffer.data() + blen - 5, "https", 5) == 0) ||
               (blen >= 4 && std::memcmp(buffer.data() + blen - 4, "http", 4) == 0) ||
               (blen >= 3 && std::memcmp(buffer.data() + blen - 3, "ftp", 3) == 0);

            if (esPrefijoUrl) { // se "come" todos los URL_SAFE
                if (i + 1 < len) {
                    unsigned char nextC = (unsigned char)str[i+1];
                    bool nextEsDelim = (propiedades[nextC] & ES_DELIMITADOR);
                    bool nextEsUrlSafe = (propiedades[nextC] & ES_URL_SAFE);

                    if (!nextEsDelim || nextEsUrlSafe) {
                        int inicio = i;
                        i+=2;
                        unsigned char nM;
                        while(i < len) {
                            nM = propiedades[(unsigned char)str[i]];
                            if ((nM & ES_DELIMITADOR) && !(nM & ES_URL_SAFE)) break;
                            i++;
                        }
                        buffer.append(str, inicio, i - inicio);
                        consumido = true;
                    }
                }
            }
        }

        // NÚMEROS
        if (!consumido && (mask & TRIGGER_NUM)) {
            // Mira si está rodeado de dígitos (atrás en el buffer y adelante)
            bool inicioNumero = buffer.empty(); 
            bool anteriorEsDigito = (!buffer.empty() && (propiedades[buffer.back()] & ES_DIGITO));
            bool siguienteEsDigito = (i + 1 < len && (propiedades[(unsigned char)str[i+1]] & ES_DIGITO));

            if ((anteriorEsDigito && siguienteEsDigito) || (inicioNumero && siguienteEsDigito)) {
                
                bool esNumeroValido = true;
                int k = i + 2;
                while (k < len) {
                    unsigned char look = (unsigned char)str[k];
                    bool esDelimN = (propiedades[look] & ES_DELIMITADOR);
                    if (esDelimN && look != '.' && look != ',') break;
                    if (!(propiedades[look] & ES_DIGITO) && look != '.' && look != ',') {
                        esNumeroValido = false;
                        break;
                    }
                    k++;
                }

                if (esNumeroValido) {
                    while (k > i + 1 && (str[k-1] == '.' || str[k-1] == ',')) {
                        k--;
                    }
                    if (inicioNumero) buffer.push_back('0');
                    buffer.append(str, i, k - i);
                    i = k;
                    consumido = true;
                }
            }
        }

        // E-MAIL
        if (!consumido && (mask & TRIGGER_EMAIL)) { 
            if (i + 1 < len && !buffer.empty() && !(propiedades[(unsigned char)str[i+1]] & ES_DELIMITADOR)) {
                
                // Comprobar prefijo
                bool prefijoLimpio = true;
                unsigned char m;
                for (char bChar : buffer) {
                    m = propiedades[(unsigned char)bChar];
                    if (m & ES_DELIMITADOR) {
                        prefijoLimpio = false;
                        break;
                    }
                }

                if (prefijoLimpio) {
                    bool esEmailValido = true;
                    int k = i + 1;

                    // lookahead
                    if (esEmailValido) {
                        unsigned char look;
                        unsigned char lookM;
                        while (k < len) {
                            look = (unsigned char)str[k];
                            lookM = propiedades[look];
                            if (look == '@') { esEmailValido = false; break; } 
                            
                            if (lookM & ES_DELIMITADOR) {
                                if (!(lookM & ES_EMAIL_SAFE)) break;

                                // debe estar rodeado
                                if (k+1 >= len) break; // terminamos
                                unsigned char nnC = (unsigned char)str[k+1];
                                unsigned char nnM = propiedades[nnC];
                                if (nnM & ES_DELIMITADOR) break; // no puede estar rodeado de delimitadores
                            }
                            k++;
                        }
                    }

                    // consumir
                    if (esEmailValido) {
                        buffer.append(str, i, k - i);
                        i = k;
                        consumido = true;
                    }
                }
            }
        }

        //ACRÓNIMOS
        if (!consumido && (mask & TRIGGER_ACRO)) { 
            if (!buffer.empty() && i + 1 < len) { // está rodeado
                // que sea de letras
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
                pushToken(salida, buffer);
                buffer.clear();
            }
            i++;
        }
    }

    if (!buffer.empty()) {
        pushToken(salida, buffer);
    }
}

template void Tokenizador::TokenizarImpl<std::list<std::string>>(std::string_view, std::list<std::string>&) const;
template void Tokenizador::TokenizarImpl<std::ostream>(std::string_view, std::ostream&) const;

// MÉTODOS DE FICHEROS

// bool Tokenizador::Tokenizar(const string& NomFichEntr, const string& NomFichSal) const {
//     // Comprobaciones
//     struct stat info;
//     if (stat(NomFichEntr.c_str(), &info) == 0 && S_ISDIR(info.st_mode)) {
//         cerr << "ERROR: El archivo de entrada es un directorio: " << NomFichEntr << endl;
//         return false;
//     }
//     ifstream i(NomFichEntr.c_str());
//     if (!i) {
//         cerr << "ERROR: No existe el archivo: " << NomFichEntr << endl;
//         return false;
//     }
//     ofstream f;
    
//     // Buffer
//     char bufferSalida[1024*1024];
//     f.rdbuf()->pubsetbuf(bufferSalida, sizeof(bufferSalida));
//     f.open(NomFichSal.c_str());
//     if (!f) {
//         cerr << "ERROR: No se pudo crear el archivo: " << NomFichSal << endl;
//         return false;
//     }
    
//     // Entrada
//     /*
//     string cadena;
//     while (getline(i, cadena)) {
//         if (!cadena.empty()) {
//             TokenizarStream(cadena, f);
//         }
//     }
//     */
//     char lineaEntrada[256];
//     while (i.getline(lineaEntrada, sizeof(lineaEntrada))) {
//         size_t leidos = i.gcount(); 
        
//         if (leidos > 0)
//             TokenizarStream(std::string_view(lineaEntrada), f);  
//     }
//     return true;
// }

bool Tokenizador::Tokenizar(const string& NomFichEntr, const string& NomFichSal) const {
    // Comprobar
    struct stat info;
    if (stat(NomFichEntr.c_str(), &info) != 0 || S_ISDIR(info.st_mode)) {
        cerr << "El archivo " << NomFichEntr << " no existe" << endl;
        return false;
    }

    // Leer
    FILE* i = fopen(NomFichEntr.c_str(), "rb");
    if (!i) {
        cerr << "ERROR: No se pudo abrir el archivo: " << NomFichEntr << endl;
        return false;
    }

    size_t fileSize = info.st_size;
    std::string contenido;
    
    if (fileSize > 0) {
        contenido.resize(fileSize);
        size_t leidos = fread(contenido.data(), 1, fileSize, i);
    }
    fclose(i);

    // Escribir
    ofstream f;
    std::vector<char> bufferSalida(1024 * 1024); 
    f.rdbuf()->pubsetbuf(bufferSalida.data(), bufferSalida.size());
    
    f.open(NomFichSal.c_str());
    if (!f) {
        cerr << "ERROR: No se pudo crear el archivo: " << NomFichSal << endl;
        return false;
    }

    // TOKENIZACIÓN
    if (!contenido.empty()) {
        TokenizarStream(contenido, f);
    }

    return true;
}

bool Tokenizador::Tokenizar(const string& i) const {
    string f = i + ".tk";
    return Tokenizar(i, f);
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

    string rutaCompleta = dirAIndexar + "/";
    size_t longitudBase = rutaCompleta.length(); // Guardamos dónde termina la barra '/'
    
    struct dirent* entry;
    bool todoOk = true;
    
    while ((entry = readdir(dir)) != NULL) {
        // Obtenemos el nombre directamente del puntero char de C para evitar crear un std::string
        const char* nombre = entry->d_name; 
        
        // Comparamos usando la función de C (strcmp) que es rapidísima
        if (strcmp(nombre, ".") == 0 || strcmp(nombre, "..") == 0) continue;
        
        // 2. Aquí está la magia: 
        rutaCompleta.resize(longitudBase); // Cortamos el string hasta la barra '/' (borrando el archivo anterior)
        rutaCompleta.append(nombre); // Añadimos el nuevo nombre (reutilizando la memoria que el string ya tiene reservada)
        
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
