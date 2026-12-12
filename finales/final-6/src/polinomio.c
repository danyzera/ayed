#include <lista.h>
#include <polinomio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINEA       32

static int compararTerminos(const void* x, const void* y)
{
    const Termino   *a,
                    *b;
    int resultado;

    a = (const Termino*) x;
    b = (const Termino*) y;

    resultado = ( a->variable > b->variable ) - ( a->variable < b->variable );
    if ( resultado != 0 )
    {
        return resultado;
    }

    return ( a->potencia < b->potencia ) - ( a->potencia > b->potencia );
}

static void acumularTerminos(void* acum, const void* agg)
{
    ((Termino*)acum)->coeficiente += ((const Termino*)agg)->coeficiente;
}

static int interpretarTermino(Termino* interpretado, char* linea)
{
    char    *actual,
            *fin;

    actual = linea;

    if ( !*actual )
    {
        return 0;
    }

    interpretado->variable = *actual;

    actual = strchr(actual, '(');
    if ( !actual )
    {
        return 0;
    }
    actual++;
    if ( !*actual )
    {
        return 0;
    }

    interpretado->potencia = (int) strtol(actual, &fin, 10);
    if ( *fin != ')' )
    {
        return 0;
    }

    actual = fin + 1;
    if ( *actual != '(' )
    {
        return 0;
    }
    actual++;
    if ( !*actual )
    {
        return 0;
    }

    interpretado->coeficiente = (int) strtol(actual, &fin, 10);
    if ( *fin != ')' )
    {
        return 0;
    }

    return 1;
}

static void escribirTerminoResultado(const Termino* termino, FILE* salida)
{
    fprintf(salida,
            "%c(%d)(%d)\n",
            termino->variable,
            termino->potencia,
            termino->coeficiente);
}

void pol_manejarError(int codigo)
{
    switch( codigo )
    {
        case POL_ERR_ARCH: fprintf(stderr, "Error en los archivos de los polinomios o del resultado.\n"); break;
        case POL_ERR_LISTA: fprintf(stderr, "Error en la lista simplemente enlazada.\n"); break;
        case POL_ERR_ARGS: fprintf(stderr, "Error en el pasaje de argumentos.\n"); break;
    }
}

int pol_calcularYEscribirSalida(const char* rutaSalida, const char* rutaP1, const char* rutaP2)
{
    FILE    *p1,
            *p2,
            *salida;
    Lista   resultado;
    char    linea[MAX_LINEA];
    Termino termino;

    if ( !rutaSalida || !rutaP1 || !rutaP2 )
    {
        return POL_ERR_ARGS;
    }

    salida = fopen(rutaSalida, "wt");
    if ( !salida )
    {
        return POL_ERR_ARCH;
    }

    p1 = fopen(rutaP1, "rt");
    if ( !p1 )
    {
        fclose(salida);
        return POL_ERR_ARCH;
    }

    p2 = fopen(rutaP2, "rt");
    if ( !p2 )
    {
        fclose(p1);
        fclose(salida);
        return POL_ERR_ARCH;
    }

    lista_inicializar(&resultado);

    while ( fgets(linea, sizeof(linea), p1) )
    {
        linea[strcspn(linea, "\r\n")] = '\0';
        if ( !interpretarTermino(&termino, linea)
            || lista_insertarOrdenadoMergeDuplicados(&resultado, &termino, sizeof(termino), compararTerminos, acumularTerminos) 
                != LISTA_EXITO )
        {
            lista_destruir(&resultado);
            return POL_ERR_LISTA;
        }
    }

    fclose(p1);

    while ( fgets(linea, sizeof(linea), p2) )
    {
        linea[strcspn(linea, "\r\n")] = '\0';
        if ( !interpretarTermino(&termino, linea)
            || lista_insertarOrdenadoMergeDuplicados(&resultado, &termino, sizeof(termino), compararTerminos, acumularTerminos) 
                != LISTA_EXITO )
        {
            lista_destruir(&resultado);
            return POL_ERR_LISTA;
        }
    }

    fclose(p2);

    printf("RESULTADO:\n");
    printf("=========\n\n");

    while ( lista_sacarPrimero(&resultado, &termino, sizeof(termino)) == LISTA_EXITO )
    {
        if ( termino.coeficiente != 0 )
        {
            escribirTerminoResultado(&termino, salida);
            escribirTerminoResultado(&termino, stdout);
        }
    }

    printf("\n\n");

    lista_destruir(&resultado);
    fclose(salida);

    return POL_EXITO;
}