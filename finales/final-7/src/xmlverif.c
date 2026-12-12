#include <pila.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <xmlverif.h>

#define CARACTER_NULO sizeof(char)
#define NUEVA_LINEA '\n'

#define APERTURA        0
#define CERRADURA       1
#define INVALIDO        -1

/* Toma una cadena de etiqueta ya validada, y decide si es APERTURA o CERRADURA */
static int cerraduraOApertura(XmlTag evaluada)
{
    if ( !evaluada )
    {
        return 0;
    }

    if ( strstr(evaluada, XML_TAG_INICIO_CERRADURA) != NULL )
    {
        return CERRADURA;
    }
    else if ( strstr(evaluada, XML_TAG_APERTURA) != NULL )
    {
        return APERTURA;
    }
    else return INVALIDO;
}

/* El archivo debe estar abierto en modo rb */
int xml_obtenerDesdeArchivo(Xml* destino, FILE* fuente)
{
    size_t bytesALeer;

    if ( !destino || !fuente )
    {
        return XML_ERR_ARGS;
    }

    fseek(fuente, 0, SEEK_END);
    if ( ( bytesALeer = ftell(fuente) ) == 0 )
    {
        return XML_ERR_ARCH;
    }

    *destino = malloc( ( bytesALeer + CARACTER_NULO ) * sizeof(**destino) );
    if ( !*destino )
    {
        return XML_ERR_MEM;
    }

    fseek(fuente, 0, SEEK_SET);

    if ( fread(*destino, 1, bytesALeer, fuente) != bytesALeer )
    {
        free(*destino);
        *destino = NULL;
        return XML_ERR_ARCH;
    }

    *( *destino + bytesALeer ) = '\0';

    return XML_EXITO;
}

void xml_mostrar(const Xml* xml)
{
    if ( !xml || !*xml )
    {
        return;
    }

    printf("%s\n", (*xml));
}

/* Es fundamental que esta funcion devuelva una etiqueta valida, que tomo la convencion de que como minimo significa algo entre <...> */
/* El cursor, al finalizar esta funcion, quedara inmediatamente despues de la etiqueta leida en caso de que se haya leido exitosamente, */
/* Caso contrario, el cursor se vuelve nulo */
static int obtenerSiguienteEtiqueta(XmlTag* obtenida, char** cursor)
{
    char    *actual,
            *inicioEtiqueta,
            *finEtiqueta;
    char    recordarCaracter;
    /* La cadena es el principio desde donde se esta leyendo actualmente. */
    /* El caso limite es que ese principio sea literalmente un ETIQUETA_APERTURA */
    if ( !obtenida || !cursor || !*cursor )
    {
        return 0;
    }

    actual = *cursor;
    /* Si no se encuentra el caracter de apertura, no hay mas etiquetas */
    actual = strchr(*cursor, XML_TAG_APERTURA[0]);
    if ( !actual )
    {
        *cursor = NULL;
        return 0;
    }
    inicioEtiqueta = actual;
    /* Siempre voy a poder avanzar legalmente una posicion si se encontro el caracter */
    /* Pero tengo que considerar el caso en el que el siguiente es el caracter nulo */
    actual++;
    if ( !*actual )
    {
        *cursor = NULL;
        return 0;
    }

    /* Si no se encuentra el caracter de cerradura luego del de apertura, no hay mas etiquetas (validas) */
    finEtiqueta = strchr(actual, XML_TAG_CERRADURA[0]);
    if ( !finEtiqueta )
    {
        *cursor = NULL;
        return 0;
    }
    if ( finEtiqueta == inicioEtiqueta + sizeof(char) )
    {
        *cursor = NULL;
        return 0; /* Si no hay nada... */
    }
    finEtiqueta++;

    /* Falta copiar a la etiqueta en si el contenido, desde actual: <, hasta finEtiqueta - 1: > */

    if ( finEtiqueta - inicioEtiqueta + CARACTER_NULO > sizeof(*obtenida) ) /* La cantidad de bytes que tengo que leer */
    {
        *cursor = NULL;
        return 0;
    }

    recordarCaracter = *finEtiqueta;
    *finEtiqueta = '\0';

    strcpy(*obtenida, inicioEtiqueta);

    *finEtiqueta = recordarCaracter;

    *cursor = finEtiqueta;


    return 1;
}

/* Toma la convencion de que si o si el archivo empieza por su version, sino, va a fallar */
static int ignorarVersion(char** cursor)
{
    char* finLineaVersion;

    finLineaVersion = strchr(*cursor, NUEVA_LINEA);
    if ( !finLineaVersion )
    {
        return 0;
    }
    finLineaVersion++;
    if ( !*finLineaVersion )
    {
        return 0;
    }

    *cursor = finLineaVersion;

    return 1;
}

/* La logica importante */
/* Pero ahora es mas sencillo porque tengo todo el XML en una cadena */
/* No retorna codigos de error porque es esencialmente un metodo booleano */
int xml_esValido(Xml* xml)
{
    Pila    etiquetas;
    XmlTag  leida,
            ultimaApilada;
    char*   actual;
    int     retorno;

    if ( !xml )
    {
        return 0;
    }

    pila_inicializar(&etiquetas);

    actual = *xml;

    if ( !ignorarVersion(&actual) ) /* Avanza el puntero actual hasta el primer caracter despues del primer \n */
    {
        pila_destruir(&etiquetas);
        return 0;
    }

    /* A partir de este punto, tomo la convencion de que es un XML valido, y lo unico que verifico es si en efecto todas las etiquetas que aparecen estan balanceadas */
    while ( obtenerSiguienteEtiqueta(&leida, &actual) )
    {
        if ( ( retorno = cerraduraOApertura(leida) ) == INVALIDO )
        {
            pila_destruir(&etiquetas);
            return 0;
        }

        else if ( retorno == CERRADURA )
        {
            if ( pila_peek(&etiquetas, &ultimaApilada, sizeof(ultimaApilada)) == PILA_EXITO
                    && strcmp(leida + strlen(XML_TAG_INICIO_CERRADURA), ultimaApilada + strlen(XML_TAG_APERTURA) ) == 0 )
            {
                pila_pop(&etiquetas, &ultimaApilada, sizeof(ultimaApilada)); /* No se contempla el fallo, porque se cubrio con la llamada previa a peek */
            }
            else
            {
                pila_destruir(&etiquetas);
                return 0;
            }
        }

        else
        {
            if ( pila_push(&etiquetas, &leida, sizeof(leida)) != PILA_EXITO )
            {
                pila_destruir(&etiquetas);
                return 0;
            }
        }
    }

    retorno = pila_esVacia(&etiquetas);

    pila_destruir(&etiquetas);

    return retorno;
}

void xml_destruir(Xml* destruido)
{
    if ( !destruido || !*destruido )
    {
        return;
    }

    free(*destruido);
    *destruido = NULL;
}
