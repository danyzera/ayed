#include <cola.h>
#include <nodo-simple.h>
#include <stdlib.h>
#include <string.h>

#define MIN(n,m)((n)<(m)?(n):(m))

void cola_inicializar(Cola* cola)
{
    if ( !cola )
    {
        return;
    }

    cola->frente = NULL;
    cola->fondo = NULL;
}

int cola_encolar(Cola* cola, const void* encolado, size_t tamanyoEncolado)
{
    Nodo* nuevo;

    if ( !cola || !encolado || !tamanyoEncolado )
    {
        return COLA_ARGS;
    }

    if ( nodoSimple_asignar(&nuevo, tamanyoEncolado) != NODOSIMPLE_EXITO )
    {
        return COLA_LLENA;
    }

    memcpy(nuevo->dato, encolado, tamanyoEncolado);
    nuevo->tamanyoDato = tamanyoEncolado;

    nuevo->siguiente = NULL;

    if ( cola->fondo )
    {
        cola->fondo->siguiente = nuevo;
    }
    else
    {
        cola->frente = nuevo;
    }

    cola->fondo = nuevo;

    return COLA_EXITO;
}

int cola_desencolar(Cola* cola, void* desencolado, size_t tamanyoDesencolado)
{
    Nodo* eliminado;

    if ( !cola || !desencolado || !tamanyoDesencolado )
    {
        return COLA_ARGS;
    }

    eliminado = cola->frente;
    if ( !eliminado )
    {
        return COLA_VACIA;
    }

    memcpy(desencolado, eliminado->dato, MIN(tamanyoDesencolado, eliminado->tamanyoDato));

    cola->frente = eliminado->siguiente;
    if ( !cola->frente )
    {
        cola->fondo = NULL;
    }

    free(eliminado->dato);
    free(eliminado);

    return COLA_EXITO;
}

int cola_verFrente(const Cola* cola, void* consultado, size_t tamanyoConsultado)
{
    if ( !cola || !consultado || !tamanyoConsultado )
    {
        return COLA_ARGS;
    }

    if ( !cola->frente )
    {
        return COLA_VACIA;
    }

    memcpy(consultado, cola->frente->dato, MIN(tamanyoConsultado, cola->frente->tamanyoDato));

    return COLA_EXITO;
}

int cola_esVacia(const Cola* cola)
{
    if ( !cola )
    {
        return 1;
    }

    return cola->frente == NULL;
}

int cola_esLlena(const Cola* cola, size_t tamanyoPrueba)
{
    void    *pruebaNodo,
            *pruebaDato;
    int     estado;

    (void)cola; /* Evitando warnings, y al mismo tiempo siguiendo la firma estudiada... */

    pruebaNodo = malloc(sizeof(Nodo));
    pruebaDato = malloc(tamanyoPrueba);

    estado = !pruebaNodo || !pruebaDato;

    free(pruebaNodo);
    free(pruebaDato);

    return estado;
}

void cola_destruir(Cola* cola)
{
    Nodo* eliminado;

    if ( !cola )
    {
        return;
    }

    while ( cola->frente )
    {
        eliminado = cola->frente;
        cola->frente = eliminado->siguiente;

        free(eliminado->dato);
        free(eliminado);
    }

    cola->fondo = NULL;
}