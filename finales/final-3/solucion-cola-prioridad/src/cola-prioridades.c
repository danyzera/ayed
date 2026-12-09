#include <cola.h>
#include <cola-prioridades.h>
#include <stdlib.h>

int colaPrioridades_inicializar(ColaPrioridades* cola, unsigned char numeroPrioridades)
{
    unsigned char i;

    if ( !cola || !numeroPrioridades )
    {
        return COLAP_ARGS;
    }

    cola->colas = malloc(numeroPrioridades * sizeof(Cola));
    if ( !cola->colas )
    {
        return COLAP_LLENA;
    }

    for ( i = 0 ; i < numeroPrioridades ; i++ )
    {
        cola_inicializar(&cola->colas[i]);
    }

    cola->cantidadPrioridades = numeroPrioridades;

    return COLAP_EXITO;
}

/* prioridad: [0;cola->cantidadPrioridades-1], se toma la convención de que 0 es la más prioritaria. */
int colaPrioridades_encolar(ColaPrioridades* cola, const void* encolado, size_t tamanyoEncolado, unsigned char prioridad)
{
    if ( !cola || !encolado || !tamanyoEncolado || prioridad > cola->cantidadPrioridades - 1 )
    {
        return COLAP_ARGS; /* La mínima prioridad es 0, pero se sabe por el tipado. La máxima es cantidadPrioridades - 1 */
    }
    
    if ( cola_encolar(&cola->colas[prioridad], encolado, tamanyoEncolado) != COLA_EXITO )
    {
        return COLAP_ERR_COLA;
    }
    
    return COLAP_EXITO;
}
/* Es tan sencilla por el lujo de poder reutilizar la primitiva de cola. */
/* Básicamente encola el dato en la cola de prioridad 'prioridad'. */

int colaPrioridades_desencolar(ColaPrioridades* cola, void* desencolado, size_t tamanyoDesencolado)
{
    unsigned char i;

    if ( !cola || !desencolado || !tamanyoDesencolado )
    {
        return COLAP_ARGS;
    }

    for ( i = 0 ; i < cola->cantidadPrioridades ; i++ )
    {
        if ( cola_desencolar(&cola->colas[i], desencolado, tamanyoDesencolado) == COLA_EXITO )
        {
            return COLAP_EXITO;
        }
    }

    return COLAP_VACIA;
}

int colaPrioridades_peek(const ColaPrioridades* cola, void* desencolado, size_t tamanyoDesencolado)
{
    unsigned char i;

    if ( !cola || !desencolado || !tamanyoDesencolado )
    {
        return COLAP_ARGS;
    }

    for ( i = 0 ; i < cola->cantidadPrioridades ; i++ )
    {
        if ( cola_verFrente(&cola->colas[i], desencolado, tamanyoDesencolado) == COLA_EXITO )
        {
            return COLAP_EXITO;
        }

    }

    return COLAP_VACIA;
}

void colaPrioridades_destruir(ColaPrioridades* cola)
{
    unsigned char i;

    if ( !cola )
    {
        return;
    }

    for ( i = 0 ; i < cola->cantidadPrioridades ; i++ )
    {
        cola_destruir(&cola->colas[i]);
    }

    cola->cantidadPrioridades = 0;
    free(cola->colas);
    cola->colas = NULL;
}