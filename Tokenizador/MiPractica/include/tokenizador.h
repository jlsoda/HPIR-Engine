#ifndef TOKENIZADOR_H
#define TOKENIZADOR_H

#include <iostream>
#include <fstream>
#include <string>
#include <list>
#include <vector>

class Tokenizador {
    friend std::ostream& operator<<(std::ostream&, const Tokenizador&);    

public:
    Tokenizador(const std::string& delimitadoresPalabra, const bool& kcasosEspeciales, const bool& minuscSinAcentos);   
    Tokenizador(const Tokenizador&);
    Tokenizador(); 
    ~Tokenizador();
    Tokenizador& operator=(const Tokenizador&);

    void Tokenizar(const std::string& str, std::list<std::string>& tokens) const;
    bool Tokenizar(const std::string& i, const std::string& f) const; 
    bool Tokenizar(const std::string& i) const;
    bool TokenizarListaFicheros(const std::string& i) const; 
    bool TokenizarDirectorio(const std::string& i) const; 

    void DelimitadoresPalabra(const std::string& nuevoDelimiters); 
    void AnyadirDelimitadoresPalabra(const std::string& nuevoDelimiters); 
    std::string DelimitadoresPalabra() const; 

    void CasosEspeciales(const bool& nuevoCasosEspeciales);
    bool CasosEspeciales();

    void PasarAminuscSinAcentos(const bool& nuevoPasarAminuscSinAcentos);
    bool PasarAminuscSinAcentos();

private:
    std::string delimiters;
    bool casosEspeciales;
    bool pasarAminuscSinAcentos;

    // Bitmasks
    unsigned char propiedades[256]; 

    static const unsigned char ES_DELIMITADOR = 0x01; 
    static const unsigned char ES_DIGITO      = 0x02; 
    static const unsigned char ES_URL_SAFE    = 0x04; 
    static const unsigned char TRIGGER_NUM    = 0x08; 
    static const unsigned char TRIGGER_EMAIL  = 0x10; 
    static const unsigned char TRIGGER_ACRO   = 0x20; 
    static const unsigned char TRIGGER_MULTI  = 0x40; 

    void generarMapaPropiedades(); 
    char normalizar(unsigned char &c) const; 

    static unsigned char mapaConversion[256]; // La tabla mágica
    void regenerarMapaConversion();    // Se llama desde el constructor y los setters
    void TokenizarStream(const std::string& str, std::ostream& salida) const;
};

#endif // TOKENIZADOR_H