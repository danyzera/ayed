#include <stdlib.h>
#include "../headers/pilaestatica.h"
#include "../headers/parentesis.h"

int parentesis_evaluarBalance(const char *expresion)
{
    tPila balanceOrdenado; // Puede ser dinámica, destruir antes de retornar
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
                if ( !pila_push( &balanceOrdenado, &evaluado, sizeof(evaluado) ) )
                {
                    pila_destruir( &balanceOrdenado );
                    return 0;
                }
            }
            else
            {
                if ( !pila_pop( &balanceOrdenado, &extraido, sizeof(extraido) ) )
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

// Validacion llana, cuenta si coinciden las cantidades de apertura y cerradura unicamente
// Solo a modo de ejemplo, porque en verdad cuando se corrobora balanceo se usa la implementacion anterior
int parentesis_evaluarBalanceAlternativo(const char *expresion)
{
    unsigned i;
    char evaluado;

    unsigned long delimitadoresApertura[3] = {0};
    unsigned long delimitadoresCerradura[3] = {0};

    i = 0;
    while ( ( evaluado = *( expresion + i ) ) )
    {
        switch ( evaluado ){
            case '{':
                delimitadoresApertura[LLAVE]++;
                break;
            case '[':
                delimitadoresApertura[CORCHETE]++;
                break;
            case '(':
                delimitadoresApertura[PARENTESIS]++;
                break;
            case '}':
                delimitadoresCerradura[LLAVE]++;
                break;
            case ']':
                delimitadoresCerradura[CORCHETE]++;
                break;
            case ')':
                delimitadoresCerradura[PARENTESIS]++;
                break;
            default:
                break;
        }
        
        i++;
    }

    i = 0;
    while ( i < 3 && delimitadoresApertura[i] == delimitadoresCerradura[i] )
        i++;

    return i == 3 ? 1 : 0;
}