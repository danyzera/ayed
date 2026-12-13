#!/bin/bash

# Se da que el lote solo tiene registros para seis iniciales distintas
# Aunque se lo pruebe con una tabla más grande, el resultado seguirá siendo el mismo

echo -e "Con tabla de una unica posicion:\n\n"

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/tabla_puntajes -l file/txt/lote.txt -o file/txt/salida.txt -t 1

echo -e "Con tabla de dos posiciones:\n\n"

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/tabla_puntajes -l file/txt/lote.txt -o file/txt/salida.txt -t 2

echo -e "Con tabla de tres posiciones:\n\n"

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/tabla_puntajes -l file/txt/lote.txt -o file/txt/salida.txt -t 3

echo -e "Con tabla de cuatro posiciones:\n\n"

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/tabla_puntajes -l file/txt/lote.txt -o file/txt/salida.txt -t 4

echo -e "Con tabla de cinco posiciones:\n\n"

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/tabla_puntajes -l file/txt/lote.txt -o file/txt/salida.txt -t 5

echo -e "Con tabla de seis posiciones:\n\n"

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/tabla_puntajes -l file/txt/lote.txt -o file/txt/salida.txt -t 6

echo -e "Con tabla de siete posiciones:\n\n"

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/tabla_puntajes -l file/txt/lote.txt -o file/txt/salida.txt -t 7