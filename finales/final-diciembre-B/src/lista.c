#include <lista.h>
#include <nodosimple.h>
#include <stdlib.h>
#include <string.h>

#define MIN(n,m)((n)<(m)?(n):(m))

void lista_inicializar(Lista* lista)
{
    if ( !lista)
    {
        return;
    }

    *lista = NULL;
}

int lista_push_back(Lista* lista, const void* insertado, size_t tamanyoInsertado)
{
    NodoSimple* nuevo;

    if ( !lista || !insertado || !tamanyoInsertado )
    {
        return LISTA_ERR_ARGS;
    }

    if ( nodo_simple_fabricar(&nuevo, insertado, tamanyoInsertado)
        != NODOSIMPLE_EXITO )
    {
        return LISTA_ERR_MEM;
    }

    while ( *lista )
    {
        lista = &(*lista)->siguiente;
    }

    nuevo->siguiente = NULL;
    *lista = nuevo;

    return LISTA_EXITO;
}

int lista_pop_front(Lista* lista, void* extraido, size_t tamanyoExtraido)
{
    NodoSimple* eliminado;

    if ( !lista || !extraido || !tamanyoExtraido )
    {
        return LISTA_ERR_ARGS;
    }

    if ( !*lista )
    {
        return LISTA_ERR_VACIA;
    }

    eliminado = *lista;
    *lista = eliminado->siguiente;

    memcpy(extraido, eliminado->dato, MIN(tamanyoExtraido, eliminado->tamanyoDato));

    free(eliminado->dato);
    free(eliminado);

    return LISTA_EXITO;
}

int lista_borrar(Lista* lista, void* borrado, size_t tamanyoExtraido, LISTA_CMP cmp)
{
    NodoSimple* eliminado;

    if ( !lista || !borrado || !tamanyoExtraido )
    {
        return LISTA_ERR_ARGS;
    }

    while ( *lista )
    {
        if ( cmp(borrado, (*lista)->dato) == 0 )
        {
            eliminado = *lista;
            *lista = eliminado->siguiente;

            memcpy(borrado, eliminado->dato, MIN(tamanyoExtraido, eliminado->tamanyoDato));

            free(eliminado->dato);
            free(eliminado);

            return LISTA_EXITO;
        }

        lista = &(*lista)->siguiente;
    }

    return LISTA_ERR_NOEXIST;
}

void lista_destruir(Lista* lista)
{
    NodoSimple* eliminado;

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
