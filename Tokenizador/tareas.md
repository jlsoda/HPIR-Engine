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