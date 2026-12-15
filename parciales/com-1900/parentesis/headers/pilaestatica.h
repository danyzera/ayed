#ifndef PILAESTATICA_H
#define PILAESTATICA_H

#include <stddef.h>

#define MAX_BYTES_PILA 1024

typedef struct
{
    char    apilados[MAX_BYTES_PILA];
    size_t  tope;
} tPila;

void    pila_crear(tPila *pila);
void    pila_destruir(tPila *pila);
int     pila_push(tPila *pila, const void *apilado, size_t tamanyoApilado);
int     pila_pop(tPila *pila, void *desapilado, size_t tamanyoDesapilado);
int     pila_peek(const tPila *pila, void *consultado, size_t tamanyoConsultado);
int     pila_esVacia(const tPila *pila);
int     pila_esLlena(const tPila *pila, size_t tamanyoNecesario);

#endif