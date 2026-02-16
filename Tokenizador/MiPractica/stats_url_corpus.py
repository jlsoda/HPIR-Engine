import os
import re

def contar_protocolos(carpeta):
    """
    Cuenta cuántas veces aparece http, https y ftp en todos los archivos.
    """
    http = 0
    https = 0
    ftp = 0
    
    for root, dirs, files in os.walk(carpeta):
        for file in files:
            try:
                ruta = os.path.join(root, file)
                with open(ruta, 'r', encoding='utf-8', errors='ignore') as f:
                    contenido = f.read()

                    http += len(re.findall(r'\bhttp\b', contenido, re.IGNORECASE))
                    https += len(re.findall(r'\bhttps\b', contenido, re.IGNORECASE))
                    ftp += len(re.findall(r'\bftp\b', contenido, re.IGNORECASE))
            except:
                pass
    
    print(f"HTTP:  {http}")
    print(f"HTTPS: {https}")
    print(f"FTP:   {ftp}")
    print(f"TOTAL: {http + https + ftp}")

contar_protocolos("./corpus")