# Motor de Machine Learning del Challenge 11: modelos lineales
#
#   make                  compila ./train y ./ejercicios con tus soluciones
#   make REF="05 09"      los compila usando la solución de referencia en los
#                         ejercicios 5 y 9 (para avanzar sin tenerlos)
#   make TEST=ej05        compila y ejecuta las pruebas P1 y P2 del ejercicio 5
#   make tests            ejecuta las pruebas de los 12 ejercicios
#   make clean            borra lo compilado
#
# Cada ejercicio se compila por separado (src/ejNN.cpp): si uno tiene un
# error, los demás se pueden seguir probando. En las pruebas de un ejercicio,
# las demás funciones de estos 12 ejercicios son las de la solución de referencia
# (lib/libmlref.a); las del motor de perceptrón son las de src/engine/.

CXX      ?= g++
# -D_GLIBCXX_ASSERTIONS: un índice fuera de un vector para el programa con un mensaje,
# en vez de leer o escribir memoria que no es suya
CXXFLAGS := -std=c++23 -O2 -Wall -Wextra -Wpedantic -Iinclude -Itests -D_GLIBCXX_ASSERTIONS
EJS      := 01 02 03 04 05 06 07 08 09 10 11 12
REF      ?=
MINE     := $(filter-out $(REF),$(EJS))
ENGINE   := build/engine/data.o build/engine/prepare.o build/engine/perceptron.o build/engine/evaluate.o
COMMON   := build/given.o $(ENGINE)
REFLIB   := lib/libmlref.a
HEADERS  := include/ml/ml.hpp include/ml/linear.hpp include/ml/rng.hpp

# train y ejercicios se enlazan siempre: así make REF="..." usa la REF que le des
.PHONY: all tests clean run-test train ejercicios
.SECONDARY:

ifdef TEST
all: run-test
else
all: train ejercicios
endif

train: build/train.o $(COMMON) $(MINE:%=build/ej%.o) $(REFLIB)
	$(CXX) -o $@ $^

ejercicios: build/ejercicios.o $(COMMON) $(MINE:%=build/ej%.o) $(REFLIB)
	$(CXX) -o $@ $^

run-test: build/test_$(TEST)
	@./build/test_$(TEST)

build/test_ej%: build/tests/test_ej%.o build/ej%.o $(COMMON) $(REFLIB)
	$(CXX) -o $@ $^

tests:
	@ok=0; for e in $(EJS); do \
	   if $(MAKE) -s build/test_ej$$e >/dev/null 2>&1; then \
	      if ./build/test_ej$$e >/dev/null; then echo "ej$$e: OK"; ok=$$((ok+1)); \
	      else echo "ej$$e: falla (make TEST=ej$$e para ver el detalle)"; fi; \
	   else echo "ej$$e: no compila (make TEST=ej$$e para ver el error)"; fi; \
	done; echo "Ejercicios correctos: $$ok de 12"

build/%.o: src/%.cpp $(HEADERS)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/tests/%.o: tests/%.cpp tests/test.hpp $(HEADERS)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf build train ejercicios
