#include <cola.h>
#include <stdlib.h>
#include <string.h>

#define MIN(n,m) ((n)<(m)?(n):(m))

void cola_inicializar(Cola *cola)
{
    if ( !cola ) return;

    cola->primero = NULL;
    cola->ultimo = NULL;
}

int cola_encolar(Cola *cola, const void *encolado, size_t tamanyoEncolado)
{
    Nodo *nuevo;

    if ( !cola || !encolado || !tamanyoEncolado ) return COLA_ERR_PARAMS;

    nuevo = malloc(sizeof(Nodo));
    if (!nuevo) return COLA_ERR_MEM;
    nuevo->dato = malloc(tamanyoEncolado);
    if (!nuevo->dato) { free(nuevo); return COLA_ERR_MEM; }

    memcpy(nuevo->dato, encolado, tamanyoEncolado);
    nuevo->tamanyoDato = tamanyoEncolado;
    nuevo->siguiente = NULL;

    if ( cola->ultimo ) cola->ultimo->siguiente = nuevo;
    else cola->primero = nuevo;

    cola->ultimo = nuevo;

    return COLA_EXITO;
}

int cola_peek(const Cola *cola, void *consultado, size_t tamanyoConsultado)
{
    if ( !cola || !consultado || !tamanyoConsultado ) return COLA_ERR_PARAMS;
    
    if ( !cola->primero ) return COLA_ERR_VACIA;

    memcpy(consultado, cola->primero->dato, MIN(tamanyoConsultado, cola->primero->tamanyoDato));
    
    return COLA_EXITO;
}

int cola_desencolar(Cola *cola, void *desencolado, size_t tamanyoDesencolado)
{
    Nodo *eliminado;

    if ( !cola || !desencolado || !tamanyoDesencolado ) return COLA_ERR_PARAMS;

    if ( !cola->primero ) return COLA_ERR_VACIA;

    eliminado = cola->primero;
    cola->primero = eliminado->siguiente;
    if ( !cola->primero ) cola->ultimo = NULL;

    memcpy(desencolado, eliminado->dato, MIN(tamanyoDesencolado, eliminado->tamanyoDato));

    free(eliminado->dato);
    free(eliminado);

    return COLA_EXITO;
}

int cola_isEmpty(const Cola *cola)
{
    return cola && !cola->primero;
}

int cola_isFull(const Cola *cola, size_t tamanyoDato)
{
    void *pruebaNodo, *pruebaBloque;

    (void) cola;

    pruebaNodo = malloc(sizeof(Nodo));
    free(pruebaNodo);

    pruebaBloque = malloc(tamanyoDato);
    free(pruebaBloque);

    return !pruebaNodo || !pruebaBloque;
}

void cola_destruir(Cola *cola)
{
    Nodo *eliminado;

    if ( !cola ) return;

    eliminado = cola->primero;

    while (eliminado)
    {
        cola->primero = eliminado->siguiente;
        free(eliminado->dato);
        free(eliminado);
        eliminado = cola->primero;
    }

    cola->primero = NULL;
    cola->ultimo = NULL;
}