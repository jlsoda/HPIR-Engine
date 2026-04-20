.PHONY: clean

CC=g++
OPTIONS=-g
DEBUG=#-D DEBUG
LIBDIR=lib
INCLUDEDIR=include
_OBJ=indexadorHash.o tokenizador.o stemmer.o indexadorInformacion.o
OBJ=$(patsubst %,$(LIBDIR)/%,$(_OBJ))

all: indexador

indexador: tads/main.cpp $(OBJ)
	$(CC) $(OPTIONS) $(DEBUG) -I$(INCLUDEDIR) tads/main.cpp $(OBJ) -o indexador

$(LIBDIR)/%.o: tads/%.cpp $(INCLUDEDIR)/%.h
	$(CC) $(OPTIONS) $(DEBUG) -c -I$(INCLUDEDIR) -o $@ $<

clean:
	rm -f $(OBJ)
	rm .lista_fich
	rm corrigeUno.res
