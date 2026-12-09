#include <lista.h>
#include <stdlib.h>
#include <string.h>

#define MIN(n,m)((n)<(m)?(n):(m))

static int _asignar(Nodo** n, size_t t)
{
    *n = malloc(sizeof(Nodo));
    if ( !*n ) return 0;
    (*n)->dato = malloc(t);
    if ( !(*n)->dato ){ free(*n); return 0; }

    return 1;
}

void lista_inicializar(Lista* pl)
{
    if ( !pl )
        return;

    *pl = NULL;
}

int lista_prepend(Lista* pl, const void* insertado, size_t tamanyoInsertado)
{
    Nodo    *nuevo,
            *actual;

    if ( !pl || !insertado || !tamanyoInsertado )
        return LISTA_ERR_PARAMS;

    if ( !_asignar(&nuevo, tamanyoInsertado) )
        return LISTA_ERR_LLENA;

    memcpy(nuevo->dato, insertado, tamanyoInsertado);
    nuevo->tamanyoDato = tamanyoInsertado;

    actual = *pl;

    while ( actual && actual->anterior )
        actual = actual->anterior;

    nuevo->anterior = NULL;
    nuevo->siguiente = actual;

    if ( actual ) actual->anterior = nuevo;

    *pl = nuevo;

    return LISTA_EXITO;
}

/* Version berreta (no se si funciona)
int lista_insertarOrdenado(Lista* pl, const void* insertado, size_t tamanyoInsertado, LISTA_CMP cmp)
{
    Nodo* nuevo;
    Nodo* referenciaInsercion;

    if ( !pl || !insertado || !tamanyoInsertado || !cmp )
        return LISTA_ERR_PARAMS;

    if ( !_asignar(&nuevo, tamanyoInsertado) )
        return LISTA_ERR_LLENA;

    memcpy(nuevo->dato, insertado, tamanyoInsertado);
    nuevo->tamanyoDato = tamanyoInsertado;

    referenciaInsercion = NULL;

    while ( *pl && (*pl)->anterior )
        *pl = (*pl)->anterior; Lo hago así porque me interesa que posteriores ejecuciones de esta primitiva no tengan que volver al inicio. 

    while ( *pl && cmp(insertado, (*pl)->dato) >= 0 ) El mayor o igual a cero es porque me interesa que los antes insertados queden más al comienzo.
    {
        referenciaInsercion = *pl;
        pl = &(*pl)->siguiente;
    }

    nuevo->siguiente = *pl;
    nuevo->anterior = referenciaInsercion;
    if ( *pl ) (*pl)->anterior = nuevo;
    if ( referenciaInsercion ) referenciaInsercion->siguiente = nuevo;

    return LISTA_EXITO;
}
*/

/* Versión PRO */
int lista_insertarOrdenado(Lista* pl, const void* insertado, size_t tamanyoInsertado, LISTA_CMP cmp) 
{ 
    Nodo    *actual,
            *nuevo;

    if ( !pl || !insertado || !tamanyoInsertado || !cmp )
        return LISTA_ERR_PARAMS;

    actual = *pl;

    if( !actual )
        return lista_prepend(pl, insertado, tamanyoInsertado); /* Reutilizar primitiva de insercion al inicio */
    
    if ( !_asignar(&nuevo, tamanyoInsertado) )
        return LISTA_ERR_LLENA;

    memcpy(nuevo->dato, insertado, tamanyoInsertado);
    nuevo->tamanyoDato = tamanyoInsertado;

    while( actual->siguiente && cmp(insertado, actual->dato) >= 0 )
        actual = actual->siguiente;
 
    while( actual->anterior && cmp(insertado, actual->dato) < 0 )
        actual = actual->anterior;

    if( cmp(actual->dato, insertado) > 0 ) /* Si el nodo actual es estrictamente mayor, se inserta antes. */
    { 
        nuevo->siguiente = actual;
        nuevo->anterior = actual->anterior;
 
        if( actual->anterior )
            actual->anterior->siguiente = nuevo;
 
        actual->anterior = nuevo;
    } 
    else /* En cambio, si es menor o igual, se inserta después, respetando el orden de llegada. */
    { 
        nuevo->anterior = actual;
        nuevo->siguiente = actual->siguiente;
  
        if ( actual->siguiente ) 
            actual->siguiente->anterior = nuevo;
 
        actual->siguiente = nuevo;
    } 
 
    *pl = nuevo;

    return LISTA_EXITO; 
}

/* La idea es que posiciona el puntero en la primera aparición de una clave, en una lista ordenada por tal clave. */
int lista_primeraAparicionOrdenado(Lista* pl, void* clave, size_t tamanyoClave, LISTA_CMP cmp)
{
    /* int comparacion; */
    Nodo* resultante; /* Uso esta variable auxiliar porque no quiero que se modifique el puntero si la clave no se encuentra. */

    if ( !pl || !clave || !tamanyoClave || !cmp )
        return LISTA_ERR_PARAMS;

    if ( !*pl )
        return LISTA_ERR_VACIA;
    
    resultante = *pl;
    
    /* Un quilombo en el que me había metido para hacer esta primitiva: */
    /* comparacion = cmp(clave, resultante->dato); En base a donde estoy parado, para donde me voy a ir. */
    /* switch ( comparacion )
    {
        case -1:
            while ( resultante->anterior && cmp(clave, resultante->dato) < 0 )
                resultante = resultante->anterior;
            if ( !resultante->anterior ) return LISTA_ERR_NOEXIST;
            while ( resultante->anterior && cmp(clave, resultante->anterior->dato) == 0 )
                resultante = resultante->anterior;
            break;
        case 1:
            while ( resultante->siguiente && cmp(clave, resultante->dato) > 0 )
                resultante = resultante->siguiente;
            if ( !resultante->siguiente ) return LISTA_ERR_NOEXIST;
            while ( resultante->siguiente && cmp(clave, resultante->siguiente->dato) == 0 )
                resultante = resultante->siguiente;
            break;
        case 0:
            while ( resultante->anterior && cmp(clave, resultante->anterior->dato) == 0 )
                resultante = resultante->anterior;
            break;
    } */

    /* Verdaderamente era más sencillo: si me da menor o igual me voy para la izquierda, sino, para la derecha. */

    if ( cmp(clave, resultante->dato) > 0 )
    {
        while ( resultante->siguiente && cmp(clave, resultante->dato) > 0 )
            resultante = resultante->siguiente;
    }
    else
    {
        while ( resultante->anterior && cmp(clave, resultante->anterior->dato) <= 0 )
            resultante = resultante->anterior;
    }

    if ( cmp(clave, resultante->dato) != 0 )
        return LISTA_ERR_NOEXIST;

    *pl = resultante;

    memcpy(clave, resultante->dato, MIN(tamanyoClave, resultante->tamanyoDato));

    return LISTA_EXITO;
}

int lista_sacarActual(Lista* pl, void* extraido, size_t tamanyoExtraido)
{
    Nodo* eliminado;

    if ( !pl || !extraido || !tamanyoExtraido )
        return LISTA_ERR_PARAMS;

    eliminado = *pl;
    if ( !eliminado )
        return LISTA_ERR_VACIA;

    if ( eliminado->anterior ) eliminado->anterior->siguiente = eliminado->siguiente;
    if ( eliminado->siguiente ) eliminado->siguiente->anterior = eliminado->anterior;

    *pl = eliminado->siguiente ? eliminado->siguiente : eliminado->anterior; /* Si el actual tiene un siguiente, se va la lista al siguiente, sino, va al anterior. */

    memcpy(extraido, eliminado->dato, MIN(tamanyoExtraido, eliminado->tamanyoDato));

    free(eliminado->dato);
    free(eliminado);

    return LISTA_EXITO;
}

int lista_sacarPrimero(Lista* pl, void* extraido, size_t tamanyoExtraido)
{
    Nodo* actual;

    if ( !pl || !extraido || !tamanyoExtraido )
        return LISTA_ERR_PARAMS;

    actual = *pl;

    if ( !actual )
        return LISTA_ERR_VACIA;

    while ( actual->anterior )
        actual = actual->anterior;

    if ( actual->siguiente ) actual->siguiente->anterior = NULL;

    memcpy(extraido, actual->dato, MIN(tamanyoExtraido, actual->tamanyoDato));

    *pl = actual->siguiente ? actual->siguiente : actual->anterior;

    free(actual->dato);
    free(actual);

    return LISTA_EXITO;
}

int lista_verActual(const Lista* pl, void* consultado, size_t tamanyoConsultado)
{
    if ( !pl || !consultado || !tamanyoConsultado )
        return LISTA_ERR_PARAMS;

    if ( !*pl )
        return LISTA_ERR_VACIA;

    memcpy(consultado, (*pl)->dato, MIN(tamanyoConsultado, (*pl)->tamanyoDato));

    return LISTA_EXITO;
}

int lista_isEmpty(const Lista* pl)
{
    if ( !pl )
        return 1;

    return *pl == NULL;
}

void lista_destruir(Lista* pl)
{
    Nodo* eliminado;

    if ( !pl )
        return;

    if ( !*pl )
        return;

    while ( (*pl)->anterior )
    {
        eliminado = (*pl)->anterior;
        (*pl)->anterior = eliminado->anterior;

        free(eliminado->dato);
        free(eliminado);
    }

    while ( (*pl)->siguiente )
    {
        eliminado = (*pl)->siguiente;
        (*pl)->siguiente = eliminado->siguiente;

        free(eliminado->dato);
        free(eliminado);
    }

    free((*pl)->dato);
    free(*pl);

    *pl = NULL;
}