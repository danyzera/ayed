#include "../headers/pilaestatica.h"
#include <string.h>
#include <stddef.h>

#define MIN(n,m) ((n)<(m)?(n):(m))

void pila_crear(tPila *pila)
{
    pila->tope = sizeof(pila->apilados);
}

void pila_destruir(tPila *pila)
{
    pila->tope = sizeof(pila->apilados);
}

int pila_push(tPila *pila, const void *apilado, size_t tamanyoApilado)
{
    if ( pila->tope < tamanyoApilado + sizeof(tamanyoApilado) )
        return 0;

    pila->tope -= tamanyoApilado;
    memcpy( pila->apilados + pila->tope, apilado, tamanyoApilado );
    pila->tope -= sizeof(tamanyoApilado);
    memcpy( pila->apilados + pila->tope, &tamanyoApilado, sizeof(tamanyoApilado) );
    
    return 1;
}

int pila_pop(tPila *pila, void *desapilado, size_t tamanyoDesapilado)
{
    size_t tamanyoAlmacenado;

    if ( pila->tope >= sizeof(pila->apilados) )
        return 0;

    memcpy( &tamanyoAlmacenado, pila->apilados + pila->tope, sizeof(tamanyoAlmacenado) );
    pila->tope += sizeof(tamanyoAlmacenado);

    memcpy(desapilado, pila->apilados + pila->tope, MIN(tamanyoAlmacenado,tamanyoDesapilado) );
    pila->tope += tamanyoAlmacenado;

    return 1;
}

int pila_peek(const tPila *pila, void *consultado, size_t tamanyoConsultado)
{
    size_t tamanyoAlmacenado;

    if ( pila->tope >= sizeof(pila->apilados) )
        return 0;

    memcpy( &tamanyoAlmacenado, pila->apilados + pila->tope, sizeof(tamanyoAlmacenado) );
    memcpy(consultado, pila->apilados + pila->tope + sizeof(tamanyoAlmacenado), MIN(tamanyoAlmacenado,tamanyoConsultado) );

    return 1;
}

int pila_esVacia(const tPila *pila)
{
    return pila->tope >= sizeof(pila->apilados);
}

int pila_esLlena(const tPila *pila, size_t tamanyoNecesario)
{
    return pila->tope < sizeof(tamanyoNecesario) + tamanyoNecesario;
}