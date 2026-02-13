#!/bin/bash

# Compilar el medidor de memoria
g++ src/memory.cpp -o medidor_memoria 2>/dev/null

# Compilar el medidor de rendimiento (incluyendo carpetas de cabeceras)
g++ -g -Iinclude src/medir.cpp lib/tokenizador.cpp -o medir_rendimiento

# Ejecutar el medidor de memoria pasando el otro binario como argumento
./medidor_memoria ./medir_rendimiento

rm medidor_memoria medir_rendimiento