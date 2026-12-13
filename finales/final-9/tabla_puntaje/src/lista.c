#include <lista.h>
#include <stdlib.h>
#include <string.h>

#define MIN(n,m)((n)<(m)?(n):(m))

void lista_inicializar(Lista* lista)
{
    if ( !lista )
    {
        return;
    }

    *lista = NULL;
}

int lista_insertarOrdenadoHastaN(Lista* lista, const void* insertado, size_t tamanyoInsertado, size_t n, LISTA_CMP cmp)
{
    NodoSimple  *nuevo,
                *eliminado;

    if ( !lista || !insertado || !tamanyoInsertado || !n || !cmp )
    {
        return LISTA_ERR_ARGS;
    }

    while ( *lista && cmp(insertado, (*lista)->dato) >= 0 && n )
    {
        lista = &(*lista)->siguiente;
        n--;
    }

    if ( !n )
    {
        return LISTA_EXITO;
    }

    if ( !nodo_simple_fabricar(&nuevo, insertado, tamanyoInsertado) )
    {
        return LISTA_ERR_MEM;
    }

    nuevo->siguiente = *lista;
    *lista = nuevo;

    while ( *lista && n )
    {
        lista = &(*lista)->siguiente;
        n--;
    }

    while ( *lista )
    {
        eliminado = *lista;
        *lista = eliminado->siguiente;

        free(eliminado->dato);
        free(eliminado);
    }

    return LISTA_EXITO;
}

void lista_recorrer(const Lista* lista, LISTA_ACCION act, void* ctxAct)
{
    if ( !lista || !act )
    {
        return;
    }

    if ( !*lista )
    {
        return;
    }

    act((*lista)->dato, ctxAct);
    lista_recorrer(&(*lista)->siguiente, act, ctxAct);
}

int lista_buscar(const Lista* lista, void* consultado, size_t tamanyoConsultado, LISTA_CMP cmp)
{
    if ( !lista || !consultado || !tamanyoConsultado || !cmp )
    {
        return LISTA_ERR_ARGS;
    }

    while ( *lista && cmp(consultado, (*lista)->dato) != 0 )
    {
        lista = &(*lista)->siguiente;
    }

    if ( !*lista )
    {
        return LISTA_ERR_NOEXIST;
    }

    memcpy(consultado, (*lista)->dato, MIN(tamanyoConsultado, (*lista)->tamanyoDato));
    
    return LISTA_EXITO;
}

int lista_eliminar(Lista* lista, void* eliminado, size_t tamanyoEliminado, LISTA_CMP cmp)
{
    NodoSimple* elim;

    if ( !lista || !eliminado || !tamanyoEliminado || !cmp )
    {
        return LISTA_ERR_ARGS;
    }

    while ( *lista && cmp((*lista)->dato, eliminado) != 0 )
    {
        lista = &(*lista)->siguiente;
    }

    if ( !*lista )
    {
        return LISTA_ERR_NOEXIST;
    }

    elim = *lista;
    *lista = elim->siguiente;

    memcpy(eliminado, elim->dato, MIN(tamanyoEliminado, elim->tamanyoDato));

    free(elim->dato);
    free(elim);

    return LISTA_EXITO;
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