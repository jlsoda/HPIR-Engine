### Explotacion de la Informacion.Curso 2025-2026

Grado en Ingenieria Informatica Universidad de Alicante

### Practica 1: Tokenizador

### Contenido

 Fecha entrega 3

Qué se pide 3

Prototipo de la clase Tokenizador 3

Version del tokenizador vista en clase 5

Método que tokeniza ficheros 5

Cómo realizar el acceso a un directorio 5

Heuristicas para la deteccion de palabras compuestas y casos especiales

 Algoritmo general 6

Guiones(multipalabras)7

URLs.8

e-mails

 Acrónimos 10

Números con puntos y comas 11

Aclaraciones 13

Evaluacion de la practica 13

Control de acentos y caracteres especiales 13

Comprobacion automatica de los ficheros de prueba 16

Fichero makefile para la correction de la practica 17

Control de tiempos de ejecución 17



| Calculo de eficiencia espacial. |  | 18 |
| --- | --- | --- |
| Optimizacion de codigo de C++ |  | 18 |
| Libreria STL: listas y mapas. |  | 18 |
| Aclaraciones comunes a todas las |  | 19 |
| Tratamiento de excepciones |  | 19 |
| Forma de entrega |  | 19 |
| Ficheros a entregar y formato de entrega |  | 20 |
| Evaluación. |  | 21 |

### Fecha entrega

Del 23 de febrero al 2 de marzo de 2025

### Qué se pide

Se pide construir la clase Tokenizador que segmenta strings en palabras, con la opcion de detectar una serie de casos especiales de palabras. Asimismo, hay que calcular la complejidad TEORICA temporal y espacial del algorithmo de tokenizacion de casos especiales tal y como se ha visto en clase.

### Prototipo de la clase Tokenizador

Se podrá modificar el caracter const de los métodos/argumentos aquí descritos siempre que se mantengan las caracteristicas de funcionamiento previstas:

class Tokenizador{friend ostream& operator<<(ostream&, const Tokenizador&);// cout<<"DELIMITADORES:"<< delimiters<<" TRATA CASOS ESPECIALES:"<< casosEspeciales<<" PASAR A MINUSCULAS Y SIN ACENTOS:"<<pasarAminuscSinAcentos;// Aunque se modifique el almacenamiento de los delimitadores por temas de eficiencia, el campo delimiters se imprimira con el string leido en el tokenizador(tras las modificaciones y eliminacion de los caracteres repetidos correspondientes)

public:Tokenizador(const string& delimitadoresPalabra, const bool&kcasosEspeciales, const bool& minuscSinAcentos);// Inicializa delimiters a delimitadoresPalabra filtrando que no se introduzcan delimitadores repetidos(de izquierda a derecha, en cuyo caso se eliminarian los que hayan sido repetidos por la derecha);casosEspeciales a kcasosEspeciales; pasarAminuscSinAcentos a minuscSinAcentos Tokenizador(const Tokenizador&);Tokenizador();// Inicializa delimiters=",;:.-/+*\\\\\end{array}\,'\\\{\}[]()<>;!\,?\&\#=\,\,\,t@";casosEspeciales a true; pasarAminuscSinAcentos a false~Tokenizador();// Pone delimiters=""Tokenizador& operator=(const Tokenizador\&);void Tokenizar(const string& str, list<string>& tokens) const;// Tokeniza str devolviendo el resultado en tokens. La lista tokens se vaciara antes de almacenar el resultado de la tokenizacion.

bool Tokenizar(const string& i, const string& f) const;// Tokeniza el fichero i guardando la salida en el fichero f(una palabra en cada linea del fichero). Devolverá true si se realiza la tokenizacion de forma correcta; false en caso contrario enviando a cerr el mensaje correspondiente(p.ej. que no exista el archivo i)

bool Tokenizar(const string& i) const;// Tokeniza el fichero i guardando la salida en un fichero de nombre i anadiendole extension.tk(sin eliminar previamente la extension de i por ejemplo, del archivo pp.txt se generaria el resultado en pp.txt.tk),y que contendra una palabra en cada linea del fichero. Devolvera true si se realiza la tokenizacion de forma correcta;false en caso contrario

enviando a cerr el mensaje correspondiente(p.ej. que no exista el archivo i)

bool TokenizarListaFicheros(const string& i) const;// Tokeniza el fichero i que contiene un nombre de fichero por linea guardando la salida en ficheros(uno por cada linea de i) cuyo nombre sera el leido en i anadiendole extension.tk, y que contendra una palabra en cada linea del fichero leido en i. Devolvera true si se realiza la tokenizacion de forma correcta de todos los archivos que contiene i; devolvera false en caso contrario enviando a cerr el mensaje correspondiente(p.ej. que no exista el archivo i, o que se trate de un directorio, enviando a"cerr" los archivos de i que no existan o que sean directorios; luego no se ha de interrumpir la ejecucion si hay algun archivo en i que no exista)

bool TokenizarDirectorio(const string& i)const;// Tokeniza todos los archivos que contenga el directorio i, incluyendo los de los subdirectorios, guardando la salida en ficheros cuyo nombre será el de entrada anadiendole extension.tk, y que contendra una palabra en cada linea del fichero. Devolverá true si se realiza la tokenizacion de forma correcta de todos los archivos; devolvera false en caso contrario enviando a cerr el mensaje correspondiente(p.ej. que no exista el directorio i, o los ficheros que no se hayan podido tokenizar)

void DelimitadoresPalabra(const string& nuevoDelimiters);// Inicializa delimiters a nuevoDelimiters, filtrando que no se introduzcan delimitadores repetidos(de izquierda a derecha, en cuyo caso se eliminarian los que hayan sido repetidos por la derecha)

void AnyadirDelimitadoresPalabra(const string& nuevoDelimiters);//// Anade al final de"delimiters" los nuevos delimitadores que aparezcan en"nuevoDelimiters"(no se almacenarán caracteres repetidos)string DelimitadoresPalabra() const;// Devuelve“delimiters”void CasosEspeciales(const bool& nuevoCasosEspeciales);// Cambia la variable privada"casosEspeciales"bool CasosEspeciales();// Devuelve el contenido de la variable privada"casosEspeciales"void PasarAminuscSinAcentos(const bool& nuevoPasarAminuscSinAcentos);// Cambia la variable privada"pasarAminuscSinAcentos". Atencion al formato de codificacion del corpus(comando"file" de Linux). Para la correctcion de la practica se utilizara el formato actual(ISO-8859).

bool PasarAminuscSinAcentos();//Devuelve el contenido de la variable privada"pasarAminuscSinAcentos"

private:string delimiters;// Delimitadores de términos. Aunque se modifique la forma de almacenamiento interna para mejorar la eficiencia,este campo debe permanecer para indicar el orden en que se introdujeron los delimitadores

 bool casosEspeciales;//// Si true detectará palabras compuestas y casos especiales. Sino,trabajara al igual que el algorithmo propuesto en la seccion"Version del tokenizador vista en clase"bool pasarAminuscSinAcentos;Si true pasará el token a minusculas y quitaráacentos,antes de realizar la tokenizacion\};

Se intentará optimizar la eficiencia de la clase Tokenizador mediante cualquier modificacion en la representacion interna(parte privada de las clases) o el algorithmo utilizado.

### Version del tokenizador vista en clase

void

 Tokenizador::Tokenizar(const string& str, list<string>& tokens)string::size_type lastPos= str.find_first_not_of(delimiters,0);string::size_type pos= str.find_first_of(delimiters,lastPos);

while(string::npos!= pos ll string::npos!= lastPos){tokens.push_back(str.substr(lastPos, pos- lastPos));lastPos=str.find_first_not_of(delimiters, pos);pos=str.find_first_of(delimiters,lastPos);

### Método que tokeniza ficheros

A continuacion, se muestra una posible version del método que tokeniza ficheros. Esta version se sugiere como ejemplo de uso de ficheros y STL, pero se aconseja mejorar su eficiencia:

bool Tokenizador::Tokenizar(const string& NomFichEntr,const string& NomFichSal){ifstream i;ofstream f;string cadena;list<string> tokens;i.open(NomFichEntr.c_str());if(!i){cerr<<"ERROR: No existe el archivo:"<< NomFichEntr<< endl;return false;}else{while(!i.eof()){cadena="";getline(i, cadena);if(cadena.length()!=0){Tokenizar(cadena, tokens);}i.close();f.open(NomFichSal.c_str());list<string>::iterator itS;for(itS= tokens.begin();itS!= tokens.end();itS++){f<<(*itS)<< endl;f.close();return true;

### Como realizar el acceso a un directorio

Ahora se muestra un posible ejemplo de cómo realizar el acceso a un directorio(esta version se sugiere como ejemplo, pero se aconseja mejorar su eficiencia y funcionalidad, por ejemplo para detectar directorios en el método TokenizarListaFicheros):

#include<iostream>#include<sys/types.h>#include<sys/stat.h>#include<cstdlib>bool TokenizarDirectorio(const string& dirAIndexar) const{struct stat dir;// Compruebo la existencia del directorio int err=stat(dirAIndexar.c_str(),&dir);if(err==-1||!S_ISDIR(dir.st_mode))return false;else{// Hago una lista en un fichero con find>fich string cmd="find"+dirAIndexar+"-follow|sort>.lista_fich";system(cmd.c_str());return TokenizarListaFicheros(".lista_fich");

### Heuristicas para la detectcion de palabras compuestas y casos especiales

### Algoritmo general

La clase Tokenizador cuando casosEspeciales esté a true, detecta una serie de casos especiales de palabras(no se tokenizarán palabras vacias o longitud cero), los cuales se tratarán independentemente del conjunto de delimitadores con el que se configure el tokenizador,ademas de que siempre se considerará el espacio en blanco(solo cuando casosEspeciales estéa true) aunque no se haya definido dentro de delimiters. Igualmente, aunque casosEspeciales esté a false, se considerará el salto de linea(\nó\r) como delimitador. Estos casos especiales se comprobarán y resolverán en el siguiente orden:

1. URL: los almacenaría como un solo término aunque esté definido como delimitador el"_:/.?&-=#@"

2. Números decimales:.103 5,6 1,000,000(los almacenaria como un solo término aunque esté definido como delimitador el",.")

3. E-mail: los almacenaria como un solo término aunque esté definido como delimitador el".-_@"

4. Deteccion de acrónimos(U.S.A): los almacenaria como un solo término aunque estédefinido como delimitador el"."

5. Guiones(multipalabras): por ejemplo“MS-DOS” lo almacenaria como“MS-DOS”aunque esté definido como delimitador el"-"

El algorithmo general sería(se utilizará para los ejemplos que se pondran a continuacion):

Recorrer la cadena a tokenizar de izquierda a derecha hasta encontrar un delimitador(o un blanco). Por ello, solo se activará la deteccion de casos especiales cuando se encuentre un delimitador"especial" del caso especial.

El delimitador aparece entre las excepciones de los casos especiales?(los casos especiales se irán comprobando en el orden descrito anteriormente, quedándose con el primer caso especial que así lo cumpla)

En ese caso, el delimitador no habria de ser tenido en cuenta y se continuaria analizando según ese caso especial.

-En caso contrario, se extraeria del token a devolver(siempre que no sea una palabra vacia) sin incluir el delimitador.

A continuacion, se describen las heuristicas a aplicar a cada tipo de caso especial.

### Guiones(multipalabras)

Delimitadores especiales:"-". Para las multipalabras compuestas formadas por guiones, la heuristica a implementar se activará cuando se detecte el guion cuando este es delimitador.Ocurrira al detectar un término que contenga por el medio el caracter"-"(NO rodeado de delimitadores o espacios en blanco, con ello si el guion es delimitador significará que no se permitirán dos guiones seguidos). Se detectará el inicio y final de la palabra compuesta cuando aparezca el blanco(aunque no aparezca entre los delimitadores) o cualquiera de los delimitadores definidos por el usuario. Por ejemplo, la siguiente secuencia de comandos:

Tokenizador a("-#", true,false);list<string> tokens;a.Tokenizar("MS-DOS p1 p2 UN-DOS-T

 TRES"

a.Tokenizar("pal1-MS-DOS p1 p2", tokens);

// La lista de tokens a devolver deberia contener(multipalabra MS-DOS y quitaria el primer- porque es delimitador y no está por el medio de la palabra):"pal1,MS-DOS, p1, p2"

a.Tokenizar("pal1-MS-DOS- p1 p2", tokens);

// La lista de tokens a devolver deberia contener(multipalabra MS-DOS y quitaria el primer y ultimo- porque es delimitador y no está por el medio de la palabra):"pal1,MS-DOS, p1, p2"

a.Tokenizar("pal1 MS-DOS--TRES p1 p2", tokens);

// La lista de tokens a devolver deberia contener(multipalabra MS-DOS y separaria por-- porque es delimitador y no está por el medio de la palabra):"pall,MS-DOS,TRES，p1, p2"

a.Tokenizar("pal1 MS-DOS-TRES---p1 p2", tokens);

// La lista de tokens a devolver deberia contener(multipalabra MS-DOS-TRES y separaria por---porque es delimitador y no está por el medio de la palabra):

"pall, MS-DOS-TRES,p1, p2"

a.Tokenizar("pal1 MS-DOS#p3 p1 p2", tokens);

// La lista de tokens a devolver deberia contener:"pa11,MS-DOS,p3,p1, p2"

a.Tokenizar("pa11#MS-DOS#p3 p1 p2", tokens);

// La lista de tokens a devolver deberia contener:"pa11, MS-DOS, p3, p1,p2"

a.Tokenizar("pal1#MS- DOS#p3 p1 p2", tokens);

// La lista de tokens a devolver deberia contener:"pa11, MS, DOS, p3, p1, p2"

a.Tokenizar("pal1#MS-DOS#p3 p1 p2", tokens);

// La lista de tokens a devolver deberia contener:"pa11, MS, DOS, p3, p1, p2"

a.DelimitadoresPalabra("/");

a.Tokenizar("MS-DOS p1 p2", tokens);

// La lista de tokens a devolver deberia contener(MS-DOS no se detectaria como multipalabra, sino como token normal ya que el- no es delimitador):"MS-

DOS, p1, p2"

a.Tokenizar("pal1-MS-DOS p1 p2", tokens);

// La lista de tokens a devolver deberia contener(no se detectaria multipalabra,sino como token normal ya que el-no es delimitador,no quita

el primer guion porque no está entre los delimitadores):"pal1,-MS-DOS，p1,p2"

a.Tokenizar("pal1 MS-DOS#p3 p1 p2", tokens);// La lista de tokens a devolver deberia contener(no separa#p3 porque# no está entre los delimitadores):"pal1,MS-DOS#p3 p1, p2"

a.Tokenizar("pal1#MS-DOS#p3 p1 p2", tokens);// La lista de tokens a devolver deberia contener:"pal1#MS-DOS#p3，p1，p2"

a.Tokenizar("pal1-MS-DOS-p1 p2", tokens);// La lista de tokens a devolver deberia contener(no se detectaria como multipalabra, sino como token normal ya que el- no es delimitador):"pal1,-MS-DOS-，p1，p2"

a.Tokenizar("pal1 MS-DOS--TRES p1 p2", tokens);// La lista de tokens a devolver deberia contener(no se detectaria como multipalabra, sino como token normal ya que el- no es delimitador):"pal1,MS-DOS--TRES, p1, p2"

a.Tokenizar("pal1 MS-DOS-TRES---p1 p2", tokens);// La lista de tokens a devolver deberia contener(no se detectaria como multipalabra, sino como token normal ya que el- no es delimitador):"pall,MS-DOS-TRES---p1, p2"

### URLs

Delimitadores especiales:"_:/.?&-=#@".Este caso se activará cuando se detecte un término que comience por SOLO los indicatores de URL“http:” o“https:” o“ftp:”(en minúsculas)seguido de algún caracter que no sea delimitador. Para detectar los limites de las URL se ha de implementar la heuristica que detecta una palabra que comienza por espacio en blanco(o cualquiera de los delimitadores definidos por el usuario) y SOLO los indicatores de URL"http:o"https:" o"ftp:"(en minúsculas) seguido por una secuencia de caracteres(incluidos"_:/.?&=#@" aunque estén definidos como delimitadores), sin ningún blanco por medio. Finalizarácuando se detecte un delimitador(excepto“_:/.?&-=#@") o un blanco(aunque no esté entre el conjunto de delimitadores). Por ejemplo, la siguiente secuencia de comandos(destacar que no se aplica la deteccion de e-mails u otros casos especiales dentro de la URL ya que es el primer caso especial que se comprueba):

Tokenizador a(",", true, false);list<string> tokens;string s="p0 http://intime.dlsi.ua.es:8080/dossierct/index.jsp?lang=es&status=probable&date=22-01-2013&newspaper=catedraTelefonicaUA@iuii.ua.es p1 p2";

a.Tokenizar(s, tokens);// La lista de tokens a devolver deberia contener(lo detecta como URL, NO como e-mail ya que la URL se detecta antes que el e-mail, porque el token viene precedido de"http" aunque no se ha detectado ningún delimitador especial"_:/.?&-=#@" que activase el caso URL):"p0,http://intime.dlsi.ua.es:8080/dossierct/index.jsp?lang=es&status=probable&date=22-01-2013&newspaper=catedraTelefonicaUA@iuii.ua.es,p1,p2"

a.DelimitadoresPalabra("@");a.Tokenizar(s, tokens);// La lista de tokens a devolver deberia contener(lo detecta como URL, NO como e-mail ya que la URL se detecta antes que el e-mail y el@ va como delimitador especial de URL):"p0,http://intime.dlsi.ua.es:8080/dossierct/index.jsp?lang=es&status=probable&date=22-01-2013&newspaper=catedraTelefonicaUA@iuii.ua.es,p1,p2"

a.DelimitadoresPalabra("/

a.Tokenizar(s, tokens);// La lista de tokens a devolver deberia contener(lo detecta como URL):"p0,http://intime.dlsi.ua.es:8080/dossierct/index.jsp?lang=es&status=probable&date=22-01-2013&newspaper=catedraTelefonicaUA@iuii.ua.es, p1, p2"

a.DelimitadoresPalabra("_:/.?&-=#@");a.Tokenizar(s, tokens);// La lista de tokens a devolver deberia contener:"p0,http://intime.dlsi.ua.es:8080/dossierct/index.jsp?lang=es&status=probable&date=22-01-2013&newspaper=catedraTelefonicaUA@iuii.ua.es,p1,p2"

a.DelimitadoresPalabra("/&");s="p0 hhttp://intime.dlsi.ua.es:8080/dossierct/index.jsp?lang=es&status=probable&dat e=22-01-2013 p1 p2";

a.Tokenizar(s, tokens);// La lista de tokens a devolver deberia contener:"p0, hhttp:,intime.dlsi.ua.es:8080，dossierct，index.jsp?lang=es，status=probable,date=22-01-2013，p1，p2"// No detecta una URL porque comienza por"hhttp:"

s="p0 Http://intime.dlsi.ua.es:8080/dossierct/=es&status=probable&date=22-01-2013 p1 p2";

a.Tokenizar(s, tokens);// La lista de tokens a devolver deberia contener(no detecta una URL porque comienza por“Http:" y porque pasarAminuscSinAcentos== false):"p0，Http:,intime.dlsi.ua.es:8080，dossierct，index.jsp?lang=es，status=probable，date=22-01-2013，p1，p2"

a.Tokenizar("http:////ab.", tokens);// La lista de tokens:“http:////ab.

a.PasarAminuscSinAcentos(true);

a.Tokenizar(s, tokens);// La lista de tokens a devolver deberia contener:"p0,http://intime.dlsi.ua.es:8080/dossierct/index.jsp?lang=es&status=probable&date=22-01-2013&newspaper=catedratelefonicaua@iuii.ua.es, p1, p2"// Si detecta una URL porque pasarAminuscSinAcentos== true, y ya que se pasa el token a minusculas y quitará acentos antes de antes de realizar la tokenizacion,"Http:" se convertira a"http:"

e-mails

 Delimitadores especiales:"@".Para los e-mails, se detectará la presencia de un e-mail en un término al detectar el@ por el medio de un término siendo este delimitador. Dicho término se inicia por un blanco o separador seguido de cualquier caracter, y contiene un solo"@" por medio. Además podrá contener después del"@" los caracteres".-_"(aunque estén definidos como delimitadores) cuando vayan rodeados de algún caracter no delimitador, sin ningún blanco por medio. Se detectará el final por la presencia de un espacio en blanco(aunque no esté definido como delimitador) o delimitador(excepto".-_" cuando vayan rodeados de algún caracter no delimitador). Por ejemplo:

a.DelimitadoresPalabra("@.&");

a.Tokenizar("catedraTelefonicaUA@iuii.ua.es p1 p2", tokens);// La lista de tokens a devolver deberia contener:"catedraTelefonicaUA@iuii.ua.es, p1, p2"

a.Tokenizar("catedraTelefonicaUA@@iuii.ua.es p1 p2", tokens);

// La lista de tokens a devolver deberia contener(el@@ hace que no se detecte como email, y para"iuii.ua.es" lo detecta como acronimo):"catedraTelefonicaUA,iuii.ua.es,p1,p2"

a.Tokenizar("pal1@iuii.ua.es p1 p2", tokens);

// La lista de tokens a devolver deberia contener(se ha quitado el@ porque es delimitador, no se he detectado un email):"pall,iuii.ua.es,p1,p2"

a.Tokenizar("pal1 cat@iuii.ua.es@cd p1 p2", tokens);

// La lista de tokens a devolver deberia contener(se separa por el primer porque al detectar el segundo@comprueba que no es un email, y al ser el@ un delimitador, detectaria un acronimo en el segundo ya que entraria en ese caso por aparecer el punto,el cual finalizaria al encontrar el@ ya que es delimitador):"pall,cat,iuii.ua.es,cd,p1, p2"

a.Tokenizar("pal1 cat@iuii@cd.ua.es p1 p2", tokens);

// La lista de tokens a devolver deberia contener(se separa por el primer porque al detectar el segundo@ comprueba que no es un email,y al ser el@un delimitador, detectaria un email en el segundo@):"pall,cat,iuii@cd.ua.es p1, p2"

a.DelimitadoresPalabra("&.");

a.Tokenizar("catedraTelefonicaUA@iuii.ua.es p1 p2", tokens);

// La lista de tokens a devolver deberia contener(no detecta e-mail sino acronimo ya que el@ no es delimitador y el punto si):

"catedraTelefonicaUA@iuii.ua.es, p1, p2"

a.Tokenizar("pal1@iuii.ua.es p1 p2",tokens);

// La lista de tokens a devolver deberia contener(no se quita el@ porque no es delimitador, pero no se ha detectado un email, sino un acronimo):"palli,@iuii.ua.es, p1, p2"

a.Tokenizar("pal1&@iuii.ua.es p1 p2", tokens);

// La lista de tokens a devolver deberia contener(separa por el& al ser delimitador; no detecta email ya que@ no es delimitador, lo mete en el token,el cual se detecta como acronimo):"pall,@iuii.ua.es, p1, p2"

a.Tokenizar("pall&catedra@iuii.ua.es p1 p2", tokens);

// La lista de tokens a devolver deberia contener(no lo detecta como email ya que el@ no es delimitador, sino como acronimo):"pall, catedra@iuii.ua.es,p1, p2"

a.Tokenizar("pal1 cat@iuii.ua.es@cd p1 p2", tokens);

// La lista de tokens a devolver deberia contener(no lo detecta como email ya que el@ no es delimitador,sino como acronimo):"pal1,cat@iuii.ua.es@cd,p1,p2"

a.DelimitadoresPalabra("@.-_");

a.Tokenizar("-catedraTelefonicaUA@iuii.ua.es@p1 p2", tokens);

// La lista de tokens a devolver deberia contener:

"catedraTelefonicaUA@iuii.ua.es, p1, p2"

a.Tokenizar("@p2@@dot.com@p1-p2", tokens);

// La lista de tokens a devolver deberia contener("dot.com" lo detecta como

 acrónimo y"p1-p2" como multipalabra):"p2, dot.com, p1-p2"

a.Tokenizar("a@a- b@- c@c--c d@d-- e@-e f@--", tokens);

// La lista de tokens a devolver deberia contener:"a@a, b,c@c,c,d@d,e,e,f"

### Acronimos

Delimitadores especiales:".".Este caso se activará cuando se detecte un punto(definido como delimitador) en el medio de un término. Para los acrónimos, se detectarán términos que contengan puntos por medio sin ningún blanco(aunque se haya definido el punto como separador). Los puntos han de estar separados por caracteres distinto del propio punto(p.ej.

"U..S" NO se detectaria como acronimo). Se detectará el final por la presencia de un espacio en blanco o delimitador o varios puntos seguidos. Los puntos del principio y final del término acronimo se eliminarán: p.ej."U.S.." se almacenaria como"U.S"; o“..U.S" se almacenaria como“U.S”. Por ejemplo:

a.DelimitadoresPalabra("@.&");a.Tokenizar("U.S.A p1 e.g.p2.La", ltl);// La lista de tokens a devolver deberia contener:"U.S.A, p1,e.g,p2,La"a.Tokenizar("U..S.A p1 e..g.p2. La", ltl);// La lista de tokens a devolver deberia contener(al encontrar el segundo punto seguido no lo considera como acronimo, por lo que extrae el primer token“U"; el siguiente token si lo detecta como acronimo"S.A"):"U,S.A,p1,e,g,p2, La"a.Tokenizar("U.S....A.BC.D", ltl);// La lista de tokens a devolver deberia contener(al encontrar el segundo

// La lista de tokens a devolver deberia contener(al encontrar el segundo punto seguido no lo considera como acronimo, por lo que extrae el primer acronimo“U.S”; el siguiente token si lo detecta como acronimo“A.BC.D”):"U.S,A.BC.D"

a.Tokenizar("...U.S.A p1 e..g. p2. La", lt1);// La lista de tokens a devolver deberia contener:U.S.A p1,e,g,p2, La"

a.Tokenizar("...U.S.A...p1 e..g.p2. La", ltl);// La lista de tokens a devolver deberia contener:U.S.A p1,e g,p2, La"

a.Tokenizar("..U.S.A@p1 e..g-p2. La", lt1);// La lista de tokens a devolver deberia contener(el acrónimo U.S.A finaliza al encontrar el@ que es delimitador;"g-p2" no lo detecta como multipalabra ya que el guion no es delimitador, pero tras detectar el segundo punto que hace que no sea acronimo y quita el punto delimitador del final):"U.S.A, pl,e, g-p2, La"

a.Tokenizar("Hack.4.Good p1", lt1);// La lista de tokens a devolver deberia contener:"Hack.4.Good, p1"

a.DelimitadoresPalabra("");//Pero al estar activados los casos especiales el blanco si se considerará separador a.Tokenizar("U.S.A.U.S.A.p1 p1 e.g.p2.La", lt1);// La lista de tokens a devolver deberia contener(no detecta ningún acrónimo al no ser el. un delimitador):"U.S.A,.U.S.A,.p1,p1,e.g.,p2.La"

a.Tokenizar("U..S.A p1 e..g. p2. La", lt1);// La lista de tokens a devolver deberia contener(no lo detecta como acronimo, ya que el. no es delimitador):p1, e..g., p2., La"

a.Tokenizar("...U.S.A p1 e..g.p2.La",lt1);// La lista de tokens a devolver deberia contener:...U.S.A，p1, e..g., p2.,La"

a.Tokenizar("a&U.S.A p1 e.g.p2.La",lt1);// La lista de tokens a devolver deberia contener:"a&U.S.A，p1，e.g.，p2.,La"

a.DelimitadoresPalabra("&");a.Tokenizar("a&U.S.A p1 e.g.p2.La",lt1);// La lista de tokens a devolver deberia contener(porque&es delimitador pero"U.S.A" no lo detecta como acronimo ya que el punto no es delimitador):"a, U.S.A,p1,e.g.,p2.,La"

### Numeros con puntos y comas

Delimitadores especiales:".,". Igualmente se aplicaria esta ultima heuristica SOLO cuando el son delimitadores y aparecen al principio del término o por el medio, y están

acompanados(en todo el token) SOLO de digitos numéricos(no se reconocerán números en formato cientifico, p.ej. 1,23E+10). Varios puntos o comas seguidos no representarán a un número(p.ej. en 3..2 el primer punto se considerará como delimitador, el segundo como parte de un número por lo que se le anadiría el cero en“0.2”). Se detectará el inicio por un blanco; o separador; o".," seguido de números en cuyo caso se le anadirá el 0 delante del término(p.ej.".35" se almacenaria"0.35"). Se detectará el final por la presencia de un espacio en blanco; o punto/coma seguido de blanco(los cuales no pertenecerian al término); o los simbolos%$seguidos de blanco(los cuales se almacenarian en un término posterior, aunque hubiesen sido definidos como delimitadores); o delimitador. Por ejemplo:

a.DelimitadoresPalabra("@.,&");

a.Tokenizar("pal1 10.000,34 10,000.34 10.000.123.456.789.009,3410,000,123,456,789,009.34 20.03 40,03 2005 10.20,10.0 20,0 La

20,12.456,7.8.9,",lt1);

// La lista de tokens a devolver deberia contener(se muestra separada por tabuladores en lugar de por comas como ocurre en los ejemplos anteriores por cuestiones de claridad; todos los terminos numericos con puntos o comas se detectan como numeros y no como acronimos, ya que los numeros se detectan antes que los acronimos; para el"10." no le aplicaria la heuristica al aparecer el punto al final, el cual tampoco seria acronimo ya que aparece un solo punto al final de la palabra, por lo que se extraeria como"10"quitandole el punto delimitador):"pal110.000,3410,000.34

10.000.123.456.789.009,34 10,000,123,456,789,009.34 20.0340,032005102010.0 20,0 La 20,12.456,7.8.9"

a.Tokenizar(".34,56", ltl);// La lista de tokens a devolver deberia contener:"0.340,56"

a.Tokenizar("pal1 10.35% 10,35% 23.000,3% 23,5$ 23.05$ 23,05$ 11.1$ 11.05$3.4% 4,3% 9$ 7% 9,56%@ 9,56%@", lt1);

// La lista de tokens a devolver deberia contener:"pal110.35%10,35%23.000,3 $\%$ 23,5$23.05$23,05$11.1$11.05$3.4%4,3 $\%$ 9$7%9569,56%"

// 9,56%@ no lo detectaria como número ya que no estádelimitado por delimitadores 6%$ seguido de blanco

 a.Tokenizar("pal1 10.00a 10.000.a.000 10/12/851,23E+10",lt1);La lista de tokens a devolver deberia contener(no extraeria numeros sino acronimos):"pal110.00a 10.000.a.000 10/12/85 123E+10"

a.Tokenizar("pa1\&10.00@10.000\&abc@10/12/85", lt1);

// La lista de tokens a devolver deberia contener(extraeria un numero al encontrar el punto en"10.00" finalizado en el@ que es delimitador(igual con

10.000); también extraeria un email en"abc@10/12/85"):"pal110.00

10.000 abc@10/12/85"

a.Tokenizar(".34@@&,56", ltl);// La lista de tokens a devolver deberia contener:"0.340,56"

a.Tokenizar("...10.000.a.000,,23.05 10/12/85 1,23E+10",lt1);

// La lista de tokens a devolver deberia contener(en"10.000.a.000" extraeria un acronimo del que quitaria los puntos del principio; en",,23.05" quitaria la primera coma ya que va seguida de otra coma, pero en la segunda si entraria en el caso de los numeros, y puesto que es el principio de la palabra le anadiria el cero inicial):"10.000.a.0000,23.0510/12/85 1

23E+10"

a.Tokenizar("...10.000.000,,23.0510/12/85 1,23E+10",lt1);

anadiria el cero inicial):"10.000.a.0000,23.0510/12/85 1 un numero del que quitaria los puntos del principio, menos el ultimo en el que anadiria el 0.; en",,23.05"quitaria la primera coma ya que va seguida de

otra coma,pero en la segunda si entraria en el caso de los numeros, y puesto que es el principio de la palabra le anadiria el cero inicial):0.10.000.0000,23.0510/12/85 123E+10"

a.Tokenizar("3..2 4,,,,5..35", lt1);

// La lista de tokens a devolver deberia contener(en"3..2" no lo detectaria ni como numero ni como acronimo ya que tiene dos puntos seguidos, pero al quitar el primer punto al ser delimitador, al analizar el siguiente punto que aparece al principio de una palabra, entonces entraria en el caso de los numeros por lo que le anadiria el cero del principio en"0.2"; algo similar ocurriria en"4,,,,5" salvo que no hay ambiguedad con el caso de los acronimos):"30.240,50.35"

a.DelimitadoresPalabra("");

a.Tokenizar("...10.000.a.000,,23.0510/12/85 1,23E+10", ltl);// La lista de tokens a developer deberia contener(no quita las, ni los.

porque ahora no son delimitadores,por lo que no detecta acronimos ni

 numeros):"...10.000.a.000,,23.0510/12/85 1,23E+10"

a.Tokenizar("3..24,,,,5.35"ltl);

// La lista de tokens a devolver deberia contener(no quita las, ni los.

porque ahora no son delimitadores, por lo que no detecta acronimos ni

 numeros):"3..24,,,,5..35"

### Aclaraciones

### Evaluacion de la practica

La nota se calculará del siguiente modo:

40% por la correctcion automatica con los ficheros de prueba.

20% por el cálculo de la eficiencia temporal.

20% por el cálculo de la eficiencia espacial.

20% por la revision presencial de la practica y de la memoria entregada, durante las practicas de laboratorio, en la que se justificarán/evaluarán las mejoras intentadas/implementadas en la practica. IMPORTANTE: se considerará esto como un examen, por lo que no valdran respuestas del tipo“hace mucho tiempo que hice la practica y no me acuerdo de cómo lo hice".

### Control de acentos y caracteres especiales

Se controlarán TODOS los acentos posibles: a,é,i,ó,ú,a,e,i,o,u,á,a,...y sus correspondientes mayúsculas.

Este proceso de quitar acentos y mayúsculas se realizará ANTES de la tokenizacion.

Para saber más de los diferentes formatos de codificacion de ficheros, se recomienda la lectura del material de campus virtual:UTF-8- Wikipedia,the free encyclopedia.pdf y https://www.utf8-chartable.de/



| Bits of code point | First code point | Last code point | Bytes in sequence | Byte 1 | Byte 2 | Byte 3 | Byte 4 | Byte 5 | Byte 6 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 7 | U+0000 | U+007F | 1 | 0xxxxxxx |  |  |  |  |  |
| 11 | U+0080 | U+07FF | 2 | 110xxxxx | 10xxxxxx |  |  |  |  |
| 16 | U+0800 | U+FFFF | 3 | 1110xxxx | 10xxxxxx | 10xxxxxx |  |  |  |
| 21 | U+10000 | U+1FFFFF | 4 | 11110xxx | 10xxxxxx | 10xxxxxx | 10xxxxxx |  |  |
| 26 | U+200000 | U+3FFFFFF | 5 | 111110xx | 10xxxxxx | 10xxxxxx | 10xxxxxx | 10xxxxxx |  |
| 31 | U+4000000 | U+7FFFFFFF | 6 | 1111110x | 10xxxxxxx | 10xxxxxxx | 10xxxxxxx | 10xxxxxxx | 10xxxxxxx |



| Character | Character | Binary code point | Binary UTF-8 | Hexadecimal UTF-8 |
| --- | --- | --- | --- | --- |
| $ | U+0024 | 0100100 | 00100100 | 24 |
|  | U+00A2 | 000 00010100010 | 11000010 10100010 | C2 A2 |
|  | U+20AC | 00100000 10101100 | 11100010  10101100 | E2 82 AC |
| 口 | U+10348 | 00001 00000011 01001000 | 11110000 10010000 10001101 10001000 | F0 90 8D 88 |

Es importante destacar que la evaluacion de la practica se realizará con corpus.tgz, dejado como material de campus virtual. Dicho corpus de ficheros y los ficheros de prueba están con codificacion ISO-8859(es decir, se utilizara un solo byte por cada caracter sea acentuado o no ver https://es.wikipedia.org/wiki/ISO/IEC 8859-1)("ISO-8859-1.pdf" en campus virtual):



| Oct | Dec | Hex | Carac | Descripcion |
| --- | --- | --- | --- | --- |
| 0241 | 161 | A1 |  | SIGNO DE EXCLAMACION ABIERTO |
| 0242 | 162 | A2 |  | SIGNO DE CENTAVO |
| 0243 | 163 | A3 | £ | SIGNO DE LIBRA ESTERLINA |
| 0244 | 164 | A4 | α | SIGNO MONETARIO |
| 0245 | 165 | A5 | ¥ | SIGNO DEL YEN/YUAN |
| 0246 | 166 | A6 |  | BARRA VERTICAL PARTIDA |
| 0247 | 167 | A7 |  | SIGNO DE SECCION |
| 0250 | 168 | A8 |  | DIERESIS |
| 0251 | 169 | A9 | 0 | SIGNO DE DERECHOS DE COPIA |
| 0252 | 170 | AA |  | INDICADOR ORDINAL FEMENINO |
| 0253 | 171 | AB | 《 | SIGNO DE COMILLAS LATINAS DE APERTURA |
| 0254 | 172 | AC |  | SIGNO DE NEGACION |
| 0255 | 173 | AD |  $-$  | GUION SEPARADOR DE SILABAS |
| 0256 | 174 | AE |  | SIGNO DE MARCA REGISTRADA |
| 0257 | 175 | AF |  $-$  | MACRON |



| 0350 | 232 | E8 |  | E MINUSCULA | CON | ACENTO GRAVE |
| --- | --- | --- | --- | --- | --- | --- |
| 0351 | 233 | E9 | é | E MINUSCULA | CON | ACENTO AGUDO |
| 0352 | 234 | EA | e | E MINUSCULA | CON | CIRCUNFLEJO |
| 0353 | 235 | EB | e | E MINUSCULA | MINUSCULA CON | DIERESIS |
| 0354 | 236 | EC |  | I MINUSCULA | MINUSCULA CON | ACENTO GRAVE |
| 0355 | 237 | ED | i | I MINUSCULA | CON | ACENTO AGUDO |
| 0356 | 238 | EE | i | I MINUSCULA | MINUSCULA CON | CIRCUNFLEJO |
| 0357 | 239 | EF | i | I MINUSCULA | MINUSCULA CON | DIERESIS |
| 0360 | 240 | F0 |  $\delta$  | ETH MINUSCULA |  |  |
| 0361 | 241 | F1 | n | ENE MINUSCULA | LA |  |
| 0362 | 242 | F2 |  $\delta$  | O MINUSCULA | CON | ACENTO GRAVE |
| 0363 | 243 | F3 |  $\delta$  | O MINUSCULA | CON | ACENTO AGUDO |
| 0364 | 244 | F4 |  $\delta$  | O MINUSCULA | CON | CIRCUNFLEJO |
| 0365 | 245 | F5 |  $\delta$  | O MINUSCULA | CON | TILDE |
| 0366 | 246 | F6 |  $\delta$  | O MINUSCULA | CON | DIERESIS |
| 0367 | 247 | F7 | ÷ | SIGNO DE DI | ISI(N | (N |
| 0370 | 248 | F8 |  | O MINUSCULA | CON | BARRA |
| 0371 | 249 | F9 | $$\begin{array}{l}\phi\\ \dot{u}\\ \dot{u}\\ \dot{u}\end{array}$$ | U MINUSCULA | CON | ACENTO GRAVE |
| 0372 | 250 | FA |  | U MINUSCULA | CON | ACENTO AGUDO |
| 0373 | 251 | FB | $$\begin{array}{l}\\ \\ \\ \\ \\ \\ \end{array}$$ | U MINUSCULA | CON | CIRCUNFLEJO |
| 0374 | 252 | FC |  | U MINUSCULA | CON | DIERESIS |
| 0375 | 253 | FD | y | Y MINUSCULA | CON | ACENTO AGUDO |
| 0376 | 254 | FE |  | THORN MINUS | ULA |  |
| 0377 | 255 | FF |  | Y MINUSCULA | CON | DIERESIS |

Para comprobar la codificacion de un archivo se utiliza el comando de Linux:file archivo

 Mucha atencion del formato(habitualmente UTF-8) en el que se guarda vuestro codigo,porque eso implica la codificacion del string que se almacena:

string s="a";cout<< s.size()<< endl;// Saldra tamano 1 si el fichero.cpp estácodificado en ISO-8859, pero saldrá 2 si está codificado en UTF-8

Qué hacer cuando en la ventana de la consola no aparecen los caracteres especiales(p.ej.,o acentos)? Leer:"Console displays wrong characters iin Windows-C++ Forum.pdf" en campus virtual:

1#include<iostream>// Object cout, manipulator endl 23 using std::cout;4 using std::endl;56 int main()7{8 cout<<"n"<< endl;9 cout<<"a"<< endl;10 cout<<"é"<< endl 11 cout<<"i"<< endl;12 cout<<"6"<< endl;13 cout<<"u"<< endl;14 return 0;15}

And I got the next output in the console:

AB $Y_{X}^{\prime}$ 

### Comprobacion automatica de los ficheros de prueba

A continuacion, se muestra el método propuesto para la comprobacion de los ficheros de prueba de las practicas mediante el script"corrigeAlumno" disponible en campus virtual, el cual necesitaría del makefile que se muestra en la siguiente seccion:

 $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$   $\#$ # SE EJECUTA DESDE EL DIRECTORIO QUE CONTIENE src lib include(p.ej../corrigeAlumno.sh desde el directorio que contiene src lib include)# DICHO DIRECTORIO NO CONTENDRA NINGUN ARCHIVO$EJE(p.ej. ya que en este ya que en este fichero EJE=practical, en ese directorio no podra haber ningun fichero que se llame"practical")#DICHO DIRECTORIO CONTENDRA UN FICHERO makefile QUE GENERE EL EJECUTABLE$EJE CUYO PROGRAMA PRINCIPAL SERA$MAIN(p.ej. ya que en este fichero EJE=practical,el makefile ha de crear un ejecutable de nombre"practical",como el como el makefile mostrado en la siguiente seccion)#EL SUBDIRECTORIO src:#* CONTENDRA LOS FICHEROS DE PRUEBA:*.cpp#* SUS SALIDAS CORRESPONDIENTES*.cpp.sal#* NO CONTENDRA NINGUN ARCHIVO$MAIN(el directorio src no debe contener ningun archivo con nombre"main.cpp" ya que MAIN=main.cpp)## corrigeAlumno# Fichero que contiene el main en el makefile MAIN=main.cpp# Nombre del ejecutable en el makefile EJE=practical

Al ejecutar dicho script, para cada fichero de prueba src/*.cpp, mostrará la salida correcta(src/*.cpp.sal) precedida por el caracter<, y a continuacion la salida del alumno precedida por>

### Fichero makefile para la correction de la practica

La practica se corregirá utilizando el siguiente fichero makefile, en el que no se anadirán opciones de optimizacion automatica de codigo(tipo-O3)

.PHONY= clean CC=g++OPTIONS=-g DEBUG=#-D DEBUG LIBDIR=lib INCLUDEDIR=include OBJ=tokenizador.o OBJ=$(patsubst$,$(LIBDIR)/$,$(_OBJ))all: practical practical:src/main.cpp$(OBJ)$(CC)$(OPTIONS)$(DEBUG)-I$(INCLUDEDIR)src/main.cpp$(OBJ) $-0$ practical$(LIBDIR)/%.o:$(LIBDIR)/%.cpp$(INCLUDEDIR)/%.h$(CC)$(OPTIONS)$(DEBUG)-c-I$(INCLUDEDIR)-o$@$<clean:rm-f$(OBJ)

### Control de tiempos de ejecucion

Seguidamente se muestra el fichero main.cpp, con el que se realizará el estudio de tiempos de ejecución, el cual se utilizará para evaluar las practicas:

#include<iostream>#include<string>#include<list>#include<sys/resource.h>#include"tokenizador.h"

using namespace std;

double getcputime(void){struct timeval tim;struct rusage ru;getrusage(RUSAGE_SELF,&ru);tim=ru.ru_utime;double t=(double)tim.tv_sec+(double)tim.tv_usec/ 1000000.0;tim=ru.ru_stime;t+=(double)tim.tv_sec+(double)tim.tv_usec/ 1000000.0;return t;}

main(){long double aa=getcputime();

Tokenizador a("\t,;::-+/*$$\dot{\,\Psi}\{\}[\,]\,()!?\&\#\backslash"\\ \backslash\langle<>",\,true,$$true);a.TokenizarListaFicheros("listaFicheros.txt");TODO EL CORPUS cout<<"Ha tardado"<< getcputime()- aa<<" segundos"<< endl;}

### Calculo de eficiencia espacial

Igualmente, para la evaluacion de la practica se analizará la eficiencia espacial, para lo que se utilizara: memory ejecutable. Este programa hace una estimacion(aproximada) de la maxima cantidad de memoria usada por otro programa cualquiera. Esto se consigue haciendo un muestreo del uso de memoria unas 16 veces por segundo, quedandose con el maximo. Dicho programa se creará mediante la siguiente compilacion:

g++ memory.cpp-o memory

 Se mostrará la memoria utilizada por el programa en la linea en neglita que se muestra a continuacion:

Memoria total usada: 10968 Kbytes

 Memoria total usada: 10968 Kbytes de datos: 10832 Kbytes"

"de pila: 136 Kbytes

 Este ano se intentará medir la suma acumulada de toda la memoria dinámica requerida por vuestros programas mediante el uso de valgrind. Concretamente se tomará el valor de la linea que devuelve el comando“valgrind./programa”(concretamente el valor de“bytes allocated”):

total heap usage:8,646 allocs,8,646 frees,16,248,582 bytes allocated

### Optimizacion de codigo de C++

 Para la optimizacion de codigo de C++ se recomienda la lectura del material dejado en campus virtual(ademas de otros materiales disponibles en campus virtual y en la Web): Optimizing C++-Wikibooks.pdf.

Aquí se detallan muchas posibilidades de mejora de la eficiencia temporal de vuestros programas en C++(p.ej. paso de parámetros por referencia, prefix vs. postfix, declaracion variables dentro de un bucle, acceso a memoria secundaria, etc.).

En cuanto a librerias posibles de utilizar en la practica, la limitacion es el utilizar cualquier librería que se pueda compilar con el makefile del enunciado(sin anadir ningún parametro al compilador) en los ordenadores de la EPS(con el software ahí instalado).

### Libreria STL: listas y mapas

Se puede utilizar la libreria STL, para lo que se puede consultar en http://en.cppreference.com/w/o en http://www.cplusplus.com/

Por ejemplo, los tipos lista y mapa: list y unordered_set. En el codigo anterior se ha mostrado ejemplos de uso del tipo list, y a continuacion se muestra un ejemplo de unordered_set:

unordered_set<string> stopWords;string cadena="elementoInsertado";stopWords.insert(cadena);if(stopWords.find(tokenExtraido)==stopWords.end())...for(unordered_set<string>::iterator it=stopWords.begin();it!=stopWords.end();++it)std:cout<<(*it)<< std::endl;it= stopWords.find(nomfich);if(it== stopWords.end())

cout<< stopWords.size();stopWords.clear();

### Aclaraciones comunes a todas las practicas

Se aconseja el uso de la herramienta VALGRIND para comprobar el manejo correcto de la memoria dinámica. Modo de uso:

valgrind--tool=memcheck--leak-check=full nombre_del_ejecutable

 Todas las operaciones especificadas son obligatorias.

Si una clase hace uso de otra clase, en el código nunca se debe incluir el fichero.cpp, sólo el.h.

En la parte PUBLIC no debe aparecer ninguna operacion que haga referencia a la representacion del tipo, sólo se pueden anadir operaciones de enriquecimiento de la clase.

En la parte PRIVATE de las clases se pueden anadir todos los atributos y métodos que sean necesarios para la implementacion de los tipos.

### Tratamiento de excepciones

Todos los métodos darán un mensaje de error(en cerr) cuando el alumno determine que se produzcan excepciones; para ello, se pueden anadir en la parte privada de la clase aquellas operaciones y variables auxiliares que se necesiten para controlar las excepciones.

Se considera excepcion aquello que no permite la normal ejecucion de un programa(por ejemplo, problemas al reservar memoria, problemas al abrir un fichero, etc.). NO se considera excepcion aquellos errores de tipo lógico debidos a las especificidades de cada clase.

De cualquier modo, todos los métodos deben devolver siempre una variable del tipo que se espera.

Los mensajes de error se mostrarán siempre por la salida de error estándar(cerr). El formato será:

ERROR: mensaje_de_error(al final un salto de linea).

### Forma de entrega

La practica se programará en el Sistema Operativo Linux,y en el lenguaje C++. Deberá compilar con la version instalada en los laboratorios de la Escuela Politécnica Superior.

La entrega de la practica se realizara:

•En el SERVIDOR DE PRACTICAS en http://pracdlsi.dlsi.ua.es/

A titulo INDIVIDUAL; por tanto requerirá del alumno que conozca su USUARIO y CONTRASENA en el Servidor de Practicas.

● Se podrán realizar cuantas entregas quiera el alumno, corrigiéndose solo la ultima entrega realizada. Tras cada entrega el alumno recibirá un correo electronico indicándole si se ha entregado en el formato correcto y el resultado de la ejecución.

Se podrá realizar cuantas entregas quiera el alumno: solo se corregirá la ultima practica entregada. Tras cada entrega, el servidor enviará al alumno un INFORME DE COMPILACION,para que el alumno compruebe que lo que ha entregado cumple las especificaciones pedidas y que se ha podido generar el ejecutable correctamente. Este informe también se podra consultar desde la pagina web de entrega de practicas del DLSI(http://pracdlsi.dlsi.ua.es e introducir el nombre de usuario y password). En caso de que la practica esté correctamente entregada, compilada y ejecutada, en este informe debe salir lo siguiente:

### DIFERENCIA CON FICHERO DE SALIDA DE REFERENCIA

Significa que la ejecucion ha sido correcta y coincide con la salida esperada en el fichero de comprobacion web publicado en campus virtual.

No es necesario entregar ni el makefile ni el main.cpp.

Para la entrega y correccion se utilizará el siguiente makefile(previamente mostrado) y el fichero"main.cpp" que se publicará posteriormente en campus virtual.

### Ficheros a entregar y formato de entrega

La practica debe ir organizada en 3 subdirectorios:

DIRECTORIO'include': contiene los ficheros(en MIN'SCULAS):

●“tokenizador.h”

DIRECTORIO'lib': contiene los ficheros(NO deben entregarse los ficheros objeto“.o”):

“tokenizador.cpp”"

DIRECTORIO'src':

TODOS los ficheros creados y utilizados por el alumno para comprobacion de la practica(ademas de los que se dejen disponibles a tal efecto en el campus virtual). Por ejemplo:“main1.cpp”y“main1.cpp.sal”.

●“complejidad.pdf” que contenga el calculo de la complejidad TEORICA(no análisis de tiempos en el ordenador) temporal y espacial(SOLO cotas del mejor y peor caso, no siendo necesario un calculo detallado por cada método del tokenizador)del algorithmo de tokenizacion de casos especiales, ademas de todas las mejoras introducidas y probadas en el tokenizador, tanto las que hayan tenido exito como las que no. Debe tener al menos los siguientes apartados:

o Introduccion: presentacion del problema, hipotesis de partida.

Análisis de la solucion implementada: algorithmo, estructuras de datos,...

o Justificacion de la solucion elegida: detalle de qué soluciones alternativas se han probado, justificando su descarte.

o Analisis de las mejoras realizadas en la practica: tanto en el algoritmo como en las estructuras de datos utilizadas.

Analisis de complejidad(teórica y practica) del tokenizador.

Además, en el directorio raiz, deberá aparecer el fichero“nombres.txt”: fichero de texto con los datos del autor. El formato de este fichero es:

### 1_DNI:DNI1

### 1_NOMBRE: APELLIDO1.1 APELLIDO1.2, NOMBRE1

Cuando llegue el momento de la entrega, toda la estructura de directorios ya explicada(iATENCION! excepto el MAKEFILE), debe estar comprimida en un fichero de forma que este NO supere los 300 K. Ejemplo:

user@srv4:~$ Is

 include

 lib

 nombres.txt

 src

 user@srv4:~$ tar cvzf PRACTICA.tgz*

### Evaluación

La practica se corregirá casi en su totalidad de un modo automatico, por lo que los nombres de las clases, métodos, ficheros a entregar, ejecutables y formatos de salida descritos en el enunciado de la practica SE HAN DE RESPETAR EN SU TOTALIDAD.

Uno de los objetivos de la practica es que el alumno sea capaz de comprender un conjunto de instrucciones y sea capaz de llevarlas a cabo. Por tanto, es esencial ajustarse completamente a las especificaciones de la practica.

Cuando se corrige la practica, el corrector automatico proporcionará ficheros de correccion llamados"main.cpp". Este fichero utilizará la sintaxis definida para cada clase y los nombres de los ficheros asignados a cada una de ellas:únicamente contendrá una serie de instrucciones#include con los nombres de los ficheros“.h”.

Las practicas no se pueden modificar una vez corregidas y evaluadas(no hay revision del código). Por lo tanto, es esencial ajustarse a las condiciones de entrega establecidas en este enunciado.

En especial, se debe llevar cuidado con los nombres de los ficheros y el formato especificado para la salida.