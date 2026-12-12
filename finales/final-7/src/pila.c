#include <pila.h>
#include <stdlib.h>
#include <string.h>

#define MIN(n,m)((n)<(m)?(n):(m))

static int fabricarNodo(Nodo** nuevo, const void* dato, size_t tamanyo)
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

void pila_inicializar(Pila* pila)
{
    if ( !pila )
    {
        return;
    }

    *pila = NULL;
}

int pila_push(Pila* pila, const void* insertado, size_t tamanyoInsertado)
{
    Nodo* nuevo;

    if ( !pila || !insertado || !tamanyoInsertado )
    {
        return PILA_ERR_ARGS;
    }

    if ( !fabricarNodo(&nuevo, insertado, tamanyoInsertado) )
    {
        return PILA_ERR_MEM;
    }

    nuevo->siguiente = *pila;
    *pila = nuevo;

    return PILA_EXITO;
}

int pila_pop(Pila* pila, void* extraido, size_t tamanyoExtraido)
{
    Nodo* eliminado;

    if ( !pila || !extraido || !tamanyoExtraido )
    {
        return PILA_ERR_ARGS;
    }

    eliminado = *pila;
    if ( !eliminado )
    {
        return PILA_ERR_VACIA;
    }

    *pila = eliminado->siguiente;

    memcpy(extraido, eliminado->dato, MIN(tamanyoExtraido, eliminado->tamanyoDato));

    free(eliminado->dato);
    free(eliminado);

    return PILA_EXITO;
}

int pila_peek(const Pila* pila, void* consultado, size_t tamanyoConsultado)
{
    if ( !pila || !consultado || !tamanyoConsultado )
    {
        return PILA_ERR_ARGS;
    }

    if ( !*pila )
    {
        return PILA_ERR_VACIA;
    }

    memcpy(consultado, (*pila)->dato, MIN(tamanyoConsultado, (*pila)->tamanyoDato));

    return PILA_EXITO;
}

int pila_esVacia(const Pila* pila)
{
    if ( !pila )
    {
        return 1;
    }

    return NULL == *pila;
}

void pila_destruir(Pila* pila)
{
    Nodo* eliminado;

    if ( !pila )
    {
        return;
    }

    while ( *pila )
    {
        eliminado = *pila;
        *pila = eliminado->siguiente;

        free(eliminado->dato);
        free(eliminado);
    }
}
