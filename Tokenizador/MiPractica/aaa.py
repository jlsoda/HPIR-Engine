#!/usr/bin/env python3
import os
import sys
from collections import Counter

def analizar_tokens(directorio):
    longitudes = []
    max_longitud = 0
    total_tokens = 0
    
    # Recorrer todos los archivos .tk
    for root, dirs, files in os.walk(directorio):
        for file in files:
            if file.endswith('.tk'):
                filepath = os.path.join(root, file)
                try:
                    with open(filepath, 'r', encoding='utf-8', errors='ignore') as f:
                        for linea in f:
                            token = linea.strip()
                            if token:  # Ignorar líneas vacías
                                lon = len(token)
                                longitudes.append(lon)
                                if lon > max_longitud:
                                    max_longitud = lon
                                total_tokens += 1
                except Exception as e:
                    print(f"Error leyendo {filepath}: {e}", file=sys.stderr)
    
    if not longitudes:
        print("No se encontraron tokens")
        return
    
    # Estadísticas
    longitudes.sort()
    promedio = sum(longitudes) / len(longitudes)
    mediana = longitudes[len(longitudes) // 2]
    
    # Percentiles
    p75 = longitudes[int(len(longitudes) * 0.75)]
    p90 = longitudes[int(len(longitudes) * 0.90)]
    p95 = longitudes[int(len(longitudes) * 0.95)]
    p99 = longitudes[int(len(longitudes) * 0.99)]
    
    print(f"=== ANÁLISIS DE {total_tokens:,} TOKENS ===\n")
    print(f"Longitud mínima:    {min(longitudes)}")
    print(f"Longitud máxima:    {max_longitud}")
    print(f"Longitud promedio:  {promedio:.2f}")
    print(f"Longitud mediana:   {mediana}")
    print(f"\n--- PERCENTILES ---")
    print(f"75%: {p75} caracteres")
    print(f"90%: {p90} caracteres")
    print(f"95%: {p95} caracteres")
    print(f"99%: {p99} caracteres")
    
    # Distribución
    print(f"\n--- DISTRIBUCIÓN POR RANGOS ---")
    rangos = [
        (0, 10), (10, 20), (20, 30), (30, 50), 
        (50, 100), (100, 200), (200, float('inf'))
    ]
    
    for inicio, fin in rangos:
        count = sum(1 for l in longitudes if inicio <= l < fin)
        porcentaje = (count / total_tokens) * 100
        etiqueta = f"{inicio}-{fin-1}" if fin != float('inf') else f"{inicio}+"
        print(f"{etiqueta:>10}: {count:>10,} ({porcentaje:>5.2f}%)")
    
    # Recomendación
    print(f"\n--- RECOMENDACIÓN ---")
    print(f"Para cubrir el 95% de tokens: reserve({p95})")
    print(f"Para cubrir el 99% de tokens: reserve({p99})")
    print(f"Longitud máxima encontrada: {max_longitud}")

if __name__ == "__main__":
    if len(sys.argv) != 2:
        print(f"Uso: {sys.argv[0]} <directorio_con_archivos_tk>")
        sys.exit(1)
    
    directorio = sys.argv[1]
    if not os.path.isdir(directorio):
        print(f"Error: {directorio} no es un directorio válido")
        sys.exit(1)
    
    analizar_tokens(directorio)