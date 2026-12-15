#ifndef PILADINAMICA_H_INCLUDED
#define PILADINAMICA_H_INCLUDED

#define MIN(X,Y) ((X)<(Y)?(X):(Y))

#include <stdio.h>
#include <stdlib.h>

typedef struct sNodo
{
    void * data;
    size_t tamanyoData;
    struct sNodo * siguiente;
}tNodo;
typedef tNodo * tPila;

void pila_crear(tPila *);

int pila_push(tPila *,const void *,size_t);
int pila_pop(tPila *,void *,size_t);
int pila_peek(const tPila *,void *,size_t);

int pila_isEmpty(const tPila *);
int pila_isFull(const tPila *,size_t);

void pila_vaciar(tPila *);

#endif // PILADINAMICA_H_INCLUDED