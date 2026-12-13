#include <nodo_simple.h>
#include <stdlib.h>
#include <string.h>

int nodo_simple_asignar(NodoSimple** nuevo, size_t tamanyo)
{
    *nuevo = malloc(sizeof(**nuevo));
    if ( !*nuevo )
    {
        return 0;
    }

    (*nuevo)->dato = malloc(tamanyo);
    if ( !(*nuevo)->dato )
    {
        free(*nuevo);
        return 0;
    }

    return 1;
}

int nodo_simple_fabricar(NodoSimple** nuevo, const void* dato, size_t tamanyo)
{
    if ( !nodo_simple_asignar(nuevo, tamanyo) )
    {
        return 0;
    }

    memcpy((*nuevo)->dato, dato, tamanyo);
    (*nuevo)->tamanyoDato = tamanyo;

    (*nuevo)->siguiente = NULL;

    return 1;
}