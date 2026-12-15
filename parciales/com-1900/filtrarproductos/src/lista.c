#include <lista.h>
#include <stdlib.h>
#include <string.h>

#define MIN(n,m) ((n)<(m)?(n):(m))

int lista_crear(Lista *pl)
{
    if ( !pl ) return LISTA_ERR_PARAMS;

    *pl = NULL;

    return LISTA_EXITO;
}

int lista_insertarOrdenado(Lista *pl, const void *insertado, size_t tamanyoInsertado, int (*cmp)(const void *, const void *))
{
    Nodo *nuevo;

    if ( !pl || !insertado || !tamanyoInsertado ) return LISTA_ERR_PARAMS;

    if ( *pl && cmp( insertado, (*pl)->dato ) > 0 )
        return lista_insertarOrdenado(&(*pl)->siguiente, insertado, tamanyoInsertado, cmp);
    else
    {
        nuevo = malloc( sizeof(Nodo) );
        if ( !nuevo ) return LISTA_ERR_MEM;
        nuevo->dato = malloc( tamanyoInsertado );
        if ( !nuevo->dato ) { free(nuevo); return LISTA_ERR_MEM; }
        
        memcpy(nuevo->dato, insertado, tamanyoInsertado);
        nuevo->tamanyoDato = tamanyoInsertado;

        nuevo->siguiente = *pl;
        *pl = nuevo;

        return LISTA_EXITO;
    }
}

int lista_sacarPrimero(Lista *pl, void *extraido, size_t tamanyoExtraido)
{
    Nodo *adjunto;

    if ( !pl || !extraido || !tamanyoExtraido ) return LISTA_ERR_PARAMS;

    if ( !*pl ) return LISTA_VACIA;

    adjunto = *pl;
    *pl = adjunto->siguiente;

    memcpy(extraido, adjunto->dato, MIN(adjunto->tamanyoDato, tamanyoExtraido));

    free(adjunto->dato);
    free(adjunto);

    return LISTA_EXITO;
}

int lista_map(Lista *pl, void (*funcion)(void *))
{
    if ( !pl || !funcion ) return LISTA_ERR_PARAMS;

    if ( !*pl ) return LISTA_EXITO;

    funcion( (*pl)->dato );

    return lista_map(&(*pl)->siguiente, funcion);
}

/* O(n^2), pero sirve para cualquier lista */
int lista_condensarDuplicados(Lista *pl, int (*cmp)(const void *, const void *), void (*condensar)(void *, const void *))
{
    Nodo    *fijo,
            *consultado,
            *eliminado,
            *anterior;

    if ( !pl || !cmp || !condensar ) return LISTA_ERR_PARAMS;

    while ( *pl )
    {
        fijo = *pl;
        anterior = fijo;
        consultado = fijo->siguiente;
        while ( consultado )
        {
            if ( cmp( consultado->dato, fijo->dato ) == 0 )
            {
                eliminado = consultado;
                consultado = eliminado->siguiente;
                anterior->siguiente = eliminado->siguiente;
                condensar(fijo->dato, eliminado->dato);
                free(eliminado->dato);
                free(eliminado);
            }
            else
            {
                anterior = consultado;
                consultado = consultado->siguiente;
            }
        }
        pl = &(*pl)->siguiente;
    }

    return LISTA_EXITO;
}

/* O(n), solo para ordenadas */
int lista_condensarDuplicadosListaOrdenada(Lista *pl, int (*cmp)(const void *, const void *), void (*condensar)(void *, const void *) )
{
    Nodo    *actual,
            *eliminado;

    if ( !pl || !cmp || !condensar ) return LISTA_ERR_PARAMS;

    actual = *pl;

    while ( actual && actual->siguiente )
    {
        if ( cmp(actual->dato, actual->siguiente->dato) == 0 )
        {
            eliminado = actual->siguiente;
            actual->siguiente = eliminado->siguiente;

            condensar(actual->dato, eliminado->dato);

            free(eliminado->dato);
            free(eliminado);
        }
        else
            actual = actual->siguiente;
    }

    return LISTA_EXITO;
}

int lista_filtrarEn(const Lista *pl, Lista *pf, int (*filtro)(const void *, const void *), const void *contexto)
{
    Nodo *nuevo;

    if ( !pl || !pf || !filtro ) return LISTA_ERR_PARAMS;

    while ( *pl )
    {
        if ( filtro( (*pl)->dato , contexto ) )
        {
            nuevo = malloc(sizeof(Nodo));
            if ( !nuevo ) return LISTA_ERR_MEM;
            nuevo->dato = malloc( (*pl)->tamanyoDato );
            if ( !nuevo->dato ) { free(nuevo); return LISTA_ERR_MEM; }

            nuevo->tamanyoDato = (*pl)->tamanyoDato;
            memcpy(nuevo->dato, (*pl)->dato, nuevo->tamanyoDato);

            nuevo->siguiente = *pf;
            *pf = nuevo;
        }
        pl = &(*pl)->siguiente;
    }

    return LISTA_EXITO;
}

int lista_destruir(Lista *pl)
{
    Nodo *eliminado;

    if ( !pl ) return LISTA_ERR_PARAMS;

    if ( !*pl ) return LISTA_EXITO;

    eliminado = *pl;
    *pl = eliminado->siguiente;
    
    free(eliminado->dato);
    free(eliminado);

    return lista_destruir(pl);
}