#ifndef NODOSIMPLE_H_INCLUDED
#define NODOSIMPLE_H_INCLUDED

#include <stddef.h>

typedef enum
{
    NODOSIMPLE_EXITO = 0,
    NODOSIMPLE_ERR_ARGS,
    NODOSIMPLE_ERR_MEM
} NODOSIMPLE_SALIDA;

typedef struct sNodoSimple
{
    void*                   dato;
    size_t                  tamanyoDato;
    struct sNodoSimple*     siguiente;
} NodoSimple;

int nodo_simple_asignar(NodoSimple** nuevo, size_t tamanyo);
int nodo_simple_fabricar(NodoSimple** nuevo, const void* dato, size_t tamanyo);

#endif // NODOSIMPLE_H_INCLUDED
