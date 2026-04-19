#include <iostream>
#include <sys/resource.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
#include <cstring>

using namespace std;

double getcputime_process(pid_t pid) {
    struct rusage ru;
    if (getrusage(RUSAGE_CHILDREN, &ru) != 0) {
        cerr << "Error obteniendo rusage" << endl;
        return 0.0;
    }
    
    double utime = (double)ru.ru_utime.tv_sec + (double)ru.ru_utime.tv_usec / 1000000.0;
    double stime = (double)ru.ru_stime.tv_sec + (double)ru.ru_stime.tv_usec / 1000000.0;
    
    return utime + stime;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Uso: " << argv[0] << " <ejecutable> [argumentos...]" << endl;
        cerr << "Ejemplo: " << argv[0] << " ./tokenizador corpus/archivo.txt" << endl;
        return 1;
    }

    // Medir tiempo de reloj (wall time)
    struct timeval inicio, fin;
    gettimeofday(&inicio, NULL);

    pid_t pid = fork();
    
    if (pid == -1) {
        cerr << "Error: no se pudo crear proceso hijo" << endl;
        return 1;
    }
    
    if (pid == 0) {
        // Proceso hijo - ejecutar el comando
        execvp(argv[1], &argv[1]);
        
        // Si llegamos aquí, execvp falló
        cerr << "Error: no se pudo ejecutar " << argv[1] << endl;
        cerr << "Razón: " << strerror(errno) << endl;
        return 1;
    }
    
    // Proceso padre - esperar y medir
    int status;
    wait(&status);
    
    gettimeofday(&fin, NULL);
    
    // Calcular tiempos
    double wall_time = (fin.tv_sec - inicio.tv_sec) + 
                       (fin.tv_usec - inicio.tv_usec) / 1000000.0;
    
    double cpu_time = getcputime_process(pid);
    
    // Mostrar resultados
    cout << "\n=== TIEMPO ===" << endl;
    
    if (WIFEXITED(status)) {
        int exit_code = WEXITSTATUS(status);
        if (exit_code == 0) {
            cout << "Ejecución finalizada con éxito." << endl;
        } else {
            cout << "Ejecución finalizada con código de error: " << exit_code << endl;
        }
    } else if (WIFSIGNALED(status)) {
        cout << "Proceso terminado por señal: " << WTERMSIG(status) << endl;
    }
    
    cout << "TIEMPO REAL (wall): " << wall_time << " segundos" << endl;
    cout << "TIEMPO CPU: " << cpu_time << " segundos" << endl;
    
    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
}