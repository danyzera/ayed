#include <lista.h>
#include <nodo_simple.h>
#include <stdlib.h>
#include <string.h>

void lista_inicializar(Lista* lista)
{
    if ( !lista )
    {
        return;
    }

    *lista = NULL;
}

int lista_push_front(Lista* lista, const void* insertado, size_t tamanyoInsertado)
{
    Nodo* nuevo;

    if ( !lista || !insertado || !tamanyoInsertado )
    {
        return LISTA_ERR_ARGS;
    }

    if ( nodo_simple_fabricar(&nuevo, insertado, tamanyoInsertado) != NODO_SIMPLE_EXITO )
    {
        return LISTA_ERR_MEM;
    }

    nuevo->siguiente = *lista;
    *lista = nuevo;

    return LISTA_EXITO;
}

void lista_mostrar(const Lista* lista, LISTA_FMT fmt)
{
    if ( !lista || !fmt )
    {
        return;
    }

    if ( !*lista )
    {
        return;
    }

    fmt((*lista)->dato);

    lista_mostrar(&(*lista)->siguiente, fmt);
}

void lista_mostrarRevesCumpleFiltro(const Lista* lista, LISTA_FMT fmt, LISTA_FTR ftr, void* ctx)
{
    if ( !lista || !fmt || !ftr )
    {
        return;
    }

    if ( !*lista )
    {
        return;
    }

    lista_mostrarRevesCumpleFiltro(&(*lista)->siguiente, fmt, ftr, ctx);

    if ( ftr((*lista)->dato, ctx) )
    {
        fmt((*lista)->dato);
    }
}

void lista_destruir(Lista* lista)
{
    Nodo* eliminado;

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
