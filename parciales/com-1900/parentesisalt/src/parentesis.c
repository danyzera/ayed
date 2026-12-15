#include <stdlib.h>
#include "../headers/pila.h"
#include "../headers/parentesis.h"

int parentesis_evaluarBalance(const char *expresion)
{
    Pila balanceOrdenado;
    char evaluado, extraido;
    unsigned i;

    pila_crear( &balanceOrdenado );

    i = 0;
    while ( ( evaluado = *( expresion + i ) ) )
    {
        if ( ES_BALANCEABLE( evaluado ) )
        {
            if ( ES_APERTURA( evaluado ) )
            {
                if ( pila_push( &balanceOrdenado, &evaluado, sizeof(evaluado) ) != TODO_OK )
                {
                    pila_destruir( &balanceOrdenado );
                    return 0;
                }
            }
            else
            {
                if ( pila_pop( &balanceOrdenado, &extraido, sizeof(extraido) ) != TODO_OK )
                {
                    pila_destruir( &balanceOrdenado );
                    return 0;
                }
                if ( !ES_CIERRE_CORRESPONDIENTE( extraido, evaluado ) )
                {
                    pila_destruir( &balanceOrdenado );
                    return 0;
                }
            }
        }
        i++;
    }

    if ( !pila_esVacia( &balanceOrdenado ) )
    {
        pila_destruir( &balanceOrdenado );
        return 0;
    }

    pila_destruir( &balanceOrdenado );
    return 1;
}