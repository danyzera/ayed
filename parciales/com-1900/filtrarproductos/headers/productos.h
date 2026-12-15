#ifndef PRODUCTOS_H_INCLUDED
#define PRODUCTOS_H_INCLUDED

/**
 * Biblioteca que únicamente pretende esconderle al usuario el uso de una lista,
 * y además realiza las funciones de archivos. Sus implementaciones interactúan con el TDA lista,
 * sin ir más lejos, 'Productos' es un alias de 'Lista'
 */

#include <fecha.h>
#include <lista.h>

#define PRODUCTOS_EXITO         0
#define PRODUCTOS_ERR_PARAMS    1
#define PRODUCTOS_ERR_ARCH      2
#define PRODUCTOS_ERR_LISTA     3

#define MAX_CODIGO              8
#define MAX_DESCRIPCION         20

typedef struct 
{
    char        codigo[MAX_CODIGO+1],
                descripcion[MAX_DESCRIPCION+1];
    unsigned    stock;
    Fecha       ultimaActualizacion;
    float       precio;
} Producto;

typedef Lista Productos;

int productos_inicializar(Productos *lote);
int productos_cargar(Productos *lote, const char *archivoLote);
int productos_mostrar(Productos *lote);
int productos_optimizar(Productos *lote);
int productos_filtrar(const Productos *lote, Productos *filtrados, float precioBase, Fecha fechaLimite);
int productos_persistir(Productos *lote, const char *ficheroResultado);
int productos_terminar(Productos *lote);

#endif