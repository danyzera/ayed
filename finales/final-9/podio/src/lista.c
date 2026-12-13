#include <lista.h>
#include <nodo_simple.h>
#include <stdlib.h>
#include <string.h>

#define MIN(n,m)((n)<(m)?(n):(m))

/**
* Las primitivas principales de esta biblioteca:
* - lista_insertarRankeado: la que se usa en el podio; la que se usa en deportes en general. Los participantes empatados CONSUMEN puestos.
*                           Es decir, en un podio de 3: [1000, 500, 500, 500, 500, 500, 500, 500, 500, 500, 500, 100] es un estado invalido, siendo los valores las claves.
                            Lo dicho sería porque 1000 tiene rango 1, todos los 500 tienen rango 2, pero el 100 tiene rango 12, porque todos los 500 empatados consumen puestos.
* - lista_insertarDenseRankeado: no se usa en el podio, y encima es mas sencilla. La idea es que el puesto del siguiente siempre es puestoDelActual + 1.
*/

void lista_inicializar(Lista* lista)
{
    if ( !lista )
    {
        return;
    }

    *lista = NULL;
}

void lista_destruir(Lista* lista)
{
    if ( !lista )
    {
        return;
    }

    if ( !*lista )
    {
        return;
    }

    lista_destruir(&(*lista)->siguiente);

    free((*lista)->dato);
    free(*lista);

    *lista = NULL;
}

/**
* En insertarRankeado lo importante para distinguir si entra o no es la cantidad de nodos que sean estrictamente mejores.
* Ademas, si la cantidad de nodos supera el maximo, pero el insertado es igual a algun valor ya cargado, se va a poder insertar
*/

/* Elimina los nodos que tienen puestosPodio —o más— nodos estrictamente mejores. */
static void recortarPodio(Lista* lista, size_t puestosPodio, LISTA_CMP cmp)
{
    size_t  nodosAntes = 0,
            mejoresQueActual = 0;
    void    *datoAnterior = NULL;

    while ( *lista )
    {
        if ( datoAnterior && cmp(datoAnterior, (*lista)->dato) != 0 )
        {
            mejoresQueActual = nodosAntes;
        }

        if ( mejoresQueActual >= puestosPodio )
        {
            lista_destruir(lista);
            return;
        }

        datoAnterior = (*lista)->dato;
        lista = &(*lista)->siguiente;
        nodosAntes++;
    }
}

int lista_insertarRankeado(Lista* lista, const void* insertado, size_t tamanyoInsertado, size_t puestosPodio, LISTA_CMP cmp)
{
    NodoSimple  *nuevo;
    size_t      mejoresQueInsertado = 0;
    int         comparacion;
    Lista       *posicion;

    if ( !lista || !insertado || !tamanyoInsertado || !puestosPodio || !cmp )
    {
        return LISTA_ERR_ARGS;
    }

    posicion = lista;

    while ( *posicion && ( comparacion = cmp(insertado, (*posicion)->dato) ) >= 0 )
    {
        if ( comparacion > 0 )
        {
            mejoresQueInsertado++;
        }
        posicion = &(*posicion)->siguiente;
    }

    if ( mejoresQueInsertado >= puestosPodio )
    {
        return LISTA_EXITO;
    }

    if ( !nodo_simple_fabricar(&nuevo, insertado, tamanyoInsertado) )
    {
        return LISTA_ERR_MEM;
    }

    nuevo->siguiente = *posicion;
    *posicion = nuevo;

    recortarPodio(lista, puestosPodio, cmp);

    return LISTA_EXITO;
}

static void recortarPodioDenso(Lista* lista, size_t puestosPodio, LISTA_CMP cmp)
{
    size_t  cantidadGruposMejorQueActual = 0;
    void    *ultimoDato = NULL;

    while ( *lista )
    {
        if ( ultimoDato && cmp(ultimoDato, (*lista)->dato) != 0 )
        {
            cantidadGruposMejorQueActual++;
        }

        if ( cantidadGruposMejorQueActual >= puestosPodio )
        {
            lista_destruir(lista);
            return;
        }

        ultimoDato = (*lista)->dato;
        lista = &(*lista)->siguiente;
    }
}

int lista_insertarDenseRankeado(Lista* lista, const void* insertado, size_t tamanyoInsertado, size_t puestosPodio, LISTA_CMP cmp)
{
    NodoSimple  *nuevo;
    size_t      cantidadGruposMejorQueInsertado = 0;
    int         comparacion;
    void        *ultimoDato = NULL;
    Lista       *posicion;

    if ( !lista || !insertado || !tamanyoInsertado || !puestosPodio || !cmp )
    {
        return LISTA_ERR_ARGS;
    }

    posicion = lista;

    while ( *posicion && ( comparacion = cmp(insertado, (*posicion)->dato) ) >= 0 )
    {
        /* Si el grupo actual es mejor que el del insertado, y es la primera observacion, o cambia el grupo: */
        /* Se contabiliza como un grupo mejor. */
        if ( comparacion > 0 
            && ( !ultimoDato || cmp(ultimoDato, (*posicion)->dato) != 0 ) )
        {
            cantidadGruposMejorQueInsertado++;
        }

        ultimoDato = (*posicion)->dato;
        posicion = &(*posicion)->siguiente;
    }

    if ( cantidadGruposMejorQueInsertado >= puestosPodio )
    {
        return LISTA_EXITO;
    }

    if ( !nodo_simple_fabricar(&nuevo, insertado, tamanyoInsertado) )
    {
        return LISTA_ERR_MEM;
    }

    nuevo->siguiente = *posicion;
    *posicion = nuevo;

    recortarPodioDenso(lista, puestosPodio, cmp);

    return LISTA_EXITO;
}

void lista_recorrer(const Lista* lista, LISTA_ACCION act, void* ctxAct)
{
    if ( !lista || !act || !ctxAct )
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

    while ( *lista && cmp(eliminado, (*lista)->dato) != 0 )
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