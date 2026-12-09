#include <archivos.h>
#include <cola-prioridades.h>
#include <logistica.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER      256

int logistica_manejarSalida(int codigo)
{
    switch ( codigo )
    {
        case LOGISTICA_EXITO:   printf("Exito en las operaciones de logistica.\n"); break;
        case LOGISTICA_ERR_ARCH: archivos_error("Error en los archivos.\n"); break;
        case LOGISTICA_ERR_ARGS: archivos_error("Error en el pasaje de argumentos.\n"); break;
        case LOGISTICA_ERR_COLA: archivos_error("Error en la cola de prioridades.\n"); break;
        case LOGISTICA_ERR_PARSE: archivos_error("Error en la interpretacion del texto.\n"); break;
        case LOGISTICA_ERR_MEM: archivos_error("Error en la asignacion de memoria.\n"); break;
        default: printf("Estado desconocido.\n"); break;
    }

    return codigo;
}

static int leerIngreso(Paquete* nuevo, char* datosPaquete, unsigned short d)
{
    char    *campo,
            *fin;

    if ( !nuevo || !datosPaquete )
    {
        return LOGISTICA_ERR_PARSE;
    }

    /* Codigo del paquete nuevo */
    campo = strtok(datosPaquete, LOGISTICA_DELIMITADOR_TOKEN);
    if ( !campo )
    {
        return LOGISTICA_ERR_PARSE;
    }
    if ( strlen(campo) >= sizeof(nuevo->codigo) )
    {
        return LOGISTICA_ERR_PARSE;
    }
    strcpy(nuevo->codigo, campo);

    /* Destino del paquete nuevo */
    campo = strtok(NULL, LOGISTICA_DELIMITADOR_TOKEN);
    if ( !campo )
    {
        return LOGISTICA_ERR_PARSE;
    }
    nuevo->destino = (unsigned) strtoul(campo, &fin, 10);
    if ( fin == campo || *fin != '\0' )
    {
        return LOGISTICA_ERR_PARSE;
    }
    if ( nuevo->destino < 1 || nuevo->destino > d )
    {
        return LOGISTICA_ERR_PARSE;
    }

    /* Tipo del paquete nuevo */
    campo = strtok(NULL, LOGISTICA_DELIMITADOR_TOKEN);
    if ( !campo )
    {
        return LOGISTICA_ERR_PARSE;
    }
    nuevo->tipo = *campo;
    if ( nuevo->tipo != 'U' && nuevo->tipo != 'N' )
    {
        return LOGISTICA_ERR_PARSE;
    }

    return LOGISTICA_EXITO;
}

static void escribirPendiente(Paquete* escrito, FILE* pendientes)
{
    fprintf(pendientes,
            LOGISTICA_FMT_INGRESO,
            LOGISTICA_CLAVE_INGRESO,
            LOGISTICA_DELIMITADOR,
            escrito->codigo,
            LOGISTICA_DELIMITADOR,
            escrito->destino,
            LOGISTICA_DELIMITADOR,
            escrito->tipo);
}

static void escribirPendientes(ColaPrioridades* ingresos, unsigned short cantidadColas, FILE* pendientes)
{
    Paquete         actual;
    unsigned short  i;

    for ( i = 0 ; i < cantidadColas ; i++ )
    {
        while ( colaPrioridades_desencolar(&ingresos[i], &actual, sizeof(actual)) == COLAP_EXITO )
        {
            escribirPendiente(&actual, pendientes);
        }
    }
}

static void escribirIncompleto(unsigned destino, FILE* ineficientes, unsigned short k, unsigned short despachados)
{
    fprintf(ineficientes,
            LOGISTICA_FMT_INCOMPLETO,
            LOGISTICA_CLAVE_DESPACHO,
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
            LOGISTICA_CLAVE_DESPACHO,
            LOGISTICA_DELIMITADOR,
            destino,
            LOGISTICA_DELIMITADOR,
            "VACIO");
}

static void liberarVectorColas(ColaPrioridades** vector, unsigned short cantidadColas)
{
    unsigned short i;

    for ( i = 0 ; i < cantidadColas ; i++ )
    {
        colaPrioridades_destruir(&(*vector)[i]);
    }

    free(*vector);

    *vector = NULL;
}

static int inicializarVectorColas(ColaPrioridades** vector, unsigned short cantidadColas, unsigned char cantidadPrioridades)
{
    unsigned short  i,
                    j;

    *vector = malloc(cantidadColas * sizeof(ColaPrioridades)); /* A partir de acá, 'ingresosEnMemoria' tiene una estrecha relación con 'd', que permite acceder directamente a los paquetes de un destino concreto. */
    if ( !*vector )
    {
        return LOGISTICA_ERR_MEM;
    }

    for ( i = 0 ; i < cantidadColas ; i++ )
    {
        if ( colaPrioridades_inicializar(&(*vector)[i], cantidadPrioridades) != COLAP_EXITO )
        {
            for ( j = 0 ; j < i ; j++ )
            {
                colaPrioridades_destruir(&(*vector)[j]);
            }

            free(*vector);
            *vector = NULL;

            return LOGISTICA_ERR_COLA;
        }
    }

    return LOGISTICA_EXITO;
}

static int manejarDespacho(char* datosDespacho, ColaPrioridades* ingresos, int* informeFinal, FILE* ineficientes, unsigned short k, unsigned short d)
{
    Paquete     actual;
    unsigned    destino,
                cantidadPaquetesCargados;
    char*       fin;

    destino = (unsigned) strtoul(datosDespacho, &fin, 10);
    if ( fin == datosDespacho || *fin != '\0' )
    {
        return LOGISTICA_ERR_PARSE;
    }
    
    if ( destino < 1 || destino > d 
        || colaPrioridades_peek(&ingresos[destino - 1], &actual, sizeof(actual)) != COLAP_EXITO )
    {
        escribirVacio(destino, ineficientes);
        return LOGISTICA_EXITO;
    }

    cantidadPaquetesCargados = 0;
    while ( cantidadPaquetesCargados < k 
            && colaPrioridades_desencolar(&ingresos[destino - 1], &actual, sizeof(actual)) == COLAP_EXITO )
    {
        cantidadPaquetesCargados++;
        informeFinal[destino - 1]++;
        if ( cantidadPaquetesCargados < k 
            && colaPrioridades_peek(&ingresos[destino - 1], &actual, sizeof(actual)) != COLAP_EXITO )
        {
            escribirIncompleto(destino, ineficientes, k, cantidadPaquetesCargados);
            return LOGISTICA_EXITO;
        }
    }
    
    return LOGISTICA_EXITO;
}

static int logistica_procesarEntrada(int* informeFinal, FILE* operaciones, FILE* ineficientes, FILE* pendientes, unsigned short k, unsigned short d)
{
    ColaPrioridades*    ingresos;
    Paquete             leido;
    char                buffer[MAX_BUFFER],
                        *delimitador,
                        *tipoOperacion,
                        *datosRegistro;
    int                 respuesta;
    unsigned char       prioridadAsociada;

    if ( !operaciones || !ineficientes || !pendientes || !k || !d )
    {
        return LOGISTICA_ERR_ARGS;
    }

    if ( ( respuesta = inicializarVectorColas(&ingresos, d, 2) ) != LOGISTICA_EXITO ) /* Hace malloc y crea colas, hay que liberarlo todo. */
    {
        return respuesta;
    }

    while ( fgets(buffer, sizeof(buffer), operaciones) )
    {
        buffer[strcspn(buffer, "\r\n")] = '\0';

        delimitador = strchr(buffer, LOGISTICA_DELIMITADOR);
        if ( !delimitador )
        {
            liberarVectorColas(&ingresos, d);
            return LOGISTICA_ERR_PARSE;
        }
        *delimitador = '\0';
        tipoOperacion = buffer;
        datosRegistro = delimitador + 1;

        if ( strcmp(tipoOperacion, LOGISTICA_CLAVE_INGRESO) == 0 )
        {
            if ( ( respuesta = leerIngreso(&leido, datosRegistro, d) ) != LOGISTICA_EXITO )
            {
                liberarVectorColas(&ingresos, d);
                return respuesta;
            }
            prioridadAsociada = leido.tipo == 'U' ? 0 : 1;
            if ( colaPrioridades_encolar(&ingresos[leido.destino - 1], &leido, sizeof(leido), prioridadAsociada) != COLAP_EXITO )
            {
                liberarVectorColas(&ingresos, d);
                return LOGISTICA_ERR_COLA;
            }
        }
        else if ( strcmp(tipoOperacion, LOGISTICA_CLAVE_DESPACHO) == 0 )
        {
            if ( ( respuesta = manejarDespacho(datosRegistro, ingresos, informeFinal, ineficientes, k, d) ) != LOGISTICA_EXITO )
            {
                liberarVectorColas(&ingresos, d);
                return respuesta;
            }
        }
        else
        {
            liberarVectorColas(&ingresos, d);
            return LOGISTICA_ERR_PARSE;
        }
    }

    escribirPendientes(ingresos, d, pendientes);
    liberarVectorColas(&ingresos, d);

    return LOGISTICA_EXITO;
}

static int logistica_obtenerParametrosDespacho(unsigned short* k, unsigned short* d, FILE* operaciones)
{
    char    buffer[MAX_BUFFER],
            *parametro,
            *fin;

    if ( !k || !d || !operaciones )
    {
        return LOGISTICA_ERR_ARGS;
    }

    if ( !fgets(buffer, sizeof(buffer), operaciones) )
    {
        return LOGISTICA_ERR_ARCH;
    }

    buffer[strcspn(buffer, "\r\n")] = '\0';

    parametro = strtok(buffer, LOGISTICA_SEPARADOR_PARAMETROS);
    if ( !parametro )
    {
        return LOGISTICA_ERR_PARSE;
    }

    *k = (unsigned short) strtoul(parametro, &fin, 10);
    if ( fin == parametro || *fin != '\0' )
    {
        return LOGISTICA_ERR_PARSE;
    }

    parametro = strtok(NULL, LOGISTICA_SEPARADOR_PARAMETROS);
    if ( !parametro )
    {
        return LOGISTICA_ERR_PARSE;
    }

    *d = (unsigned short) strtoul(parametro, &fin, 10);
    if ( fin == parametro || *fin != '\0' )
    {
        return LOGISTICA_ERR_PARSE;
    }

    return LOGISTICA_EXITO;
}

int logistica_procesarOperaciones(const char* rutaOperaciones, const char* rutaIneficientes, const char* rutaPendientes)
{
    FILE            *operaciones,
                    *ineficientes,
                    *pendientes;
    unsigned short  k,
                    d,
                    i;
    int             respuesta,
                    *informeFinal;

    if ( !rutaOperaciones || !rutaIneficientes || !rutaPendientes)
        return LOGISTICA_ERR_ARGS;

    if ( archivos_abrir(&operaciones, rutaOperaciones, "r") != ARCHIVOS_EXITO )
    {
        return LOGISTICA_ERR_ARCH;
    }

    if ( archivos_abrir(&ineficientes, rutaIneficientes, "w") != ARCHIVOS_EXITO )
    {
        archivos_cerrar(1, operaciones);
        return LOGISTICA_ERR_ARCH;
    }

    if ( archivos_abrir(&pendientes, rutaPendientes, "w") != ARCHIVOS_EXITO )
    {
        archivos_cerrar(2, ineficientes, operaciones);
        return LOGISTICA_ERR_ARCH;
    }

    respuesta = logistica_obtenerParametrosDespacho(&k, &d, operaciones);
    if ( respuesta != LOGISTICA_EXITO )
    {
        archivos_cerrar(3, pendientes, ineficientes, operaciones);
        return respuesta;
    }

    informeFinal = calloc(d, sizeof(int));
    if ( !informeFinal )
    {
        archivos_cerrar(3, pendientes, ineficientes, operaciones);
        return LOGISTICA_ERR_MEM;
    }

    respuesta = logistica_procesarEntrada(informeFinal, operaciones, ineficientes, pendientes, k, d);

    archivos_cerrar(3, pendientes, ineficientes, operaciones);

    if ( respuesta == LOGISTICA_EXITO )
    {
        printf("\n\nINFORME FINAL\n\n");
        for ( i = 0 ; i < d ; i++ )
            printf("Destino %u: %d paquetes despachados.\n", i + 1, *( informeFinal + i ) );
        printf("\n\n");
    }

    free(informeFinal);
    return respuesta;
}