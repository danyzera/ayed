#include <nodo_simple.h>
#include <stdlib.h>
#include <string.h>

int nodo_simple_asignar(Nodo** nuevo, size_t tamanyo)
{
    if ( !nuevo || !tamanyo )
    {
        return NODO_SIMPLE_ERR_ARGS;
    }

    *nuevo = malloc(sizeof(**nuevo));
    if ( !*nuevo )
    {
        return NODO_SIMPLE_ERR_MEM;
    }

    (*nuevo)->dato = malloc(tamanyo);
    if ( !(*nuevo)->dato )
    {
        free(*nuevo);
        return NODO_SIMPLE_ERR_MEM;
    }

    return NODO_SIMPLE_EXITO;
}

int nodo_simple_fabricar(Nodo** nuevo, const void* dato, size_t tamanyo)
{
    int resultado;

    if ( !nuevo || !dato || !tamanyo )
    {
        return NODO_SIMPLE_ERR_ARGS;
    }

    if ( ( resultado = nodo_simple_asignar(nuevo, tamanyo) ) != NODO_SIMPLE_EXITO )
    {
        return resultado;
    }

    memcpy((*nuevo)->dato, dato, tamanyo);
    (*nuevo)->tamanyoDato = tamanyo;
    (*nuevo)->siguiente = NULL;

    return NODO_SIMPLE_EXITO;
}
