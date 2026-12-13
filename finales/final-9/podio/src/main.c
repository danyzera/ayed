/**
* En la consigna se pide que el tamaño de la tabla se lea del archivo;
* Sinceramente, me parece más didáctico y programático que se pase por parámetro.
*/

#include <ctype.h>
#include <podio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CLAVE_LOTE          "-l"
#define CLAVE_SALIDA        "-o"
#define CLAVE_TAM_TABLA     "-t"
#define CLAVE_MODO_PODIO    "-m"
#define MAX_LINEA           128

static int parsear(Participante* parseado, char* fuente);

int main(int argc, char** argv)
{
    int             i;
    unsigned        tamanyo;
    char            *ruta,
                    *rutaSalida,
                    *fin;
    FILE            *lote,
                    *salida;
    Participante    leido;
    char            buffer[MAX_LINEA];
    Podio           puestos;
    PODIO_MODO      modoPodio;

    ruta = NULL;
    rutaSalida = NULL;
    tamanyo = 0;
    modoPodio = PODIO_INVALID;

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
        else if ( strcmp( *( argv + i ), CLAVE_MODO_PODIO ) == 0 
            && i + 1 < argc )
        {
            modoPodio = (int) strtol(*( argv + ++i ), &fin, 10);
        }
        else
        {
            fprintf(stderr, "Uso: ./programa -l <ruta_lote> -o <ruta_salida> -t <tamanyo_podio> -m <0 o 1 (podio denso, rankeado)>\n");
            exit(1);
        }
    }

    if ( !ruta || !rutaSalida || !tamanyo || ( modoPodio != PODIO_DENSO && modoPodio != PODIO_RANK) )
    {
        fprintf(stderr, "Uso: ./programa -l <ruta_lote> -o <ruta_salida> -t <tamanyo_podio> -m <0 o 1 (podio denso, rankeado)>\n");
        exit(1);
    }

    lote = fopen(ruta, "rt");
    if ( !lote )
    {
        fprintf(stderr, "Error con el archivo.\n");
        exit(1);
    }

    podio_crear(&puestos, tamanyo, modoPodio);

    while ( fgets(buffer, sizeof(buffer), lote) )
    {
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if ( !parsear(&leido, buffer) )
        {
            fclose(lote);
            fprintf(stderr, "Error al interpretar el archivo.\n");
            exit(1);
        }

        if ( podio_agregar(&puestos, &leido) != PODIO_EXITO )
        {
            podio_vaciar(&puestos);
            fclose(lote);
            fprintf(stderr, "Error al agregar registro al podio.\n");
            exit(1);
        }
    }

    podio_imprimir(&puestos, stdout);

    salida = fopen(rutaSalida, "wt");
    if ( !salida )
    {
        podio_vaciar(&puestos);
        fclose(lote);    
    }

    podio_imprimir(&puestos, salida);

    fclose(salida);
    podio_vaciar(&puestos);
    fclose(lote);

    return 0;
}

static int parsear(Participante* parseado, char* fuente)
{
    char    *inicio,
            *separador,
            *numero,
            *fin;

    if ( !parseado || !fuente )
    {
        return 0;
    }

    /* Avanzar hasta la primer letra */
    inicio = fuente;
    while ( *inicio && !isalpha(*inicio) )
    {
        inicio++;
    }

    separador = strchr(inicio, ';');
    if ( !*inicio || !separador )
    {
        return 0;
    }

    *separador = '\0';
    strncpy(parseado->descripcion, inicio, sizeof(parseado->descripcion) - 1);
    parseado->descripcion[sizeof(parseado->descripcion) - 1] = '\0';

    numero = separador + 1;
    while ( *numero && !isdigit(*numero) )
    {
        numero++;
    }

    parseado->puntos = (unsigned) strtoul(numero, &fin, 10);

    return fin != numero;
}