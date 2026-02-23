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

// CONSTRUCTORES y OPERADORES

Tokenizador::Tokenizador() {
    casosEspeciales = true;
    pasarAminuscSinAcentos = false;
    buffer.reserve(16);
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
void Tokenizador::DelimitadoresPalabra(const string& nuevoDelimiters) {
    // Establece los delimitadores sin repretidos

    std::memset(propiedades, 0, sizeof(propiedades)); 

    // SIEMPRE IGUALES
    // Básicos
    for (int i = '0'; i <= '9'; ++i) propiedades[i] |= ES_DIGITO;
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
    // Otros
    propiedades['\n'] |= ES_DELIMITADOR;
    propiedades['\r'] |= ES_DELIMITADOR;

    if (casosEspeciales) {
        propiedades[' '] |= ES_DELIMITADOR;
    }

    // VARÍAN
    this->delimiters.clear();
    this->delimiters.reserve(nuevoDelimiters.length());

    for (unsigned char c : nuevoDelimiters) {
        if (!(propiedades[c] & ES_DELIMITADOR)) {
            propiedades[c] |= ES_DELIMITADOR;
            this->delimiters += (char)c;
        }
    }
}

void Tokenizador::AnyadirDelimitadoresPalabra(const string& nuevoDelimiters) {
    // Añade nuevos delimitadores sin repetir

    DelimitadoresPalabra(this->delimiters + nuevoDelimiters);
}
string Tokenizador::DelimitadoresPalabra() const { return delimiters; }
void Tokenizador::CasosEspeciales(const bool& nuevoCasosEspeciales) {
    if (casosEspeciales != nuevoCasosEspeciales) {
        casosEspeciales = nuevoCasosEspeciales;
        DelimitadoresPalabra(this->delimiters);
    }
}
bool Tokenizador::CasosEspeciales() { return casosEspeciales; }
void Tokenizador::PasarAminuscSinAcentos(const bool& nuevoPasarAminuscSinAcentos) { pasarAminuscSinAcentos = nuevoPasarAminuscSinAcentos; }
bool Tokenizador::PasarAminuscSinAcentos() { return pasarAminuscSinAcentos; }

// TOKENIZAR
void Tokenizador::Tokenizar(const string& str, list<string>& tokens) const {
    tokens.clear();
    buffer.clear();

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
            buffer.push_back(pasarAminuscSinAcentos? mapaConversion[c]: c);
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
            if (blen >= 4 && std::memcmp(buffer.data() + blen - 4, "http", 4) == 0) esPrefijoUrl = true;
            else if (blen >= 5 && std::memcmp(buffer.data() + blen-5, "https", 5) == 0) esPrefijoUrl = true;
            else if (blen >= 3 && std::memcmp(buffer.data() + blen-3, "ftp", 3) == 0) esPrefijoUrl = true;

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
            bool anteriorEsDigito = (!buffer.empty() && (propiedades[buffer.back()] & ES_DIGITO));
            bool siguienteEsDigito = (i + 1 < len && (propiedades[(unsigned char)str[i+1]] & ES_DIGITO));

            if ((anteriorEsDigito && siguienteEsDigito) || (inicioNumero && siguienteEsDigito)) {
                
                bool esNumeroValido = true;
                int k = i + 1;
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
                    if (inicioNumero) buffer.push_back('0');
                    buffer.push_back(c);
                    i++;
                    while (i < len && (propiedades[(unsigned char)str[i]] & ES_DIGITO)) {
                         buffer.push_back(str[i]);
                         i++;
                    }
                    consumido = true;
                }
            }
        }

        // E-MAIL
        if (!consumido && (mask & TRIGGER_EMAIL)) { 
             // Usamos mask directamente. Si es delimitador, intentamos puentearlo.
            bool esSeparador = (mask & ES_DELIMITADOR);

            // Solo procesamos si NO es un separador explícito
            // Nota: Aquí validamos también que no haya cosas raras como '/' en el buffer usando isalnum o la nueva máscara
            if (!esSeparador && !buffer.empty() && buffer.find('@') == string::npos && i + 1 < len) {
                
                // Comprobar prefijo limpio... (igual que antes)
                bool prefijoLimpio = true;
                for (char bChar : buffer) {
                    if (propiedades[(unsigned char)bChar] & ES_DELIMITADOR) {
                        prefijoLimpio = false; break;
                    }
                }

                if (prefijoLimpio) {
                    bool esEmailValido = true;
                    unsigned char checkNext = (unsigned char)str[i+1];
                    
                    // Si el siguiente es delimitador, fallo inmediato
                    if (propiedades[checkNext] & ES_DELIMITADOR) esEmailValido = false;

                    // Validar DOMINIO
                    if (esEmailValido) {
                        int k = i + 1;
                        while (k < len) {
                            unsigned char look = (unsigned char)str[k];
                            unsigned char mLook = propiedades[look]; // Usamos la máscara local
                            
                            if (look == '@') { esEmailValido = false; break; }

                            // LÓGICA OPTIMIZADA AQUÍ
                            if (mLook & ES_DELIMITADOR) {
                                // Si es delimitador, SOLO permitimos si tiene el bit ES_EMAIL_SAFE
                                if (!(mLook & ES_EMAIL_SAFE)) break; // Corta el email

                                // Si es safe, verificar que no sea el final (check lookahead)
                                if (k + 1 >= len) { esEmailValido = false; break; }
                                unsigned char nextC = (unsigned char)str[k+1];
                                
                                // El siguiente NO puede ser delimitador (salvo que sea otra excepción segura)
                                if ((propiedades[nextC] & ES_DELIMITADOR) && !(propiedades[nextC] & ES_EMAIL_SAFE)) {
                                     esEmailValido = false; break;
                                }
                            } else {
                                // Validación estricta para evitar casos como "aaa@10/12/85"
                                // Si no es delimitador ni alfanumérico (ej: '/'), cortamos.
                                if (!isalnum(look)) { esEmailValido = false; break; }
                            }
                            k++;
                        }
                    }

                    // Consumir
                    if (esEmailValido) {
                        buffer.push_back(c);
                        i++;
                        while(i < len) {
                            unsigned char nC = (unsigned char)str[i];
                            unsigned char mNc = propiedades[nC];

                            // LÓGICA OPTIMIZADA AQUÍ TAMBIÉN
                            if (mNc & ES_DELIMITADOR) {
                                // Si no es seguro, paramos
                                if (!(mNc & ES_EMAIL_SAFE)) break;
                                
                                // Si es seguro, miramos adelante
                                if (i + 1 >= len) break;
                                unsigned char nextC2 = (unsigned char)str[i+1];
                                // Si el siguiente es delim prohibido, paramos
                                if ((propiedades[nextC2] & ES_DELIMITADOR) && !(propiedades[nextC2] & ES_EMAIL_SAFE)) break;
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
    // Comprobaciones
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
    
    // Buffer
    char bufferSalida[8192];
    f.rdbuf()->pubsetbuf(bufferSalida, sizeof(bufferSalida));
    
    // Entrada
    /*
    string cadena;
    while (getline(i, cadena)) {
        if (!cadena.empty()) {
            TokenizarStream(cadena, f);
        }
    }
    */
    char lineaEntrada[512];
    while (i.getline(lineaEntrada, sizeof(lineaEntrada))) {
        size_t leidos = i.gcount(); 
        
        if (leidos > 0)
            TokenizarStream(std::string_view(lineaEntrada), f);  
    }
    return true;
}

bool Tokenizador::Tokenizar(const string& i) const {
    string f = i + ".tk";
    return Tokenizar(i, f);
}

void Tokenizador::TokenizarStream(string_view str, ostream& salida) const {    
    int len = str.length();
    int i = 0;
    buffer.clear();

    unsigned char mask;
    unsigned char c;

    while (i < len) {
        c = (unsigned char)str[i];
        mask = propiedades[c];

        if (likely(!(mask & ES_DELIMITADOR))) {
            buffer.push_back(pasarAminuscSinAcentos? mapaConversion[c]: c);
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
                    if (inicioNumero) buffer.push_back('0');
                    buffer.append(str, i, k - i);
                    i = k-1;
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

                    // lookahead
                    if (esEmailValido) {
                        int k = i + 1;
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
                                bool nnM = propiedades[nnC];
                                if (nnM & ES_DELIMITADOR) break; // no puede estar rodeado de delimitadores
                            }
                            k++;
                        }
                    }

                    // consumir
                    if (esEmailValido) {
                        buffer.append(str, i, k - i);
                        i = k-1;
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
