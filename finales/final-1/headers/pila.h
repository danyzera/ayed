#ifndef PILA_H_INCLUDED
#define PILA_H_INCLUDED

#include <stddef.h>

#define PILA_EXITO          0
#define PILA_LLENA          1
#define PILA_VACIA          2
#define PILA_PARAMS         3

typedef struct nodoPila
{
    void*               dato;
    size_t              tamanyoDato;
    struct nodoPila*    siguiente;
} NodoPila;

typedef NodoPila *Pila;

void pila_inicializar(Pila* tope);

int pila_apilar(Pila* tope, const void* apilado, size_t tamanyoApilado);
int pila_desapilar(Pila* tope, void* desapilado, size_t tamanyoDesapilado);

void pila_destruir(Pila* tope);

#endif