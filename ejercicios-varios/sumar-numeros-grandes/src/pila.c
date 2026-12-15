#include <pila.h>
#include <stdlib.h>
#include <string.h>

void pila_crear(tPila * pila)
{
    *pila = NULL;
}

int pila_push(tPila * pila, const void * dato, size_t tamanyoDato)
{
    tNodo * nuevo;

    nuevo = (tNodo*)malloc(sizeof(tNodo));
    if (!nuevo)
    {
        return 0;
    }

    nuevo->data = malloc(tamanyoDato);
    if (!(nuevo->data))
    {
        free(nuevo);
        return 0;
    }

    memcpy(nuevo->data, dato, tamanyoDato);
    nuevo->tamanyoData = tamanyoDato;

    nuevo->siguiente = *pila;
    *pila = nuevo;

    return 1;
}

int pila_pop(tPila * pila, void * dato, size_t tamanyoDato)
{
    tNodo * eliminado;

    if (*pila == NULL)
    {
        return 0;
    }

    eliminado = *pila;
    *pila = eliminado->siguiente;

    memcpy(dato, eliminado->data, MIN(eliminado->tamanyoData,tamanyoDato));

    free(eliminado->data);
    free(eliminado);

    return 1;
}

int pila_peek(const tPila * pila, void * datoConsultado, size_t tamanyoDato)
{
    if (!(*pila))
    {
        return 0;
    }

    memcpy(datoConsultado, (*pila)->data, MIN((*pila)->tamanyoData, tamanyoDato));

    return 1;
}

int pila_isEmpty(const tPila * pila)
{
    return *pila == NULL;
}

int pila_isFull(const tPila * pila, size_t tamanyoDatoIngresar)
{
    tNodo * nodoTest;
    void * infoTest;
    int estado;

    (void)pila;

    nodoTest = (tNodo*)malloc(sizeof(tNodo));
    infoTest = malloc(sizeof(tamanyoDatoIngresar));

    estado = !nodoTest || !infoTest;

    free(nodoTest);
    free(infoTest);

    return estado;
}

void pila_vaciar(tPila * pila)
{
    tNodo * eliminado_i;

    while (*pila)
    {
        eliminado_i = *pila;
        *pila = (*pila)->siguiente;
        free(eliminado_i->data);
        free(eliminado_i);
    }
}