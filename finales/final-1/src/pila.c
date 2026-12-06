#include <pila.h>
#include <stdlib.h>
#include <string.h>

#define MIN(n,m)((n)<(m)?(n):(m))

static int __asignar(NodoPila** n, size_t tamanyo)
{
    *n = malloc(sizeof(NodoPila));
    if ( !*n ) return 0;
    (*n)->dato = malloc(tamanyo);
    if ( !(*n)->dato ) { free(*n); return 0; }

    return 1;
}

void pila_inicializar(Pila* tope)
{
    if ( !tope ) return;

    *tope = NULL;
}

int pila_apilar(Pila* tope, const void* apilado, size_t tamanyoApilado)
{
    NodoPila* nuevo;

    if ( !tope || !apilado || !tamanyoApilado )
        return PILA_PARAMS;

    if ( !__asignar(&nuevo, tamanyoApilado) )
        return PILA_LLENA;

    memcpy(nuevo->dato, apilado, tamanyoApilado);
    nuevo->tamanyoDato = tamanyoApilado;

    nuevo->siguiente = *tope;
    *tope = nuevo;

    return PILA_EXITO;
}

int pila_desapilar(Pila* tope, void* desapilado, size_t tamanyoDesapilado)
{
    NodoPila* eliminado;

    if ( !tope || !desapilado || !tamanyoDesapilado )
        return PILA_PARAMS;

    eliminado = *tope;
    if ( !eliminado )
        return PILA_VACIA;

    *tope = eliminado->siguiente;
    memcpy(desapilado, eliminado->dato, MIN(tamanyoDesapilado, eliminado->tamanyoDato));

    free(eliminado->dato);
    free(eliminado);

    return PILA_EXITO;
}

void pila_destruir(Pila* tope)
{
    NodoPila* eliminado;

    if ( !tope )
        return;

    while ( *tope )
    {
        eliminado = *tope;
        *tope = eliminado->siguiente;

        free(eliminado->dato);
        free(eliminado);
    }
}