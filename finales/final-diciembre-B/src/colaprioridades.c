#include <colaprioridades.h>
#include <stdlib.h>

int colap_inicializar(ColaP* cola, size_t cantidadPrioridades)
{
    size_t i;

    if ( !cola || !cantidadPrioridades )
    {
        return COLAP_ERR_ARGS;
    }

    cola->listas = malloc( cantidadPrioridades * sizeof(Lista*) );
    if ( !(cola->listas) )
    {
        return COLAP_ERR_MEM;
    }
    cola->cantidadPrioridades = cantidadPrioridades;

    for ( i = 0 ; i < cantidadPrioridades ; i++ )
    {
        lista_inicializar(&cola->listas[i]);
    }

    return COLAP_EXITO;
}

int colap_encolar(ColaP* cola, const void* encolado, size_t tamanyoEncolado, size_t prioridad)
{
    if ( !cola || !encolado || !tamanyoEncolado || prioridad >= cola->cantidadPrioridades )
    {
        return COLAP_ERR_ARGS;
    }

    if ( lista_push_back(&cola->listas[prioridad], encolado, tamanyoEncolado) != LISTA_EXITO )
    {
        return COLAP_ERR_LISTA;
    }

    return COLAP_EXITO;
}

int colap_desencolar(ColaP* cola, void* desencolado, size_t tamanyoDesencolado)
{
    size_t i = 0;

    if ( !cola || !desencolado || !tamanyoDesencolado )
    {
        return COLAP_ERR_ARGS;
    }

    while ( i < cola->cantidadPrioridades &&
           lista_pop_front(&cola->listas[i], desencolado, tamanyoDesencolado) != LISTA_EXITO )
    {
        i++;
    }

    if ( i >= cola->cantidadPrioridades )
    {
        return COLAP_ERR_VACIA;
    }

    return COLAP_EXITO;
}

int colap_borrar(ColaP* cola, void* borrado, size_t tamanyoBorrado, COLAP_CMP cmp)
{
    size_t i = 0;

    if ( !cola || !borrado || !tamanyoBorrado || !cmp )
    {
        return COLAP_ERR_ARGS;
    }

    while ( i < cola->cantidadPrioridades
           && lista_borrar(&cola->listas[i], borrado, tamanyoBorrado, cmp) != LISTA_EXITO )
    {
        i++;
    }

    if ( i == cola->cantidadPrioridades )
    {
        return COLAP_ERR_NOEXIST;
    }

    return COLAP_EXITO;
}

int colap_cambiarPrioridad(ColaP* cola, void* cambiado, size_t tamanyoCambiado, size_t nuevaPrioridad, COLAP_CMP cmp, COLAP_ACT act, void* ctxAct)
{
    if ( !cola || !cambiado || !tamanyoCambiado || !cmp || nuevaPrioridad >= cola->cantidadPrioridades )
    {
        return COLAP_ERR_ARGS;
    }

    if ( colap_borrar(cola, cambiado, tamanyoCambiado, cmp) != COLAP_EXITO )
    {
        return COLAP_ERR_NOEXIST;
    }

    act(cambiado, ctxAct);

    if ( lista_push_back(&cola->listas[nuevaPrioridad], cambiado, tamanyoCambiado) != LISTA_EXITO )
    {
        return COLAP_ERR_LISTA;
    }

    return COLAP_EXITO;
}

void colap_destruir(ColaP* cola)
{
    size_t i;

    if ( !cola )
    {
        return;
    }

    for ( i = 0 ; i < cola->cantidadPrioridades ; i++ )
    {
        lista_destruir(&cola->listas[i]);
        cola->listas[i] = NULL;
    }

    free(cola->listas);
}
