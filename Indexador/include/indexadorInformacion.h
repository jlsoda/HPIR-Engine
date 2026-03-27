#include <iostream>
#include <unordered_map>
#include <list>

// Si decides implementar 'Fecha' en un archivo separado, descomenta la siguiente línea:
// #include "Fecha.h" 
// O si usas bibliotecas estándar para el tiempo: #include <chrono> o #include <ctime>

using namespace std;

// Información de un término en un documento
class InfTermDoc { 
    friend ostream& operator<<(ostream& s, const InfTermDoc& p);
public:
    InfTermDoc (const InfTermDoc &);
    InfTermDoc () {this->ft = 0;};
    ~InfTermDoc () {this->ft = 0;}; 
    InfTermDoc & operator= (const InfTermDoc &);

private:
    int ft; // Frecuencia del término en el documento
    list<int> posTerm;  
};

ostream& operator<<(ostream& s, const InfTermDoc& p) {
    s << "ft: " << p.ft;
    // Iteración de p.posTerm iría aquí
    return s;
}

// Información de un termino en la colección
class InformacionTermino { 
    friend ostream& operator<<(ostream& s, const InformacionTermino& p);
public:
    InformacionTermino (const InformacionTermino &);
    InformacionTermino () {this->ftc = 0;};
    ~InformacionTermino () {this->ftc = 0; l_docs.clear();};
    InformacionTermino & operator= (const InformacionTermino &);

private:
    int ftc;    // Frecuencia total del término en la colección
    unordered_map<int, InfTermDoc> l_docs; 
};

ostream& operator<<(ostream& s, const InformacionTermino& p) {
    s << "Frecuencia total: " << p.ftc << "\tfd: " << p.l_docs.size();
    // Iteración de p.l_docs iría aquí
    return s;
}

class Fecha {
    // Definición temporal de Fecha para que compile
};

class InfDoc { 
    friend ostream& operator<<(ostream& s, const InfDoc& p);
public:
    InfDoc (const InfDoc &);
    InfDoc ();  
    ~InfDoc ();
    InfDoc & operator= (const InfDoc &);

private:
    int idDoc;  
    int numPal; 
    int numPalSinParada;    
    int numPalDiferentes;   
    int tamBytes;   
    Fecha fechaModificacion;
};

ostream& operator<<(ostream& s, const InfDoc& p) {
    s << "idDoc: " << p.idDoc << "\tnumPal: " << p.numPal << "\tnumPalSinParada: " << p.numPalSinParada << "\tnumPalDiferentes: " << p.numPalDiferentes << "\ttamBytes: " << p.tamBytes;
    return s;
}

class InfColeccionDocs { 
    friend ostream& operator<<(ostream& s, const InfColeccionDocs& p);
public:
    InfColeccionDocs (const InfColeccionDocs &);
    InfColeccionDocs ();
    ~InfColeccionDocs ();
    InfColeccionDocs & operator= (const InfColeccionDocs &);

private:
    int numDocs;    
    int numTotalPal;    
    int numTotalPalSinParada;
    int numTotalPalDiferentes;  
    int tamBytes;   
};

ostream& operator<<(ostream& s, const InfColeccionDocs& p) {
    s << "numDocs: " << p.numDocs << "\tnumTotalPal: " << p.numTotalPal << "\tnumTotalPalSinParada: " << p.numTotalPalSinParada << "\tnumTotalPalDiferentes: " << p.numTotalPalDiferentes << "\ttamBytes: " << p.tamBytes;
    return s;
}

class InformacionTerminoPregunta { 
    friend ostream& operator<<(ostream& s, const InformacionTerminoPregunta& p);
public:
    InformacionTerminoPregunta (const InformacionTerminoPregunta &);
    InformacionTerminoPregunta ();
    ~InformacionTerminoPregunta ();
    InformacionTerminoPregunta & operator= (const InformacionTerminoPregunta &);

private:
    int ft; 
    list<int> posTerm;  
};

ostream& operator<<(ostream& s, const InformacionTerminoPregunta& p) {
    s << "ft: " << p.ft;
    // Iteración de p.posTerm iría aquí
    return s;
}

class InformacionPregunta { 
    friend ostream& operator<<(ostream& s, const InformacionPregunta& p);
public:
    InformacionPregunta (const InformacionPregunta &);
    InformacionPregunta (); 
    ~InformacionPregunta ();
    InformacionPregunta & operator= (const InformacionPregunta &);

private:
    int numTotalPal;    
    int numTotalPalSinParada;
    int numTotalPalDiferentes;  
};

ostream& operator<<(ostream& s, const InformacionPregunta& p) {
    s << "numTotalPal: " << p.numTotalPal << "\tnumTotalPalSinParada: "<< p.numTotalPalSinParada << "\tnumTotalPalDiferentes: " << p.numTotalPalDiferentes;
    return s;
}