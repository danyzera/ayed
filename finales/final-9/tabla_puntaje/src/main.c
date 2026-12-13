/**
* En la consigna se pide que el tamaño de la tabla se lea del archivo;
* Sinceramente, me parece más didáctico y programático que se pase por parámetro.
*/

#include <ctype.h>
#include <tabla_puntajes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CLAVE_LOTE      "-l"
#define CLAVE_SALIDA    "-o"
#define CLAVE_TAM_TABLA "-t"
#define MAX_LINEA 64

static int parsear(Puntaje* parseado, char* fuente);

int main(int argc, char** argv)
{
    int         i;
    unsigned    tamanyo;
    char        *ruta,
                *rutaSalida,
                *fin;
    FILE        *lote,
                *salida;
    Puntaje     leido;
    char        buffer[MAX_LINEA];
    Tabla       puestos;

    ruta = NULL;
    rutaSalida = NULL;
    tamanyo = 0;

    for ( i = 1 ; i < argc ; i++ )
    {
        if ( strcmp( *( argv + i ), CLAVE_LOTE ) == 0 
            && i + 1 < argc )
        {
            ruta = *( argv + ++i );
        }
        else if ( strcmp( *( argv + i ), CLAVE_SALIDA ) == 0 
            && i + 1 < argc )
        {
            rutaSalida = *( argv + ++i );
        }
        else if ( strcmp( *( argv + i ), CLAVE_TAM_TABLA ) == 0 
            && i + 1 < argc )
        {
            tamanyo = (unsigned) strtoul(*( argv + ++i ), &fin, 10);
        }
        else
        {
            fprintf(stderr, "Uso: ./programa -l <ruta_lote> -o <ruta_salida> -t <tamanyo_tabla>\n");
            exit(1);
        }
    }

    if ( !ruta || !rutaSalida || !tamanyo )
    {
        fprintf(stderr, "Uso: ./programa -l <ruta_lote> -o <ruta_salida> -t <tamanyo_tabla>\n");
        exit(1);
    }

    lote = fopen(ruta, "rt");
    if ( !lote )
    {
        fprintf(stderr, "Error con el archivo.\n");
        exit(1);
    }

    tabla_puntaje_crear(&puestos, tamanyo);

    while ( fgets(buffer, sizeof(buffer), lote) )
    {
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if ( !parsear(&leido, buffer) )
        {
            fclose(lote);
            fprintf(stderr, "Error al interpretar el archivo.\n");
            exit(1);
        }

        if ( tabla_puntaje_agregar(&puestos, &leido) != TABLA_EXITO )
        {
            tabla_puntaje_vaciar(&puestos);
            fclose(lote);
            fprintf(stderr, "Error al agregar registro a la tabla.\n");
            exit(1);
        }
    }

    tabla_puntaje_imprimir(&puestos, stdout);

    salida = fopen(rutaSalida, "wt");
    if ( !salida )
    {
        tabla_puntaje_vaciar(&puestos);
        fclose(lote);    
    }

    tabla_puntaje_imprimir(&puestos, salida);

    fclose(salida);
    tabla_puntaje_vaciar(&puestos);
    fclose(lote);

    return 0;
}

static int parsear(Puntaje* parseado, char* fuente)
{
    char    *actual,
            *reemplazar,
            *fin;
    char    recordar;

    if ( !parseado || !fuente )
    {
        return 0;
    }

    actual = fuente;
    if ( !*actual )
    {
        return 0;
    }

    /* Avanzar hasta la primer letra */
    while ( *actual && !isalpha(*actual) )
    {
        actual++;
    }

    /* Si no hay primer letra, error */
    if ( !*actual )
    {
        return 0;
    }

    /* Avanzar hasta el fin de las letras */
    reemplazar = actual;
    while ( *reemplazar && isalpha(*reemplazar) )
    {
        reemplazar++;
    }

    if ( !*reemplazar )
    {
        return 0;
    }

    recordar = *reemplazar;
    *reemplazar = '\0';

    strncpy(parseado->iniciales, actual, sizeof(parseado->iniciales) - 1);
    parseado->iniciales[sizeof(parseado->iniciales) - 1] = '\0';

    *reemplazar = recordar;

    actual = reemplazar;
    while ( *actual && !isdigit(*actual) )
    {
        actual++;
    }

    if ( !*actual )
    {
        return 0;
    }

    parseado->puntaje = (unsigned) strtoul(actual, &fin, 10);

    return 1;
}