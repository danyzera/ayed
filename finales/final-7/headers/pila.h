#ifndef PILA_H_INCLUDED
#define PILA_H_INCLUDED

#include <stddef.h>

typedef enum
{
    PILA_EXITO = 0,
    PILA_ERR_MEM,
    PILA_ERR_ARGS,
    PILA_ERR_VACIA
} PILA_SALIDA;

typedef struct sNodo
{
    void* dato;
    size_t tamanyoDato;
    struct sNodo* siguiente;
} Nodo;

typedef Nodo* Pila;

void pila_inicializar(Pila* pila);

int pila_push(Pila* pila, const void* insertado, size_t tamanyoInsertado);
int pila_pop(Pila* pila, void* extraido, size_t tamanyoExtraido);
int pila_peek(const Pila* pila, void* consultado, size_t tamanyoConsultado);

int pila_esVacia(const Pila* pila);

void pila_destruir(Pila* pila);

#endif // PILA_H_INCLUDED
