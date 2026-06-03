#ifndef BUSCADOR_H
#define BUSCADOR_H

#include <iostream>
#include <queue>
#include <string>
#include "indexadorHash.h"

using namespace std;

class ResultadoRI {
public:
    ResultadoRI(const double& kvSimilitud, const long int& kidDoc, const int& np);
    double VSimilitud() const;
    long int IdDoc() const;
    int NumPregunta() const;
    bool operator< (const ResultadoRI& lhs) const;
    friend ostream& operator<<(ostream& os, const ResultadoRI& res);

private:
    double vSimilitud;
    long int idDoc;
    int numPregunta;
};

class Buscador: public IndexadorHash {
    friend ostream& operator<<(ostream& s, const Buscador& p) {
        string preg;
        s << "Buscador: " << endl;
        if(p.DevuelvePregunta(preg))
            s << "\tPregunta indexada: " << preg << endl;
        else
            s << "\tNo hay ninguna pregunta indexada" << endl;
        s << "\tDatos del indexador: " << endl << (IndexadorHash) p;
        return s;
    }

public:
    Buscador(const string& directorioIndexacion, const int& f);
    Buscador(const Buscador&);
    ~Buscador();
    Buscador& operator= (const Buscador&);

    bool Buscar(const int& numDocumentos = 99999);
    bool Buscar(const string& dirPreguntas, const int& numDocumentos, const int& numPregInicio, const int& numPregFin);
    
    void ImprimirResultadoBusqueda(const int& numDocumentos = 99999) const;
    bool ImprimirResultadoBusqueda(const int& numDocumentos, const string& nombreFichero) const;
    
    int DevolverFormulaSimilitud() const;
    bool CambiarFormulaSimilitud(const int& f);
    
    void CambiarParametrosDFR(const double& kc);
    double DevolverParametrosDFR() const;
    
    void CambiarParametrosBM25(const double& kk1, const double& kb);
    void DevolverParametrosBM25(double& kk1, double& kb) const;

private:
    Buscador();
    
    priority_queue<ResultadoRI> docsOrdenados;
    int formSimilitud; 
    double c;          
    double k1;         
    double b;          
};

#endif
