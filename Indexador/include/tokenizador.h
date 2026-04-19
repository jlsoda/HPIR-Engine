#ifndef TOKENIZADOR_H
#define TOKENIZADOR_H

#include <iostream>
#include <fstream>
#include <string>
#include <list>
#include <vector>
#include <array>
#include <string_view>

namespace tokDetail {
    static constexpr std::array<unsigned char, 256> generarMapaConversion() {
        std::array<unsigned char, 256> mapa = {};
        // Identidad
        for (int i = 0; i < 256; ++i)
            mapa[i] = (unsigned char)i;

        // Letras sin acento
        for (int i = 'A'; i <= 'Z'; ++i)
            mapa[i] = i + 32;
        
        // A
        mapa[192] = 'a'; // À
        mapa[193] = 'a'; // Á
        mapa[194] = 'a'; // Â
        mapa[195] = 'a'; // Ã
        mapa[196] = 'a'; // Ä
        mapa[197] = 'a'; // Å
        mapa[224] = 'a'; // à
        mapa[225] = 'a'; // á
        mapa[226] = 'a'; // â
        mapa[227] = 'a'; // ã
        mapa[228] = 'a'; // ä
        mapa[229] = 'a'; // å

        // E
        mapa[200] = 'e'; // È
        mapa[201] = 'e'; // É
        mapa[202] = 'e'; // Ê
        mapa[203] = 'e'; // Ë
        mapa[232] = 'e'; // è
        mapa[233] = 'e'; // é
        mapa[234] = 'e'; // ê
        mapa[235] = 'e'; // ë

        // I
        mapa[204] = 'i'; // Ì
        mapa[205] = 'i'; // Í
        mapa[206] = 'i'; // Î
        mapa[207] = 'i'; // Ï
        mapa[236] = 'i'; // ì
        mapa[237] = 'i'; // í
        mapa[238] = 'i'; // î
        mapa[239] = 'i'; // ï

        // O
        mapa[210] = 'o'; // Ò
        mapa[211] = 'o'; // Ó
        mapa[212] = 'o'; // Ô
        mapa[213] = 'o'; // Õ
        mapa[214] = 'o'; // Ö
        // 215 es el signo de multiplicación (×)
        mapa[216] = 'o'; // Ø
        mapa[242] = 'o'; // ò
        mapa[243] = 'o'; // ó
        mapa[244] = 'o'; // ô
        mapa[245] = 'o'; // õ
        mapa[246] = 'o'; // ö
        // 247 es división (÷)
        mapa[248] = 'o'; // ø

        // U
        mapa[217] = 'u'; // Ù
        mapa[218] = 'u'; // Ú
        mapa[219] = 'u'; // Û
        mapa[220] = 'u'; // Ü
        mapa[249] = 'u'; // ù
        mapa[250] = 'u'; // ú
        mapa[251] = 'u'; // û
        mapa[252] = 'u'; // ü

        // Y
        mapa[221] = 'y'; // Ý
        mapa[253] = 'y'; // ý
        mapa[255] = 'y'; // ÿ

        // Ñ y Ç
        mapa[209] = 241; // Ñ -> ñ (241)
        mapa[199] = 231; // Ç -> ç (231)

        return mapa;
    }
    static constexpr std::array<unsigned char, 256> mapaConversion = generarMapaConversion();
}

class Tokenizador {
    friend std::ostream& operator<<(std::ostream&, const Tokenizador&);    

    public:
        Tokenizador(const std::string& delimitadoresPalabra, const bool& kcasosEspeciales, const bool& minuscSinAcentos);   
        Tokenizador(const Tokenizador&);
        Tokenizador(); 
        ~Tokenizador();
        Tokenizador& operator=(const Tokenizador&);

        void Tokenizar(const std::string& str, std::list<std::string>& tokens) const {
            tokens.clear();
            buffer.clear();
            TokenizarImpl(str, tokens);
        }
        bool Tokenizar(const std::string& i, const std::string& f) const; 
        bool Tokenizar(const std::string& i) const;
        bool TokenizarListaFicheros(const std::string& i) const; 
        bool TokenizarDirectorio(const std::string& i) const; 

        void DelimitadoresPalabra(const std::string& nuevoDelimiters); 
        void AnyadirDelimitadoresPalabra(const std::string& nuevoDelimiters); 
        std::string DelimitadoresPalabra() const; 

        void CasosEspeciales(const bool& nuevoCasosEspeciales);
        bool CasosEspeciales() const;

        void PasarAminuscSinAcentos(const bool& nuevoPasarAminuscSinAcentos);
        bool PasarAminuscSinAcentos() const;

        // Borrar!
        bool esDelimitador(char c) const { return propiedades[(unsigned char)c] & ES_DELIMITADOR; }
        unsigned char getProps(char c) const { return propiedades[(unsigned char)c]; }

    private:
        std::string delimiters;
        bool casosEspeciales;
        bool pasarAminuscSinAcentos;

        mutable std::string buffer;

        // Bitmasks
        unsigned char propiedades[256];

        static const unsigned char ES_DELIMITADOR = 0x01;
        static const unsigned char ES_DIGITO      = 0x02;
        static const unsigned char ES_URL_SAFE    = 0x04;
        static const unsigned char TRIGGER_NUM    = 0x08;
        static const unsigned char TRIGGER_EMAIL  = 0x10;
        static const unsigned char TRIGGER_ACRO   = 0x20;
        static const unsigned char TRIGGER_MULTI  = 0x40;
        static const unsigned char ES_EMAIL_SAFE  = 0x80;

        template<typename Output>
        void TokenizarImpl(std::string_view str, Output& salida) const;
        static void pushToken(std::list<std::string>& tokens, const std::string& buffer) {
            tokens.push_back(buffer);
        }
        static void pushToken(std::ostream& salida, const std::string& buffer) {
            salida << buffer << '\n';
        }
        
        void TokenizarStream(std::string_view str, std::ostream& salida) const {
            buffer.clear();
            TokenizarImpl(str, salida);
        }
};

#endif // TOKENIZADOR_H