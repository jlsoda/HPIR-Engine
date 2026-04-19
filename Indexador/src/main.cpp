#include <iostream>  
#include <string> 
#include <list>  
#include "./../include/indexadorHash.h" 

#ifndef _WIN32
    #include <sys/resource.h>
#endif

using namespace std; 

double getcputime(void) {  
#ifndef _WIN32
    struct timeval tim;         
    struct rusage ru;         
    getrusage(RUSAGE_SELF, &ru);         
    tim=ru.ru_utime;         
    double t=(double)tim.tv_sec + (double)tim.tv_usec / 1000000.0;         
    tim=ru.ru_stime;
    t+=(double)tim.tv_sec + (double)tim.tv_usec / 1000000.0;         
    return t;
#else
    return 0.0;
#endif
} 

int main() { 
    long double aa=getcputime(); 
    
    IndexadorHash b("src/StopWordsEspanyol.txt", ".  ,:", false, true, 
    "src/indicePruebaEspanyol", 0, true); 
    //b.Indexar("src/listaFicheros.txt");
    //cout << "Ha tardado " << getcputime() - aa << " segundos" << endl;
    //cout << "Stop words cargadas: " << b.NumPalParada() << endl;
    //cout << "Palabras indexadas: " << b.NumPalIndexadas() << endl;
    //b.ListarInfColeccDocs();
    //b.ImprimirIndexacion(); 
}