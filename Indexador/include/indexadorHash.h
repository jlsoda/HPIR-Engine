#include <iostream>
#include <string>
#include <fstream>
#include <unordered_map>
#include <unordered_set>
#include "indexadorInformacion.h"
#include "tokenizador.h"

using namespace std;

class IndexadorHash {

    friend ostream& operator<<(ostream& s, const IndexadorHash& p) {
        s << "Fichero con el listado de palabras de parada: " << p.ficheroStopWords << endl;
        s << "Tokenizador: " << p.tok << endl;
        s << "Directorio donde se almacenara el indice generado: " << p.directorioIndice << endl;
        s << "Stemmer utilizado: " << p.tipoStemmer << endl;
        s << "Informacion de la coleccion indexada: " << p.informacionColeccionDocs << endl;
        s << "Se almacenaran las posiciones de los terminos: " << p.almacenarPosTerm;

        return s;
    }

public:

    IndexadorHash(const string& fichStopWords, const string& delimitadores, const bool& detectComp, const bool& minuscSinAcentos, const string& dirIndice, const int& tStemmer, const bool& almPosTerm) {
        if (!extraerStopWords(fichStopWords)) return 1;
        // incializar el tokenizador
        this->tok = new Tokenizador(delimitadores, detectComp, minuscSinAcentos);
        this->directorioIndice = dirIndice == "" ? "." : dirIndice;
        this->tipoStemmer = tStemmer; // 0 = no, 1 = Porter para español, 2 = Porter para inglés
        this->almacenarPosTerm = almPosTerm;
    };
    
    IndexadorHash(const string& directorioIndexacion) {
        // Inicializar a partir de una indexación previa almacenada en “directorioIndexacion”
        // mediante el método “bool GuardarIndexacion()”.
        // En caso que no exista el directorio o que no contenga los datos de la indexación se tratará la excepción correspondiente
    };
    
    IndexadorHash(const IndexadorHash&);

    ~IndexadorHash();

    IndexadorHash& operator= (const IndexadorHash&);

    bool Indexar(const string& ficheroDocumentos);
    
    bool IndexarDirectorio(const string& dirAIndexar);
    
    bool GuardarIndexacion() const {
        // Se guardará en disco duro (directorio contenido en la variable
privada “directorioIndice”) la indexación actualmente en memoria
(incluidos todos los parámetros de la parte privada, incluida la
indexación de la pregunta). La forma de almacenamiento la determinará el
alumno. El objetivo es que esta indexación se pueda recuperar
posteriormente mediante el constructor “IndexadorHash(const string&
directorioIndexacion)”.
Por ejemplo, supongamos que se ejecuta esta secuencia de comandos:
“IndexadorHash a(“./fichStopWords.txt”, “[ ,.”,“./dirIndexPrueba”, 0, false);
a.Indexar(“./fichConDocsAIndexar.txt”);
a.GuardarIndexacion();”,
entonces mediante el comando: “IndexadorHash b(“./dirIndexPrueba”);”
se recuperará la indexación realizada en la secuencia anterior, cargándola en “b”
// Devuelve falso si no finaliza la operación (p.ej. por falta de
memoria, o el nombre del directorio contenido en “directorioIndice” no
es correcto), mostrando el mensaje de error correspondiente, vaciando
los ficheros generados.
// En caso que no existiese el directorio directorioIndice, habría que
crearlo previamente
    };
    
    bool RecuperarIndexacion (const string& directorioIndexacion);

    void ImprimirIndexacion() const {
        cout << "Terminos indexados: " << endl;
        // A continuacion aparecera un listado del contenido del campo privado "indice"...
        cout << "Documentos indexados: " << endl;
        // A continuacion aparecera un listado del contenido del campo privado "indiceDocs"...
    }

    bool IndexarPregunta(const string& preg);
    
    bool DevuelvePregunta(string& preg) const; 

    bool DevuelvePregunta(const string& word, InformacionTerminoPregunta& inf) const; 

    bool DevuelvePregunta(InformacionPregunta& inf) const; 

    void ImprimirIndexacionPregunta() {
        cout << "Pregunta indexada: " << pregunta << endl;
        cout << "Terminos indexados en la pregunta: " << endl;
        cout << "Informacion de la pregunta: " << infPregunta << endl;
    }

    void ImprimirPregunta() {
        cout << "Pregunta indexada: " << pregunta << endl;
        cout << "Informacion de la pregunta: " << infPregunta << endl;
    }

    bool Devuelve(const string& word, InformacionTermino& inf) const; 

    bool Devuelve(const string& word, const string& nomDoc, InfTermDoc& InfDoc) const;  

    bool Existe(const string& word) const;   

    bool BorraDoc(const string& nomDoc); 

    void VaciarIndiceDocs(); 

    void VaciarIndicePreg(); 

    int NumPalIndexadas() const; 

    string DevolverFichPalParada () const; 

    void ListarPalParada() const; 

    int NumPalParada() const; 

    string DevolverDelimitadores () const; 

    bool DevolverCasosEspeciales () const;

    bool DevolverPasarAminuscSinAcentos () const;

    bool DevolverAlmacenarPosTerm () const;

    string DevolverDirIndice () const; 

    int DevolverTipoStemming () const; 

    void ListarInfColeccDocs() const; 

    void ListarTerminos() const; 

    bool ListarTerminos(const string& nomDoc) const; 

    void ListarDocs() const; 

    bool ListarDocs(const string& nomDoc) const; 

private:    
    IndexadorHash() {
        // Debe de tener ya:
        //  - Directorio de la colección
        //  - Pregunta
        //  - ficheroStopWords
        //  - directorioIndice
        //  - tipoStemmer
        //  - almacenarPosTerm
    };
    unordered_map<string, InformacionTermino> indice;// accesible por termino 
    unordered_map<string, InfDoc> indiceDocs;       // accesible por nom del doc
    InfColeccionDocs informacionColeccionDocs;      // stats de la colección
    string pregunta;
    unordered_map<string, InformacionTerminoPregunta> indicePregunta;    
    InformacionPregunta infPregunta;    
    unordered_set<string> stopWords;
    string ficheroStopWords;
    Tokenizador tok;    
    string directorioIndice;
    int tipoStemmer;
    bool almacenarPosTerm;

    bool  extraerStopWords(string ficheroStopWords) {
        // se pude optimizar tanto el prereservar en el string como en unordered_map
        ifstream fstopWords(ficheroStopWords);
        string linea;
        if (fstopWords.is_open()){
            while(getline(fstopWords, linea)) this->stopWords.insert(linea);
            fstopWords.close();
            return true;
        }

        cerr << "Error al intentar abrir el archivo de las stop words."
        return false;
    }
};