#include <nodosimple.h>
#include <stdlib.h>
#include <string.h>

#include <nodosimple.h>

int nodo_simple_asignar(NodoSimple** nuevo, size_t tamanyo)
{
    if ( !nuevo || !tamanyo )
    {
        return NODOSIMPLE_ERR_ARGS;
    }

    *nuevo = malloc(sizeof(**nuevo));
    if ( !*nuevo )
    {
        return NODOSIMPLE_ERR_MEM;
    }

    (*nuevo)->dato = malloc(tamanyo);
    if ( !(*nuevo)->dato )
    {
        free(*nuevo);
        return NODOSIMPLE_ERR_MEM;
    }

    return NODOSIMPLE_EXITO;
}

int nodo_simple_fabricar(NodoSimple** nuevo, const void* dato, size_t tamanyo)
{
    int resultado;

    if ( !nuevo || !dato || !tamanyo )
    {
        return NODOSIMPLE_ERR_ARGS;
    }

    if ( ( resultado = nodo_simple_asignar(nuevo, tamanyo) ) != NODOSIMPLE_EXITO )
    {
        return resultado;
    }

    memcpy((*nuevo)->dato, dato, tamanyo);
    (*nuevo)->tamanyoDato = tamanyo;

    (*nuevo)->siguiente = NULL;

    return NODOSIMPLE_EXITO;
}
