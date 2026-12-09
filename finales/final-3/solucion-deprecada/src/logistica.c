#include <lista.h>
#include <logistica.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SEPARADOR_PARAMETROS    ","

#define MAX_BUFFER      256

static int compararDestinos(const void* x, const void* y)
{
    const Paquete   *uno,
                    *dos;

    uno = (const Paquete*) x;
    dos = (const Paquete*) y;

    return ( uno->destino > dos->destino ) - ( uno->destino < dos->destino );
}

static int compararPaquetes(const void* x, const void* y)
{
    const Paquete   *uno,
                    *dos;
    int comparacion;

    uno = (const Paquete*) x;
    dos = (const Paquete*) y;

    /* Primero compara por el destino, es el atributo principal del agrupamiento. */
    comparacion = ( uno->destino > dos->destino ) - ( uno->destino < dos->destino );
    if ( comparacion != 0 )
        return comparacion;
    /* Después, por el carácter de urgencia. */
    /* Asumo que el tipo unicamente puede ser 'U' o 'N'. */
    return ( uno->tipo < dos->tipo ) - ( uno->tipo > dos->tipo );
    /* Si sigue siendo igual, decidirá el orden de llegada. */
}

void logistica_manejarError(int codigoError)
{
    printf("\n\nError en el procesamiento: ");
    switch ( codigoError )
    {
        case LOGISTICA_ERR_ARCH: printf("Archivos.\n\n"); break;
        case LOGISTICA_ERR_PARAMS: printf("Parametros.\n\n"); break;
        case LOGISTICA_ERR_PARSE: printf("Interpretacion de texto.\n\n"); break;
        case LOGISTICA_ERR_LISTA: printf("Lista de operaciones.\n\n"); break;
        case LOGISTICA_ERR_MEM: printf("Memoria.\n\n"); break;
    }
}

/* Toma una cadena que contiene los tres campos de un paquete, separados por el delimitador, y genera la estructura en memoria. */
static int leerIngreso(Paquete* nuevo, char* datosPaquete, unsigned short d)
{
    char* campo;
    char* fin;

    if ( !nuevo || !datosPaquete )
        return LOGISTICA_ERR_PARSE;

    /* Codigo del paquete nuevo */
    campo = strtok(datosPaquete, LOGISTICA_DELIMITADOR_TOKEN);
    if ( !campo )
        return LOGISTICA_ERR_PARSE;
    if ( strlen(campo) >= sizeof(nuevo->codigo) )
        return LOGISTICA_ERR_PARSE;
    strcpy(nuevo->codigo, campo);

    /* Destino del paquete nuevo */
    campo = strtok(NULL, LOGISTICA_DELIMITADOR_TOKEN);
    if ( !campo )
        return LOGISTICA_ERR_PARSE;
    nuevo->destino = (unsigned) strtoul(campo, &fin, 10);
    if ( fin == campo || *fin != '\0' )
        return LOGISTICA_ERR_PARSE;
    if ( nuevo->destino < 1 || nuevo->destino > d )
        return LOGISTICA_ERR_PARSE;

    /* Tipo del paquete nuevo */
    campo = strtok(NULL, LOGISTICA_DELIMITADOR_TOKEN);
    if ( !campo )
        return LOGISTICA_ERR_PARSE;
    nuevo->tipo = *campo;
    if ( nuevo->tipo != 'U' && nuevo->tipo != 'N' )
        return LOGISTICA_ERR_PARSE;

    return LOGISTICA_EXITO;
}

static void escribirPendiente(Paquete* escrito, FILE* pendientes)
{
    fprintf(pendientes,
            LOGISTICA_FMT_INGRESO,
            "ING",
            LOGISTICA_DELIMITADOR,
            escrito->codigo,
            LOGISTICA_DELIMITADOR,
            escrito->destino,
            LOGISTICA_DELIMITADOR,
            escrito->tipo);
}

static void escribirPendientes(Lista* ops, FILE* pendientes)
{
    Paquete actual;

    while ( lista_sacarPrimero(ops, &actual, sizeof(actual)) == LISTA_EXITO )
        escribirPendiente(&actual, pendientes);
}

static void escribirIncompleto(unsigned destino, FILE* ineficientes, unsigned short k, unsigned short despachados)
{
    fprintf(ineficientes,
            LOGISTICA_FMT_INCOMPLETO,
            "DES",
            LOGISTICA_DELIMITADOR,
            destino,
            LOGISTICA_DELIMITADOR,
            "INCOMPLETO",
            LOGISTICA_DELIMITADOR,
            k,
            LOGISTICA_DELIMITADOR,
            despachados);
}

static void escribirVacio(unsigned destino, FILE* ineficientes)
{
    fprintf(ineficientes,
            LOGISTICA_FMT_VACIO,
            "DES",
            LOGISTICA_DELIMITADOR,
            destino,
            LOGISTICA_DELIMITADOR,
            "VACIO");
}

/* Para manejar un despacho necesito la cadena que tiene el destino, la Lista de los ingresos actuales, */
static int manejarDespacho(char* datosDespacho, Lista* ops, int* arregloInformeResultado, FILE* ineficientes, unsigned short k, unsigned short d)
{
    Paquete     enlistado;
    unsigned    destino,
                cantidadPaquetesCargados;
    char*       fin;

    destino = (unsigned) strtoul(datosDespacho, &fin, 10);
    if ( fin == datosDespacho || *fin != '\0' )
        return LOGISTICA_ERR_PARSE;
    
    /* Muevo el nodo al que apunta mí Lista hacia la primera aparición de un paquete que tenga como destino a 'destino' (sin sacarlo de la lista). */
    enlistado.destino = destino;
    if ( destino > d || destino < 1 
        || lista_primeraAparicionOrdenado(ops, &enlistado, sizeof(enlistado), compararDestinos) != LISTA_EXITO )
    {
        escribirVacio(destino, ineficientes);
        return LOGISTICA_EXITO;
    }

    /* A partir de ese nodo, saco hasta k, pero verificando antes que sea la clave que corresponde. */
    cantidadPaquetesCargados = 0;
    while ( cantidadPaquetesCargados < k
            && lista_sacarActual(ops, &enlistado, sizeof(enlistado)) == LISTA_EXITO ) /* La primer extracción de la lista se hace de una, porque ya me aseguré antes que por lo menos hay una aparición. */
    {
        cantidadPaquetesCargados++; /* Incremento el numero de paquetes que ya cargué. */
        ( *( arregloInformeResultado + destino - 1 ) )++; /* Y también se cuenta para el informe final. */
        if ( cantidadPaquetesCargados < k 
            && ( lista_verActual(ops, &enlistado, sizeof(enlistado)) != LISTA_EXITO
                || enlistado.destino != destino ) )
        {
            escribirIncompleto(destino, ineficientes, k, cantidadPaquetesCargados);
            return LOGISTICA_EXITO;
        }
    }

    /*  
    Básicamente extraigo la primer aparición. Luego de eso, en cada ciclo, incremento la carga del camión y evalúo:
    - Si todavia falta completar el camión...
    - Y además falla el ver actual (ya no hay más ingresos después del que fue extraído)
    - O por otro lado, sí hay ingresos, pero dejan de ser para el mismo destino:
    Se trata de un despacho ineficiente. En caso de no ser un despacho ineficiente, simplemente se van a quitar los ingresos que correspondan de la lista.
    */
    
    return LOGISTICA_EXITO;
}

/* Una vez abiertos los streams e inicializada la lista, delega las distintas operaciones según corresponda. */
static int logistica_procesarEntrada(int* arregloInformeResultado, Lista* ops, FILE* operaciones, FILE* ineficientes, FILE* pendientes, unsigned short k, unsigned short d)
{
    Paquete nuevo;
    char    buffer[MAX_BUFFER]; /* ¿Qué tan bien está declarar un máximo arbitrario para el buffer? Siempre lo hice así, pero nunca lo cuestioné */
    char    *delimitador,
            *tipoOperacion,
            *datosRegistro;
    int     pasajeResultado;

    if ( !ops || !operaciones || !ineficientes || !pendientes || k < 1 || d < 1 )
        return LOGISTICA_ERR_PARAMS;

    /* Como antes se ejecutó obtenerParametrosDespacho, el archivo estará leyéndose desde la segunda línea. */
    while ( fgets(buffer, sizeof(buffer), operaciones) )
    {
        buffer[strcspn(buffer, "\r\n")] = '\0';

        /* Parto la cadena en Tipo de operación y Datos del paquete. */
        delimitador = strchr(buffer, LOGISTICA_DELIMITADOR);
        if ( !delimitador )
            return LOGISTICA_ERR_PARSE;
        *delimitador = '\0';
        tipoOperacion = buffer;
        datosRegistro = delimitador + 1;

        /* En base al tipo de operación es lo que se debe llevar a cabo a continuación. */
        if ( strcmp(tipoOperacion, LOGISTICA_CLAVE_INGRESO) == 0 ) /* Si es un ingreso, se parsea lo restante, y se inserta ordenadamente en la lista. */
        {
            if ( ( pasajeResultado = leerIngreso(&nuevo, datosRegistro, d) ) != LOGISTICA_EXITO )
                return pasajeResultado;
            if ( lista_insertarOrdenado(ops, &nuevo, sizeof(nuevo), compararPaquetes) != LISTA_EXITO )
                return LOGISTICA_ERR_LISTA;
        }
        else if ( strcmp(tipoOperacion, LOGISTICA_CLAVE_DESPACHO) == 0 ) /* Si es un despacho, se maneja el mismo. */
        {
            if ( ( pasajeResultado = manejarDespacho(datosRegistro, ops, arregloInformeResultado, ineficientes, k, d) ) != LOGISTICA_EXITO )
                return pasajeResultado;
        }
        else return LOGISTICA_ERR_PARSE;
    }

    if ( !lista_isEmpty(ops) )
        escribirPendientes(ops, pendientes);

    return LOGISTICA_EXITO;
}

static int logistica_obtenerParametrosDespacho(unsigned short* k, unsigned short* d, FILE* operaciones)
{
    char    buffer[MAX_BUFFER];
    char*   parametro;
    char*   fin;

    if ( !k || !d || !operaciones )
        return LOGISTICA_ERR_PARAMS;

    /* Obtiene la primer línea del archivo de operaciones, que tiene los dos parámetros separados por coma */
    if ( !fgets(buffer, sizeof(buffer), operaciones) )
        return LOGISTICA_ERR_ARCH;

    buffer[strcspn(buffer, "\r\n")] = '\0';

    parametro = strtok(buffer, SEPARADOR_PARAMETROS);
    if ( !parametro )
        return LOGISTICA_ERR_PARSE;

    *k = (unsigned short) strtoul(parametro, &fin, 10);
    if ( fin == parametro || *fin != '\0' )
        return LOGISTICA_ERR_PARSE;

    parametro = strtok(NULL, SEPARADOR_PARAMETROS);
    if ( !parametro )
        return LOGISTICA_ERR_PARSE;

    *d = (unsigned short) strtoul(parametro, &fin, 10);
    if ( fin == parametro || *fin != '\0' )
        return LOGISTICA_ERR_PARSE;

    return LOGISTICA_EXITO;
}

/* Abre los archivos en los modos correspondientes, y pasa los streams abiertos. Luego los cierra. */
int logistica_procesarOperaciones(const char* rutaOperaciones, const char* rutaIneficientes, const char* rutaPendientes)
{
    Lista           ops;
    FILE            *operaciones,
                    *ineficientes,
                    *pendientes;
    int             pasajeResultado;
    unsigned short  k,
                    d;  /* Adopto estos nombres solo para ir en congruencia con la consigna. */
    int*            despachosPorDestino,
                    i;

    if ( !rutaOperaciones || !rutaIneficientes || !rutaPendientes )
        return LOGISTICA_ERR_PARAMS;

    operaciones = fopen(rutaOperaciones, "r");
    if ( !operaciones )
        return LOGISTICA_ERR_ARCH;

    ineficientes = fopen(rutaIneficientes, "w");
    if ( !ineficientes )
    {
        fclose(operaciones);
        return LOGISTICA_ERR_ARCH;
    }

    pendientes = fopen(rutaPendientes, "w");
    if ( !pendientes )
    {
        fclose(ineficientes);
        fclose(operaciones);
        return LOGISTICA_ERR_ARCH;
    }

    pasajeResultado = logistica_obtenerParametrosDespacho(&k, &d, operaciones);
    if ( pasajeResultado != LOGISTICA_EXITO )
    {
        fclose(pendientes);
        fclose(ineficientes);
        fclose(operaciones);
        return pasajeResultado;
    }

    /* Una vez que conozco d, puedo saber cuantos destinos debo incluir en el informe final. */

    despachosPorDestino = malloc(d * sizeof(int)); /* Arreglo dinámico de 'd' enteros. */
    if ( !despachosPorDestino )
    {
        fclose(pendientes);
        fclose(ineficientes);
        fclose(operaciones);
        return LOGISTICA_ERR_MEM;
    }

    memset(despachosPorDestino, 0, d * sizeof(int)); /* Es un vector de contadores */

    /* Opte por manejar la creación y destrucción de la lista acá, porque sino agrega muchas líneas de código por destrucción condicional. */
    lista_inicializar(&ops); /* En este curso no contemplamos que falle esta primitiva. */

    pasajeResultado = logistica_procesarEntrada(despachosPorDestino, &ops, operaciones, ineficientes, pendientes, k, d);

    lista_destruir(&ops);

    fclose(pendientes);
    fclose(ineficientes);
    fclose(operaciones);

    printf("\n\nINFORME FINAL\n\n");
    for ( i = 0 ; i < d ; i++ )
        printf("Destino %d: %d paquetes despachados.\n", i + 1, *( despachosPorDestino + i ) );
    printf("\n\n");

    free(despachosPorDestino);

    return pasajeResultado;
}