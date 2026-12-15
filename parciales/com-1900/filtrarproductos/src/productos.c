#include <productos.h>
#include <stdio.h>
#include <lista.h>
#include <string.h>
#include <stdlib.h>
#include <fecha.h>

#define MAX_BUFFER  1024
#define DELIMITADOR ';'

typedef struct
{
    float precioBase;
    Fecha fechaLimite;
} CriterioFiltro;

void _productos_mostrar(void *a)
{
    Producto mostrado;

    mostrado = *(Producto *)a;

    printf("%-10s %-25s %-4u %02u/%02u/%04u %-.2f\n",
            mostrado.codigo,
            mostrado.descripcion,
            mostrado.stock,
            mostrado.ultimaActualizacion.dia,
            mostrado.ultimaActualizacion.mes,
            mostrado.ultimaActualizacion.anio,
            mostrado.precio);
}

int _productos_comparar(const void *a, const void *b)
{
    Producto compararUno, compararDos;

    compararUno = *(const Producto *)a;
    compararDos = *(const Producto *)b;

    return strcmp(compararUno.codigo, compararDos.codigo);
}

/* Asumiendo que tienen codigos iguales */
void _productos_condensar(void *ref, const void *mergeado)
{
    Producto *referencia, *paraMergear;

    referencia = (Producto *)ref;
    paraMergear = (Producto *)mergeado;

    referencia->stock += paraMergear->stock;
    if (    fecha_comparar(
                paraMergear->ultimaActualizacion,
                referencia->ultimaActualizacion
            ) > 0 )
    {
        referencia->ultimaActualizacion.anio = paraMergear->ultimaActualizacion.anio;
        referencia->ultimaActualizacion.mes = paraMergear->ultimaActualizacion.mes;
        referencia->ultimaActualizacion.dia = paraMergear->ultimaActualizacion.dia;
        referencia->precio = paraMergear->precio;
        strcpy(referencia->descripcion, paraMergear->descripcion);
    }
}

int _productos_cumpleFiltro(const void *dato, const void *contexto)
{
    const Producto *producto;
    const CriterioFiltro *criterio;

    producto = (const Producto *)dato;
    criterio = (const CriterioFiltro *)contexto;

    return producto->precio > criterio->precioBase
        && fecha_esAnterior(producto->ultimaActualizacion, criterio->fechaLimite);
}

void cursor_avanzar(char **cursor, const char delimitador)
{
    while ( **cursor && **cursor != delimitador ) (*cursor)++;
    **cursor = '\0';
}

void _productos_interpretarLinea(Producto *leido, char *inicioRegistro)
{
    char *cursor, *fin;

    cursor = inicioRegistro;

    cursor_avanzar(&cursor, DELIMITADOR);
    strcpy(leido->codigo, inicioRegistro);
    inicioRegistro = ++cursor;
    cursor_avanzar(&cursor, DELIMITADOR);
    strcpy(leido->descripcion, inicioRegistro);
    inicioRegistro = ++cursor;
    cursor_avanzar(&cursor, DELIMITADOR);
    leido->stock = (unsigned) strtoul(inicioRegistro, &fin, 10);
    inicioRegistro = ++cursor;
    cursor_avanzar(&cursor, DELIMITADOR);
    leido->ultimaActualizacion.dia = (short unsigned) strtoul(inicioRegistro, &fin, 10);
    inicioRegistro = ++cursor;
    cursor_avanzar(&cursor, DELIMITADOR);
    leido->ultimaActualizacion.mes = (short unsigned) strtoul(inicioRegistro, &fin, 10);
    inicioRegistro = ++cursor;
    cursor_avanzar(&cursor, DELIMITADOR);
    leido->ultimaActualizacion.anio = (short unsigned) strtoul(inicioRegistro, &fin, 10);
    inicioRegistro = ++cursor;
    cursor_avanzar(&cursor, DELIMITADOR);
    leido->precio = (float) ( strtod( inicioRegistro, &fin ) );
}

int _productos_llenarDesdeStream(Productos *lote, FILE *stream)
{
    char bufferRegistro[MAX_BUFFER];
    Producto leido;
    size_t saltoDeLinea;
    int resultado;

    rewind(stream);
    while ( fgets(bufferRegistro, sizeof(bufferRegistro), stream) )
    {
        saltoDeLinea = strcspn(bufferRegistro, "\r\n");
        *( bufferRegistro + saltoDeLinea ) = '\0';
        _productos_interpretarLinea(&leido, bufferRegistro);
        if ( ( resultado = lista_insertarOrdenado(lote, &leido, sizeof(leido), _productos_comparar) ) != LISTA_EXITO ) return PRODUCTOS_ERR_LISTA;
    }

    return PRODUCTOS_EXITO;
}

int productos_inicializar(Productos *lote)
{
    if ( !lote ) return PRODUCTOS_ERR_PARAMS;

    lista_crear(lote);

    return PRODUCTOS_EXITO;
}

int productos_cargar(Productos *lote, const char *archivoLote)
{
    FILE *stream;
    int resultado;

    if ( !lote || !archivoLote ) return PRODUCTOS_ERR_PARAMS;

    stream = fopen(archivoLote, "r");
    if ( !stream ) return PRODUCTOS_ERR_ARCH;

    if ( ( resultado = _productos_llenarDesdeStream(lote,stream) ) != PRODUCTOS_EXITO )
    {
        fclose(stream);
        return resultado;
    }

    fclose(stream);

    return PRODUCTOS_EXITO;
}

int productos_mostrar(Productos *lote)
{
    if ( !lote ) return PRODUCTOS_ERR_PARAMS;

    printf("\n\n");

    lista_map(lote, _productos_mostrar);

    printf("\n\n");

    return PRODUCTOS_EXITO;
}

int productos_optimizar(Productos *lote)
{
    if ( !lote ) return PRODUCTOS_ERR_PARAMS;

    lista_condensarDuplicados(lote, _productos_comparar, _productos_condensar);
    /* lista_condensarDuplicadosListaOrdenada(lote, _productos_comparar, _productos_condensar);*/

    return PRODUCTOS_EXITO;
}

int productos_filtrar(const Productos *lote, Productos *filtrados, float precioBase, Fecha fechaLimite)
{
    CriterioFiltro ctxFiltro;

    if ( !lote || !filtrados || precioBase < 0 || !fecha_esValidaMinimal(fechaLimite) ) return PRODUCTOS_ERR_PARAMS;

    ctxFiltro.precioBase = precioBase;
    ctxFiltro.fechaLimite = fechaLimite;

    lista_destruir(filtrados);

    lista_filtrarEn(lote, filtrados,_productos_cumpleFiltro,&ctxFiltro);

    return PRODUCTOS_EXITO;
}

void _productos_persistirEnStream(Productos *lote, FILE *stream)
{
    Producto registrado;

    while ( lista_sacarPrimero(lote, &registrado, sizeof(registrado)) == LISTA_EXITO )
    {
        fprintf(stream,
                "%s%c%s%c%u%c%u%c%u%c%u%c%.2f\n",
                registrado.codigo,
                DELIMITADOR,
                registrado.descripcion,
                DELIMITADOR,
                registrado.stock,
                DELIMITADOR,
                registrado.ultimaActualizacion.dia,
                DELIMITADOR,
                registrado.ultimaActualizacion.mes,
                DELIMITADOR,
                registrado.ultimaActualizacion.anio,
                DELIMITADOR,
                registrado.precio
            );
    }
}

int productos_persistir(Productos *lote, const char *ficheroResultado)
{
    FILE *resultado;

    if ( !lote || !ficheroResultado ) return PRODUCTOS_ERR_PARAMS;

    resultado = fopen(ficheroResultado, "w");
    if ( !resultado ) return PRODUCTOS_ERR_ARCH;

    _productos_persistirEnStream(lote, resultado);

    fclose( resultado );

    return PRODUCTOS_EXITO;
}

int productos_terminar(Productos *lote)
{
    if ( !lote ) return PRODUCTOS_ERR_PARAMS;

    lista_destruir(lote);

    return PRODUCTOS_EXITO;
}