#include <nodo-simple.h>
#include <stdlib.h>

int nodoSimple_asignar(Nodo** n, size_t tamanyo)
{
    *n = malloc(sizeof(Nodo));
    if ( !*n )
    {
        return NODOSIMPLE_ERR_MEM;
    }
    (*n)->dato = malloc(tamanyo);
    if ( !(*n)->dato )
    {
        free(*n);
        return NODOSIMPLE_ERR_MEM;
    }

    return NODOSIMPLE_EXITO;
}