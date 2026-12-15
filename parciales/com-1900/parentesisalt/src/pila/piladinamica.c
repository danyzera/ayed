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
    Nodo *eliminado;

    while ( *pila )
    {
        eliminado = *pila;
        *pila = eliminado->siguiente;
        free( eliminado->encapsulado.contenido );
        free(eliminado);
    }
}

int pila_push(Pila *pila, const void *insertado, size_t tamanyoInsertado)
{
    Nodo *nuevo;

    nuevo = malloc( sizeof(Nodo) );
    if ( !nuevo ) return SIN_MEM;
    nuevo->encapsulado.contenido = malloc(tamanyoInsertado);
    if ( !nuevo->encapsulado.contenido ){ free(nuevo); return SIN_MEM; }

    memcpy(nuevo->encapsulado.contenido, insertado, tamanyoInsertado);
    nuevo->encapsulado.tamanyoContenido = tamanyoInsertado;
    nuevo->siguiente = *pila;
    *pila = nuevo;

    return TODO_OK;
}

int pila_pop(Pila *pila, void *extraido, size_t tamanyoExtraido)
{
    Nodo *quitado;

    if ( !*pila || !pila || !extraido || tamanyoExtraido == 0 )
        return NO_EXISTE;

    quitado = *pila;
    *pila = quitado->siguiente;

    memcpy(extraido, quitado->encapsulado.contenido, MIN(tamanyoExtraido, quitado->encapsulado.tamanyoContenido));
    free(quitado->encapsulado.contenido);
    free(quitado);

    return TODO_OK;
}

int pila_peek(const Pila *pila, void *consultado, size_t tamanyoConsultado)
{
    if ( !*pila || !pila || !consultado || tamanyoConsultado == 0 )
        return NO_EXISTE;

    memcpy(
        consultado,
        (*pila)->encapsulado.contenido,
        MIN(tamanyoConsultado, (*pila)->encapsulado.tamanyoContenido)
    );

    return TODO_OK;
}

int pila_esLlena(const Pila *pila, size_t tamanyo)
{
    (void)pila;

    void *datoNecesario;
    Nodo *necesario;

    datoNecesario = malloc(tamanyo);
    free(datoNecesario);
    necesario = malloc( sizeof(Nodo) );
    free(necesario);

    return !datoNecesario || !necesario;
}

int pila_esVacia(const Pila *pila)
{
    return *pila == NULL;
}