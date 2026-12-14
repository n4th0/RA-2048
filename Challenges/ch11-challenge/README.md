# Challenge 11: modelos lineales y generalización

La segunda parte de tu motor de Machine Learning en C++: regresión lineal, regresión logística con descenso por gradiente, transformaciones no lineales Φ, la cota VC en código y el experimento de sesgo y varianza. Con él entrenas una IA para el Pong que usa una transformación Φ de grado 1, 2 o 3.

Necesitas g++ 14 o posterior (C++23). El juego (`bin/pong`) funciona en Linux de 64 bits (x86-64) con glibc 2.36 o posterior.

## Qué hay aquí

```text
include/ml/ml.hpp      El motor de perceptrón: datos, preparación, perceptrón y evaluación
include/ml/linear.hpp  Lo nuevo: cada función dice en qué ejercicio la programas
include/ml/rng.hpp     Generador de números aleatorios (el mismo del Pong) y shuffle
src/engine/            El motor de perceptrón, ya resuelto. Puedes cambiarlo por el tuyo
src/ejNN.cpp           Tus 12 ejercicios, uno por fichero
src/given.cpp          Rutinas ya resueltas
src/train.cpp          El programa ./train: datos del Pong -> modelo para el Pong
src/ejercicios.cpp     El programa ./ejercicios: experimentos con datos sintéticos
tests/                 Las pruebas P1 y P2 de cada ejercicio
lib/libmlref.a         La solución de referencia de los 12 ejercicios, compilada
bin/pong               El juego
data/                  Guarda aquí tus grabaciones
```

## Órdenes

```sh
make TEST=ej05      # compila y prueba el ejercicio 5: P1 y P2, con lo esperado y lo obtenido
make tests          # prueba los 12 ejercicios
make                # compila ./train y ./ejercicios con tus soluciones
make REF="05 09"    # los compila con la referencia en los ejercicios 5 y 9
                    # (para avanzar mientras los terminas)
make clean          # borra lo compilado
```

En las pruebas de un ejercicio, las demás funciones son las de la referencia: un ejercicio no depende de que los otros estén bien.

## Del juego a tu IA

```sh
# 1. Grabar: juega tú (pala izquierda, teclas A y Z) y se guarda cada frame
./bin/pong play -r expert:1 -t 60 --out data/ana.csv --obs legacy

# 2. Entrenar: barrido de complejidad y modelo final de grado 2
./train data/*.csv --name Azules --degree 2 -o azules.model

# 3. Probar: 100 partidos sin pantalla contra el experto 2, y uno para verlo
./bin/pong match -l linear:azules.model -r expert:2 -n 100 --headless
./bin/pong play -l linear:azules.model -r expert:2
```

`./train --help` muestra sus opciones (grado, tamaño del paso, épocas, filtro...). `./bin/pong --help`, las del juego. `./ejercicios` ejecuta los experimentos con datos sintéticos.

Si grabas varias veces en el mismo fichero, las partidas se añaden al final. `./train` junta varios ficheros sin mezclar sus partidas.

## Elegir las entradas

Con `--obs legacy`, el Pong graba 7 entradas ya calculadas. Con `--obs full` graba los valores tal cual: tu pala (`my_y`, `my_vy`), la del rival (`rival_y`, `rival_vy`) y cada pelota K (`bK_x`, `bK_y`, `bK_vx`, `bK_vy`). Con varias pelotas (`--balls`), cada una tiene sus columnas.

`./train --features` entrena con las columnas que elijas. El modelo las lleva escritas y el Pong las calcula igual al jugar:

```sh
./bin/pong play -r expert:1 -t 60 --obs full --out data/ana-full.csv
./train data/ana-full.csv --features my_y,my_vy,b0_x,b0_y,b0_vx,b0_vy -o mio.model
./bin/pong match -l linear:mio.model -r expert:2 -n 100 --headless
```

Los ficheros de `--obs legacy` y los de `--obs full` tienen columnas distintas: no se pueden juntar en el mismo entrenamiento.

## Créditos
- `bin/pong` es TeXtModE ML-PONG'26, basado en TeXtModE PONG, (c) 2001 Francisco J. Gallego-Durán y Eduardo Barredo Sánchez. Lleva incluida la biblioteca [ncurses](https://invisible-island.net/ncurses/), de Thomas E. Dickey y colaboradores. Licencia tipo MIT.
- (c) 2026 Francisco J. Gallego-Durán, (@FranGallegoBR, @ProfesorRetroman). Universidad de Alicante.
- Desarrollo asistido por Claudio (Claude Opus 5.5, de Anthropic).
