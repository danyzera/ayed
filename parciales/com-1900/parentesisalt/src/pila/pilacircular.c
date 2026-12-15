#include "../../headers/pila.h"
#include <stdlib.h>
#include <string.h>

#define MIN(n,m) ((n)<(m)?(n):(m))

void pila_crear(Pila *pila)
{
    *pila = NULL;
}

void pila_destruir(Pila *pila)
{
    Nodo *destruido;

    if ( !pila ) return;

    while ( *pila )
    {
        destruido = (*pila)->siguiente;
        if ( *pila == destruido ) *pila = NULL;
        else (*pila)->siguiente = destruido->siguiente;
        free(destruido->encapsulado.contenido);
        free(destruido);
    }
}

int pila_push(Pila *pila, const void *insertado, size_t tamanyoInsertado)
{
    Nodo *nuevo;

    if ( !pila || !insertado || tamanyoInsertado == 0)
        return NO_EXISTE;

    nuevo = malloc( sizeof(Nodo) );
    if ( !nuevo ) return SIN_MEM;
    nuevo->encapsulado.contenido = malloc( tamanyoInsertado );
    if ( !nuevo->encapsulado.contenido ) { free(nuevo); return SIN_MEM; }

    memcpy(nuevo->encapsulado.contenido, insertado, tamanyoInsertado);
    nuevo->encapsulado.tamanyoContenido = tamanyoInsertado;

    if ( !*pila ) { nuevo->siguiente = nuevo; *pila = nuevo; }
    else { nuevo->siguiente = (*pila)->siguiente; (*pila)->siguiente = nuevo; }

    return TODO_OK;
}

int pila_pop(Pila *pila, void *extraido, size_t tamanyoExtraido)
{
    Nodo *tope;

    if ( !pila || !*pila || !extraido || tamanyoExtraido == 0 )
        return NO_EXISTE;

    tope = (*pila)->siguiente;

    /* Enlazado */
    if ( tope == *pila ) *pila = NULL;
    else (*pila)->siguiente = tope->siguiente;

    /* Copia */
    memcpy(
        extraido,
        tope->encapsulado.contenido,
        MIN(tamanyoExtraido, tope->encapsulado.tamanyoContenido)
    );

    /* Liberacion */
    free(tope->encapsulado.contenido);
    free(tope);

    return TODO_OK;
}

int pila_peek(const Pila *pila, void *consultado, size_t tamanyoConsultado)
{
    if ( !pila || !*pila || !consultado || tamanyoConsultado == 0 )
        return NO_EXISTE;

    memcpy(
        consultado,
        (*pila)->siguiente->encapsulado.contenido,
        MIN((*pila)->siguiente->encapsulado.tamanyoContenido, tamanyoConsultado)
    );

    return TODO_OK;
}

int pila_esLlena(const Pila *pila, size_t tamanyo)
{
    void *datoNecesario;
    Nodo *nodoNecesario;

    (void)pila;

    nodoNecesario = malloc(sizeof(Nodo));
    free(nodoNecesario);
    datoNecesario = malloc(tamanyo);
    free(datoNecesario);

    return !nodoNecesario || !datoNecesario;
}

int pila_esVacia(const Pila *pila)
{
    return NULL == *pila;
}