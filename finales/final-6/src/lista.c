#include <lista.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN(n,m)((n)<(m)?(n):(m))

static int fabricarNodo(NodoLista** nuevo, const void* dato, size_t tamanyo)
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

    memcpy((*nuevo)->dato, dato, tamanyo);
    (*nuevo)->tamanyoDato = tamanyo;

    (*nuevo)->siguiente = NULL;

    return 1;
}

void lista_inicializar(Lista* lista)
{
    if ( !lista )
    {
        return;
    }

    *lista = NULL;
}

int lista_insertarOrdenadoMergeDuplicados(Lista* lista, const void* insertado, size_t tamanyoInsertado, LISTA_CMP cmp, LISTA_ACM acm)
{
    NodoLista* nuevo;
    int comparacion = 0;

    if ( !lista || !insertado || !tamanyoInsertado || !cmp || !acm )
    {
        return LISTA_ERR_ARGS;
    }

    while ( *lista && ( comparacion = cmp(insertado, (*lista)->dato) ) > 0 )
    {
        lista = &(*lista)->siguiente;
    }

    if ( *lista && comparacion == 0 )
    {
        acm((*lista)->dato, insertado);
        return LISTA_EXITO;
    }

    if ( !fabricarNodo(&nuevo, insertado, tamanyoInsertado) )
    {
        return LISTA_ERR_MEM;
    }

    nuevo->siguiente = *lista;
    *lista = nuevo;

    return LISTA_EXITO;
}

int lista_sacarPrimero(Lista* lista, void* extraido, size_t tamanyoExtraido)
{
    NodoLista* eliminado;

    if ( !lista || !extraido || !tamanyoExtraido )
    {
        return LISTA_ERR_ARGS;
    }

    eliminado = *lista;
    if ( !eliminado )
    {
        return LISTA_ERR_VACIA;
    }

    *lista = eliminado->siguiente;

    memcpy(extraido, eliminado->dato, MIN(tamanyoExtraido, eliminado->tamanyoDato));

    free(eliminado->dato);
    free(eliminado);

    return LISTA_EXITO;
}

void lista_destruir(Lista* lista)
{
    NodoLista* eliminado;

    if ( !lista )
    {
        return;
    }

    while ( *lista )
    {
        eliminado = *lista;
        *lista = eliminado->siguiente;

        free(eliminado->dato);
        free(eliminado);
    }
}