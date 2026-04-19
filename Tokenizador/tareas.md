

















Entender contexto:
- [ ] ISO-8859 ¿por qué? se utilizará un solo byte por cada carácter sea acentuado o no
    - [ ] pasar a unsigned char?
- [ ] tiene que funcionar en clase para que funcione en el servidor
- no se puede usar -O, si queremos hacer optimizaciones las tenermos qeu hacer por nuestra cuenta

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


# Flujo
1. Recorrer la cadena a tokenizar de izquierda a derecha hasta encontrar un delimitador.
2. Parar cuando se encuentre un delimitador, si es especia saltar al flujo de delimitadores especiales.


Cuando casosEspeciales = true y se encuentra un delimitador especial se comprueban en este orden:
1. URL: los almacenaría como un solo término aunque esté definido como delimitador el “_:/.?&-=#@“
2. Números decimales: .103 5,6 1,000,000 (los almacenaría como un solo término aunque esté definido como delimitador el “,.“)
3. E-mail: los almacenaría como un solo término aunque esté definido como delimitador el “.-_@“
4. Detección de acrónimos (U.S.A): los almacenaría como un solo término aunque esté definido como delimitador el “.“
5. Guiones (multipalabras): por ejemplo “MS-DOS” lo almacenaría como “MS-DOS” aunque esté definido como delimitador el “-“
Mirar página 7.




### El "Asesino Silencioso": `substr` dentro del bucle

**Impacto: ALTO**

En la detección de URLs, tienes estas líneas dentro del bucle `while`:

```cpp
if (blen >= 4 && buffer.substr(blen-4) == "http") ...
else if (blen >= 5 && buffer.substr(blen-5) == "https") ...

```

**El problema:**
`buffer.substr(...)` **crea un nuevo objeto string**, asigna memoria dinámica (heap allocation) nueva, copia los caracteres, compara y luego destruye el objeto. Hacer esto dentro de un bucle que procesa millones de caracteres es terriblemente lento.

**La solución:**
Compara los caracteres directamente accediendo al buffer. Es memoria estática y coste cero.

**Código optimizado:**
Sustituye ese bloque por:

```cpp
// ... dentro del bloque URL ...
size_t blen = buffer.length();
bool esPrefijoUrl = false;

// Comprobación manual de caracteres (Coste O(1), sin memoria extra)
if (blen >= 4) {
    // Chequear "http" (los últimos 4 chars)
    if (buffer[blen-4] == 'h' && buffer[blen-3] == 't' && 
        buffer[blen-2] == 't' && buffer[blen-1] == 'p') {
        esPrefijoUrl = true;
    }
    // Chequear "ftp" (los últimos 3 chars)
    else if (blen >= 3 && buffer[blen-3] == 'f' && 
             buffer[blen-2] == 't' && buffer[blen-1] == 'p') {
        esPrefijoUrl = true;
    }
}
// Chequear "https" solo si ya sabemos que podría ser (opcional, o check directo)
if (esPrefijoUrl && blen >= 5 && buffer[blen-5] == 'h' && buffer.back() == 's') {
     // Nota: Tu lógica original solapaba http y https. 
     // Si detectas "http", "https" también entra (porque contiene http).
     // Con tu lógica actual, basta con detectar que termina en http/s/ftp.
}

```

*Nota: Revisa tu lógica original de `if/else`. Si tienes `https`, el `substr(blen-4)` detectará "ttps" y fallará, pasando al `else if`. Con la comprobación manual es más rápido.*

---

### Eliminar saltos: Tabla de Normalización (Lookup Table)

**Impacto: MEDIO**

Tu función `normalizar` tiene un `switch` gigante y `if`s. Los saltos condicionales rompen el "pipeline" del procesador.

**La solución:**
Igual que hiciste con `propiedades`, crea un array estático para la normalización.

**En `tokenizador.h` (privado):**

```cpp
unsigned char mapaNormalizacion[256]; // Array simple

```

**En `generarMapaPropiedades()` (o un método nuevo `initTablas`):**

```cpp
// Inicializar mapa identidad (0->0, 1->1...)
for (int i=0; i<256; i++) mapaNormalizacion[i] = (unsigned char)i;

// Precalcular mayúsculas a minúsculas
for (int i='A'; i<='Z'; i++) mapaNormalizacion[i] = i + 32;

// Precalcular acentos (rellenar manualmente)
mapaNormalizacion[192] = 'a'; 
mapaNormalizacion[193] = 'a';
// ... etc ...

```

**Tu nueva función `normalizar`:**

```cpp
char Tokenizador::normalizar(unsigned char c) const {
    // Si no hay que pasar a minúsculas, devolver c.
    // Si hay que pasar, mirar en la tabla. Es instantáneo.
    return pasarAminuscSinAcentos ? mapaNormalizacion[c] : c;
}
```

Esto convierte una función de 30 líneas en una sola instrucción de memoria.