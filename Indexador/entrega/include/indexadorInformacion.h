#include <iostream>
#include <unordered_map>
#include <vector>
#pragma once

// #include <chrono> o #include <ctime>

using namespace std;

// Información de un término en un documento
class InfTermDoc { 
    friend class IndexadorHash;
    friend ostream& operator<<(ostream& s, const InfTermDoc& p);
    public:
        InfTermDoc (const InfTermDoc & itd): ft(itd.ft), posTerm(itd.posTerm) {};
        InfTermDoc() : ft(0) {};
        ~InfTermDoc () {this->ft = 0;}; 
        InfTermDoc & operator= (const InfTermDoc & itd) {
            if (this != &itd) {
                this->ft = itd.ft;
                this->posTerm = itd.posTerm;
            }
            return *this;
        };

    private:
        int ft; // Frecuencia del término en el documento
        vector<int> posTerm;  
};

inline ostream& operator<<(ostream& s, const InfTermDoc& p) {
    s << "ft: " << p.ft;
    for (auto it = p.posTerm.begin(); it != p.posTerm.end(); it++) s << "\t" << *it;
    return s;
}

// Información de un termino en la colección
class InformacionTermino { 
    friend class IndexadorHash;
    friend ostream& operator<<(ostream& s, const InformacionTermino& p);
    public:
        InformacionTermino (const InformacionTermino &iF): ftc(iF.ftc), l_docs(iF.l_docs) {};
        InformacionTermino () {this->ftc = 0;};
        ~InformacionTermino () {this->ftc = 0; l_docs.clear();};
        InformacionTermino & operator= (const InformacionTermino & iF) {
            if (this != &iF) {
                this->ftc = iF.ftc;
                this->l_docs = iF.l_docs;
            }
            return *this;
        };

    private:
        int ftc;    // Frecuencia total del término en la colección
        unordered_map<int, InfTermDoc> l_docs; 
};

inline ostream& operator<<(ostream& s, const InformacionTermino& p) {
    s << "Frecuencia total: " << p.ftc << "\tfd: " << p.l_docs.size();
    for (auto it = p.l_docs.begin(); it != p.l_docs.end(); it++)
        s << "\tId.Doc: " << it->first << "\t" << it->second;
    return s;
}

struct Fecha {
    int dia, mes, anyo, hora, minuto, segundo;
    Fecha() : dia(0), mes(0), anyo(0), hora(0), minuto(0), segundo(0) {}
};

// Clase que representa la información de un documento, se inicializa vacía y luego se rellena como si fuese un formulario
class InfDoc {
    friend class IndexadorHash; 
    friend ostream& operator<<(ostream& s, const InfDoc& p);
    public:
        InfDoc (const InfDoc & iD) : idDoc(iD.idDoc), numPal(iD.numPal), numPalSinParada(iD.numPalSinParada), numPalDiferentes(iD.numPalDiferentes), tamBytes(iD.tamBytes), fechaModificacion(iD.fechaModificacion) {};
        InfDoc (): idDoc(0), numPal(0), numPalSinParada(0), numPalDiferentes(0), tamBytes(0), fechaModificacion() {};
        ~InfDoc () {};
        InfDoc & operator= (const InfDoc & iD) {
            if (this != &iD) {
                this->idDoc = iD.idDoc;
                this->numPal = iD.numPal;
                this->numPalSinParada = iD.numPalSinParada;
                this->numPalDiferentes = iD.numPalDiferentes;
                this->tamBytes = iD.tamBytes;
                this->fechaModificacion = iD.fechaModificacion;
            }
            return *this;
        };

    private:
        int idDoc;
        int numPal;
        int numPalSinParada;
        int numPalDiferentes;
        int tamBytes;
        Fecha fechaModificacion;
};

inline ostream& operator<<(ostream& s, const InfDoc& p) {
    s << "idDoc: " << p.idDoc << "\tnumPal: " << p.numPal << "\tnumPalSinParada: " << p.numPalSinParada << "\tnumPalDiferentes: " << p.numPalDiferentes << "\ttamBytes: " << p.tamBytes;
    return s;
}

class InfColeccionDocs {
    friend class IndexadorHash;
    friend ostream& operator<<(ostream& s, const InfColeccionDocs& p);
    public:
        InfColeccionDocs (const InfColeccionDocs & ifc) : numDocs(ifc.numDocs), numTotalPal(ifc.numTotalPal), numTotalPalSinParada(ifc.numTotalPalSinParada), numTotalPalDiferentes(ifc.numTotalPalDiferentes), tamBytes(ifc.tamBytes) {};
        InfColeccionDocs () : numDocs(0), numTotalPal(0), numTotalPalSinParada(0), numTotalPalDiferentes(0), tamBytes(0) {};
        ~InfColeccionDocs () {};
        InfColeccionDocs & operator= (const InfColeccionDocs & ifc) {
            if (this != &ifc) {
                this->numDocs = ifc.numDocs;
                this->numTotalPal = ifc.numTotalPal;
                this->numTotalPalSinParada = ifc.numTotalPalSinParada;
                this->numTotalPalDiferentes = ifc.numTotalPalDiferentes;
                this->tamBytes = ifc.tamBytes; 
            }
            return *this;
        };

    private:
        int numDocs;  
        int numTotalPal;
        int numTotalPalSinParada;
        int numTotalPalDiferentes;
        int tamBytes;
};

inline ostream& operator<<(ostream& s, const InfColeccionDocs& p) {
    s << "numDocs: " << p.numDocs << "\tnumTotalPal: " << p.numTotalPal << "\tnumTotalPalSinParada: " << p.numTotalPalSinParada << "\tnumTotalPalDiferentes: " << p.numTotalPalDiferentes << "\ttamBytes: " << p.tamBytes;
    return s;
}

class InformacionTerminoPregunta {
    friend class IndexadorHash;
    friend ostream& operator<<(ostream& s, const InformacionTerminoPregunta& p);
    public:
        InformacionTerminoPregunta (const InformacionTerminoPregunta & itp) : ft(itp.ft), posTerm(itp.posTerm) {};
        InformacionTerminoPregunta() : ft(0) {};
        ~InformacionTerminoPregunta () {};
        InformacionTerminoPregunta & operator= (const InformacionTerminoPregunta & itp) {
            if (this != &itp) {
                this->ft = itp.ft;
                this->posTerm = itp.posTerm;
            }
            return *this;
        };

    private:
        int ft; 
        vector<int> posTerm;  
};

inline ostream& operator<<(ostream& s, const InformacionTerminoPregunta& p) {
    s << "ft: " << p.ft;
    for (auto it = p.posTerm.begin(); it != p.posTerm.end(); it++) s << "\t" << *it;
    return s;
}

class InformacionPregunta {
    friend class IndexadorHash;
    friend ostream& operator<<(ostream& s, const InformacionPregunta& p);
    public:
        InformacionPregunta (const InformacionPregunta &iP): numTotalPal(iP.numTotalPal), numTotalPalSinParada(iP.numTotalPalSinParada), numTotalPalDiferentes(iP.numTotalPalDiferentes) {};
        InformacionPregunta () : numTotalPal(0), numTotalPalSinParada(0), numTotalPalDiferentes(0) {};
        ~InformacionPregunta () {};
        InformacionPregunta & operator= (const InformacionPregunta & iP) {
            if (this != &iP) {
                this->numTotalPal = iP.numTotalPal;
                this->numTotalPalSinParada = iP.numTotalPalSinParada;
                this->numTotalPalDiferentes = iP.numTotalPalDiferentes;
            }
            return *this;
        };

    private:
        int numTotalPal;    
        int numTotalPalSinParada;
        int numTotalPalDiferentes;  
};

inline ostream& operator<<(ostream& s, const InformacionPregunta& p) {
    s << "numTotalPal: " << p.numTotalPal << "\tnumTotalPalSinParada: "<< p.numTotalPalSinParada << "\tnumTotalPalDiferentes: " << p.numTotalPalDiferentes;
    return s;
}