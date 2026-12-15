#include <lista.h>
#include <stdlib.h>
#include <string.h>

#define MIN(n,m) ((n)<(m)?(n):(m))

/*
Falopeada que nunca banqué, y eso no va a cambiar
#define bool int
#define FALSE 0
#define TRUE 0
*/

void lista_crear(Lista *pl)
{
    *pl = NULL;
}

int lista_buscar(Lista *pl, void *buscado, size_t tamanyoBuscado, Comparador cmp)
{
    while ( *pl && cmp( buscado, (*pl)->dato ) != 0 )
        pl = &(*pl)->siguiente;
    
    if ( !*pl ) return LISTA_ERR_NOEXIST;

    memcpy(buscado, (*pl)->dato, MIN( tamanyoBuscado, (*pl)->tamanyoDato ));

    return LISTA_EXITO;
}

int lista_eliminar(Lista *pl, void *clave, size_t tamanyoClave, Comparador cmp)
{
    Nodo *eliminado;

    while ( *pl && cmp( clave, (*pl)->dato ) != 0 )
        pl = &(*pl)->siguiente;

    if ( !*pl ) return LISTA_ERR_NOEXIST;

    eliminado = *pl;
    *pl = eliminado->siguiente;

    memcpy(clave, eliminado->dato, MIN(tamanyoClave, eliminado->tamanyoDato));

    free( eliminado->dato );
    free( eliminado );

    return LISTA_EXITO;
}

/* ================================================================================ */
/* Primitiva de inserción ordenada y limitada */
/* ================================================================================ */
/* La idea es que, en una unica barrida, inserta un nodo ordenadamente y además barre los nodos que estén de más al final */
/* Lo que tiene de bueno es que, incluso si le pasas una lista que ya de por sí tiene muchos más nodos de los que corresponden, los va a barrer */

/*
int lista_insertarLimitadoOrdenado(Lista *pl, const void *insertado, size_t tamanyoInsertado, size_t maximoNodos,
                                    Comparador cmp)
{
    Nodo    *nuevo,
            *eliminado;
    size_t  contadorNodos;
    bool    empezarEliminado;

    contadorNodos = 0;
    empezarEliminado = FALSE;

    while ( *pl && cmp( insertado, (*pl)->dato ) < 0 )
    {
        if ( empezarEliminado == FALSE && contadorNodos == maximoNodos ) empezarEliminado = TRUE;
        if ( empezarEliminado == TRUE )
        {
            eliminado = *pl;
            *pl = eliminado->siguiente;
            
            free(eliminado->dato);
            free(eliminado);
        }
        else pl = &(*pl)->siguiente;
        contadorNodos++;
    }

    if ( empezarEliminado == FALSE )
    {
        nuevo = malloc(sizeof(Nodo));
        if ( !nuevo ) return LISTA_ERR_MEM;
        nuevo->dato = malloc(tamanyoInsertado);
        if ( !nuevo->dato ) { free(nuevo); return LISTA_ERR_MEM; }

        memcpy(nuevo->dato, insertado, tamanyoInsertado);
        nuevo->tamanyoDato = tamanyoInsertado;

        nuevo->siguiente = *pl;
        *pl = nuevo;
    }

    while ( *pl )
    {
        if ( empezarEliminado == FALSE && contadorNodos == maximoNodos ) empezarEliminado = TRUE;
        if ( empezarEliminado == TRUE )
        {
            eliminado = *pl;
            *pl = eliminado->siguiente;

            free(eliminado->dato);
            free(eliminado);
        }
        else pl = &(*pl)->siguiente;
        contadorNodos++;
    }

    return LISTA_EXITO;
}
*/

/* Como en la anterior implementación la realidad es que estamos teniendo el "invariante" de que la lista ya de por sí está ordenada, */
/* Podemos agregar otro invariante y asumir que la lista de por sí tiene un máximo de nodos de maximoNodos */
/* Esto, para simplificar la implementación un poco */

/* Como se puede observar, es una lógica más limpia porque se evita el flag, delegando la lógica a las estructuras de control de flujo */

int lista_insertarLimitadoOrdenado(Lista *pl, const void *insertado, size_t tamanyoInsertado, size_t maximoNodos,
                                    Comparador cmp)
{
    Nodo    *eliminado,
            *nuevo;
    size_t  contadorNodos;

    contadorNodos = 0;

    while ( *pl && contadorNodos < maximoNodos && cmp( insertado, (*pl)->dato ) <= 0 )
    {
        pl = &(*pl)->siguiente;
        contadorNodos++;
    }

    if ( contadorNodos >= maximoNodos )
        return LISTA_ERR_INSERT;

    nuevo = malloc(sizeof(Nodo));
    if ( !nuevo ) return LISTA_ERR_MEM;
    nuevo->dato = malloc(tamanyoInsertado);
    if ( !nuevo->dato ) { free(nuevo); return LISTA_ERR_MEM; }
    
    memcpy(nuevo->dato, insertado, tamanyoInsertado);
    nuevo->tamanyoDato = tamanyoInsertado;

    nuevo->siguiente = *pl;
    *pl = nuevo;

    pl = &nuevo->siguiente;
    contadorNodos++;

    while ( *pl && contadorNodos < maximoNodos )
    {
        pl = &(*pl)->siguiente;
        contadorNodos++;
    }

    while ( *pl )
    {
        eliminado = *pl;
        *pl = eliminado->siguiente;
        free(eliminado->dato);
        free(eliminado);
    }

    return LISTA_EXITO;
}

int lista_sacarPrimero(Lista *pl, void *extraido, size_t tamanyoExtraido)
{
    Nodo *eliminado;

    if ( !*pl ) return LISTA_ERR_NOEXIST;

    eliminado = *pl;
    *pl = eliminado->siguiente;

    memcpy(extraido, eliminado->dato, MIN(tamanyoExtraido, eliminado->tamanyoDato));

    free(eliminado->dato);
    free(eliminado);

    return LISTA_EXITO;
}

void lista_destruir(Lista *pl)
{
    Nodo *eliminado;

    while ( *pl )
    {
        eliminado = *pl;
        *pl = eliminado->siguiente;
        free(eliminado->dato);
        free(eliminado);
    }
}