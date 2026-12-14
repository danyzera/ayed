#ifndef NODO_SIMPLE_H_INCLUDED
#define NODO_SIMPLE_H_INCLUDED

#include <stddef.h>

typedef enum
{
    NODO_SIMPLE_EXITO = 0,
    NODO_SIMPLE_ERR_MEM,
    NODO_SIMPLE_ERR_ARGS
} NODO_SIMPLE_SALIDA;

typedef struct sNodo
{
    void*           dato;
    size_t          tamanyoDato;
    struct sNodo*   siguiente;
} Nodo;

int nodo_simple_asignar(Nodo** nuevo, size_t tamanyo);
int nodo_simple_fabricar(Nodo** nuevo, const void* dato, size_t tamanyo);

#endif
