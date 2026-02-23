import os
import statistics
from pathlib import Path
import argparse


def leer_lineas(path):
    """Equivalente directo a getline en C++"""
    lineas = []

    with open(path, "r", encoding="utf-8", errors="ignore") as f:
        for linea in f:
            linea = linea.rstrip("\n\r")
            if linea:  # ignorar líneas vacías opcionalmente
                lineas.append(len(linea))

    return lineas


def leer_parrafos(path):
    """Lee párrafos reales (bloques separados por línea vacía)"""
    parrafos = []

    with open(path, "r", encoding="utf-8", errors="ignore") as f:
        contenido = f.read()

    bloques = contenido.split("\n\n")

    for bloque in bloques:
        bloque = bloque.strip()
        if bloque:
            parrafos.append(len(bloque))

    return parrafos


def percentil(data, p):
    if not data:
        return 0
    k = int(len(data) * p / 100)
    k = min(k, len(data) - 1)
    return sorted(data)[k]


def estadisticas(nombre, data):
    if not data:
        print(f"\n{nombre}: sin datos")
        return

    print(f"\n=== {nombre} ===")
    print(f"cantidad: {len(data)}")
    print(f"mínimo: {min(data)}")
    print(f"máximo: {max(data)}")
    print(f"media: {statistics.mean(data):.2f}")
    print(f"mediana: {statistics.median(data):.2f}")
    print(f"p90: {percentil(data, 90)}")
    print(f"p95: {percentil(data, 95)}")
    print(f"p99: {percentil(data, 99)}")


def histograma(data, bins=10, ancho=50):
    if not data:
        return

    minimo = min(data)
    maximo = max(data)
    rango = maximo - minimo

    if rango == 0:
        print(f"{minimo}: {'#' * ancho}")
        return

    paso = rango / bins

    contadores = [0] * bins

    for x in data:
        i = int((x - minimo) / paso)
        if i == bins:
            i -= 1
        contadores[i] += 1

    max_count = max(contadores)

    print("\nHistograma:")
    for i, c in enumerate(contadores):
        inicio = minimo + i * paso
        fin = inicio + paso
        barras = int(c / max_count * ancho)
        print(f"{int(inicio):6}-{int(fin):6} | {'#' * barras}")


def analizar_carpeta(carpeta):
    carpeta = Path(carpeta)

    todas_lineas = []
    todos_parrafos = []

    archivos = list(carpeta.glob("*.txt"))

    print(f"Archivos encontrados: {len(archivos)}")

    for archivo in archivos:
        lineas = leer_lineas(archivo)
        parrafos = leer_parrafos(archivo)

        todas_lineas.extend(lineas)
        todos_parrafos.extend(parrafos)

    estadisticas("LÍNEAS (getline)", todas_lineas)
    histograma(todas_lineas)

    estadisticas("PÁRRAFOS", todos_parrafos)
    histograma(todos_parrafos)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("carpeta", help="carpeta con archivos txt")

    args = parser.parse_args()

    analizar_carpeta(args.carpeta)


if __name__ == "__main__":
    main()