.PHONY: clean
CC=g++
OPTIONS=-pg 
DEBUG= #-D DEBUG
LIBDIR=lib
INCLUDEDIR=include
_OBJ= tokenizador.o
OBJ= $(patsubst %,$(LIBDIR)/%,$(_OBJ))

all: practica1

practica1: src/main.cpp $(OBJ)
	$(CC) $(OPTIONS) $(DEBUG) -I$(INCLUDEDIR) src/main.cpp $(OBJ) -o practica1

practica1_minimal: mediciones/main_minimal.cpp $(OBJ)
	$(CC) $(OPTIONS) $(DEBUG) -I$(INCLUDEDIR) mediciones/main_minimal.cpp $(OBJ) -o practica1_minimal

$(LIBDIR)/%.o : $(LIBDIR)/%.cpp $(INCLUDEDIR)/%.h
	$(CC) $(OPTIONS) $(DEBUG) -c -I$(INCLUDEDIR) -o $@ $<

clean:
	rm -f $(OBJ)
	rm -f corpus/*.tk
	rm -f gmon.out
	rm -f corrigeUno.res