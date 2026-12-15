#include <lista.h>
#include <stdlib.h>
#include <string.h>

int lista_crear(Lista *pl)
{
    if ( !pl ) return LISTA_ERR_PARAMS; /* Todas las guard las hago sobre funciones expuestas, para no usar punteros nulos */

    *pl = NULL;

    return LISTA_EXITO;
}

int lista_agregarPrincipio(Lista *pl, void *datoInsertado, size_t tamanyoDatoInsertado)
{
    Nodo *nuevo;

    if ( !pl || !datoInsertado || !tamanyoDatoInsertado ) return LISTA_ERR_PARAMS;

    nuevo = malloc( sizeof(Nodo) );
    if ( !nuevo ) return LISTA_ERR_MEM;
    nuevo->dato = malloc(tamanyoDatoInsertado);
    if ( !nuevo->dato ) { free(nuevo); return LISTA_ERR_MEM; }

    memcpy(nuevo->dato, datoInsertado, tamanyoDatoInsertado);
    nuevo->tamanyoDato = tamanyoDatoInsertado;

    nuevo->siguiente = *pl;
    *pl = nuevo;

    return LISTA_EXITO;
}

int lista_agregarFinal(Lista *pl, void *datoInsertado, size_t tamanyoDatoInsertado)
{
    Nodo *nuevo;

    if ( !pl || !datoInsertado || !tamanyoDatoInsertado ) return LISTA_ERR_PARAMS;

    while ( *pl )
        pl = &(*pl)->siguiente;

    nuevo = malloc( sizeof(Nodo) );
    if ( !nuevo ) return LISTA_ERR_MEM;
    nuevo->dato = malloc(tamanyoDatoInsertado);
    if ( !nuevo->dato ) { free(nuevo); return LISTA_ERR_MEM; }

    memcpy(nuevo->dato, datoInsertado, tamanyoDatoInsertado);
    nuevo->tamanyoDato = tamanyoDatoInsertado;

    nuevo->siguiente = *pl;
    *pl = nuevo;

    return LISTA_EXITO;
}

int lista_recorrer(Lista *pl, void (*actuar)(void *))
{
    if ( !pl || !actuar ) return LISTA_ERR_PARAMS;

    while ( *pl )
    {
        actuar( (*pl)->dato );
        pl = &(*pl)->siguiente;
    }

    return LISTA_EXITO;
}

Lista *__obtenerMenor(Lista *pl, int (*cmp)(const void *, const void *))
{
    Lista *temporal;

    if ( !*pl ) return NULL;

    temporal = pl;
    pl = &(*pl)->siguiente;

    while ( *pl )
    {
        if ( cmp( (*pl)->dato, (*temporal)->dato ) < 0 )
            temporal = pl;

        pl = &(*pl)->siguiente;
    }

    return temporal;
}

int lista_ssort(Lista *pl, int (*cmp)(const void *, const void *))
{
    Lista   *menorSublista;
    Nodo    *paraElIntercambio;

    if ( !pl || !cmp ) return LISTA_ERR_PARAMS;

    while ( *pl )
    {
        if ( ( menorSublista = __obtenerMenor(pl, cmp) ) != pl )
        {
            paraElIntercambio = *menorSublista;
            *menorSublista = paraElIntercambio->siguiente;

            paraElIntercambio->siguiente = *pl;
            *pl = paraElIntercambio;
        }

        pl = &(*pl)->siguiente;
    }

    return LISTA_EXITO;
}

int lista_isort(Lista *pl, int (*cmp)(const void *, const void *))
{
    Lista   momentanea;
    Lista   *plMomentanea;
    Nodo    *extraidoDesdeOriginal;

    if (!pl || !cmp) return LISTA_ERR_PARAMS;

    momentanea = NULL;

    while (*pl)
    {
        /* Aislar el nodo */
        extraidoDesdeOriginal = *pl;
        *pl = extraidoDesdeOriginal->siguiente;
        extraidoDesdeOriginal->siguiente = NULL;

        plMomentanea = &momentanea;

        /* Inserción ordenada */
        /* Forzar inserción al incicio desplazándose hasta encontrar la posición correcta */
        while (*plMomentanea &&
               cmp((*plMomentanea)->dato, extraidoDesdeOriginal->dato) <= 0)
        {
            plMomentanea = &(*plMomentanea)->siguiente;
        }

        extraidoDesdeOriginal->siguiente = *plMomentanea;
        *plMomentanea = extraidoDesdeOriginal;
    }

    *pl = momentanea;

    return LISTA_EXITO;
}

int lista_invertir(Lista *pl)
{
    Nodo    *actual,
            *anterior,
            *siguiente;

    if ( !pl ) return LISTA_ERR_PARAMS;

    actual = *pl;
    anterior = NULL;
    siguiente = NULL;

    while ( actual )
    {
        siguiente = actual->siguiente;
        actual->siguiente = anterior;

        anterior = actual;
        actual = siguiente;
    }

    *pl = anterior;

    return LISTA_EXITO;
}

/* Mi version recontra poco ortodoxa

void lista_rec_invertirWrapped(Lista * inicio, Lista *pl, Nodo *anterior)
{
    if ( !*pl )
    {
        *inicio = anterior;
        return;
    }

    lista_rec_invertirWrapped(inicio, &(*pl)->siguiente, *pl);
    (*pl)->siguiente = anterior;
}

int lista_rec_invertir(Lista *pl)
{
    if ( !pl ) return LISTA_ERR_PARAMS;
    
    lista_rec_invertirWrapped(pl, pl, NULL);

    return LISTA_EXITO;
}

*/

/* La version de la IA siempre triunfante */

Nodo * lista_rec_invertirInterna(Nodo *actual, Nodo *anterior)
{
    Nodo *siguiente;

    if ( !actual ) return anterior;

    siguiente = actual->siguiente;
    actual->siguiente = anterior;

    return lista_rec_invertirInterna(siguiente,actual);
}

int lista_rec_invertir(Lista *pl)
{
    if ( !pl ) return LISTA_ERR_PARAMS;

    *pl = lista_rec_invertirInterna(*pl, NULL);

    return LISTA_EXITO;
}

int lista_destruir(Lista *pl)
{
    Nodo *eliminado;

    if ( !pl ) return LISTA_ERR_PARAMS;

    while ( *pl )
    {
        eliminado = *pl;
        *pl = eliminado->siguiente;

        free(eliminado->dato);
        free(eliminado);
    }

    /* pl = NULL; Al dope */
    return LISTA_EXITO;
}