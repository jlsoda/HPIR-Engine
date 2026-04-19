#!/bin/bash


g++ mediciones/memory.cpp -o medidor_memoria 2>/dev/null
g++ -o medir_tiempo mediciones/tiempo.cpp
g++ -pg -Iinclude mediciones/main_minimal.cpp lib/tokenizador.cpp -o main

./medir_tiempo ./main

echo ""
echo "=== MEMORIA ==="
# Aquí sí usamos el medidor del profesor sobre el ejecutable ligero
./medidor_memoria ./main


rm main medidor_memoria medir_tiempo

# gprof -b main gmon.out | head -50