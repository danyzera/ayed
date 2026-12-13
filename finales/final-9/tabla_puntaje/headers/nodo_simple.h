#ifndef NODO_SIMPLE_H_INCLUDED
#define NODO_SIMPLE_H_INCLUDED

#include <stddef.h>

typedef struct sNodoSimple
{
    void* dato;
    size_t tamanyoDato;
    struct sNodoSimple* siguiente;
} NodoSimple;

int nodo_simple_asignar(NodoSimple** nuevo, size_t tamanyo);
int nodo_simple_fabricar(NodoSimple** nuevo, const void* dato, size_t tamanyo);

#endif