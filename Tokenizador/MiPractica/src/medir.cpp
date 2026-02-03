#include <iostream>
#include <sys/resource.h>
#include <sys/time.h>
#include "./../include/tokenizador.h"

using namespace std;

// Función estándar para medir tiempo de CPU (User + Sys)
double getcputime(void) {
    struct timeval tim;
    struct rusage ru;
    getrusage(RUSAGE_SELF, &ru);
    tim = ru.ru_utime;
    double t = (double)tim.tv_sec + (double)tim.tv_usec / 1000000.0;
    tim = ru.ru_stime;
    t += (double)tim.tv_sec + (double)tim.tv_usec / 1000000.0;
    return t;
}

int main() {
    // 1. Instanciamos el tokenizador con la configuración completa
    // Usa los delimitadores que pide el enunciado o los estándar
    Tokenizador a(",;:.-/+*\\ '\"{}[]()<>?!&#=\t\r\n", true, true);

    cout << "Iniciando tokenización del corpus..." << endl;

    // 2. Tomamos el tiempo inicial
    double t_inicio = getcputime();

    // 3. Ejecutamos la carga masiva (asegúrate de que listaFicheros.txt está en la carpeta donde ejecutas)
    // El método TokenizarListaFicheros procesa miles de archivos, ideal para medir
    bool exito = a.TokenizarListaFicheros("listaFicheros.txt");

    // 4. Tomamos el tiempo final
    double t_fin = getcputime();

    if (exito) {
        cout << "Tokenización finalizada con éxito." << endl;
        cout << "TIEMPO CPU: " << (t_fin - t_inicio) << " segundos." << endl;
    } else {
        cerr << "Hubo errores al tokenizar la lista." << endl;
    }

    return 0;
}