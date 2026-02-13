#include "./../include/tokenizador.h"

int main() {
    Tokenizador a(",;:.-/+*\\ '\"{}[]()<>?!&#=\t\r\n", true, true);

    a.TokenizarListaFicheros("mediciones/listaFicheros.txt");

    return 0;
}