#include <iostream>
#include <string>
#include <fstream>
#include <unordered_map>
#include <unordered_set>
#include "indexadorInformacion.h"
#include "tokenizador.h"
#include "stemmer.h"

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

    IndexadorHash(const string& fichStopWords, const string& delimitadores,
              const bool& detectComp, const bool& minuscSinAcentos,
              const string& dirIndice, const int& tStemmer, const bool& almPosTerm);
    
    IndexadorHash(const string& directorioIndexacion);
        // Inicializar a partir de una indexación previa almacenada en “directorioIndexacion”
        // mediante el método “bool GuardarIndexacion()”.
        // En caso que no exista el directorio o que no contenga los datos de la indexación se tratará la excepción correspondiente
    
    IndexadorHash(const IndexadorHash&);

    ~IndexadorHash();

    IndexadorHash& operator= (const IndexadorHash&);

    bool Indexar(const string& ficheroDocumentos);
    
    bool IndexarDirectorio(const string& dirAIndexar);
    
    bool GuardarIndexacion() const;
    
    bool RecuperarIndexacion (const string& directorioIndexacion);

    void ImprimirIndexacion() const;

    bool IndexarPregunta(const string& preg);
    
    bool DevuelvePregunta(string& preg) const; 

    bool DevuelvePregunta(const string& word, InformacionTerminoPregunta& inf) const; 

    bool DevuelvePregunta(InformacionPregunta& inf) const; 

    void ImprimirIndexacionPregunta();

    void ImprimirPregunta();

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
    vector<string> stopWordsInit;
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
            while(getline(fstopWords, linea)){

                this->stopWords.insert(linea);
                this->stopWordsInit.push_back(linea);
            }
            fstopWords.close();
            return true;
        }

        cerr << "Error al intentar abrir el archivo de las stop words.";
        return false;
    }
    void indexarFichero(const string& ruta, stemmerPorter& stem);
};