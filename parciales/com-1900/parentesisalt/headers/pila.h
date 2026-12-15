#ifndef PILA_H
#define PILA_H

#define TODO_OK     0
#define SIN_MEM     1
#define NO_EXISTE   2

#include <stddef.h>

typedef struct
{
    void *contenido;
    size_t tamanyoContenido;
} ElementoGenerico;
typedef struct nodo Nodo;
typedef struct nodo
{
    ElementoGenerico encapsulado;
    Nodo *siguiente;
} Nodo;
typedef Nodo *Pila;

void pila_crear(Pila *pila);
void pila_destruir(Pila *pila);

int pila_push(Pila *pila, const void *insertado, size_t tamanyoInsertado);
int pila_pop(Pila *pila, void *extraido, size_t tamanyoExtraido);
int pila_peek(const Pila *pila, void *consultado, size_t tamanyoConsultado);

int pila_esLlena(const Pila *pila, size_t tamanyo);
int pila_esVacia(const Pila *pila);

#endif