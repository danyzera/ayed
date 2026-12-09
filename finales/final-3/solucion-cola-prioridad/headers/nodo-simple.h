#ifndef NODOSIMPLE_H_INCLUDED
#define NODOSIMPLE_H_INCLUDED

#include <stddef.h>

#define NODOSIMPLE_EXITO            0
#define NODOSIMPLE_ERR_MEM          1

typedef struct nodo
{
    void*           dato;
    size_t          tamanyoDato;
    struct nodo*    siguiente;
} Nodo;

int nodoSimple_asignar(Nodo** n, size_t tamanyo);

#endif