#include <pedido.h>
#include <cola.h>
#include <arbol.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <infraestructura.h>

int __cmp_entradasIdx(const void *entradaPrimera, const void *entradaSegunda)
{
    const EntradaIdx *a, *b;

    a = (const EntradaIdx *) entradaPrimera;
    b = (const EntradaIdx *) entradaSegunda;

    return strcmp(a->codigoProducto,b->codigoProducto);
}

/* Cola pedido -> cola de lineas de pedido a escribir en el archivo de pedidos realizados */
static void _ped_escribirPedidoRealizado(Cola *pedido, ABB *indice, FILE *productos)
{
    FILE *archivo;
    LineaPedido leido;
    Producto consultado;
    float total;
    EntradaIdx entrada;
    int resultado;

    archivo = fopen(PATH_PEDIDOS_REALIZADOS, "a");
    if (!archivo) return;

    total = 0.0F;
    while (cola_desencolar(pedido, &leido, sizeof(LineaPedido)) == COLA_EXITO)
    {
        strcpy(entrada.codigoProducto, leido.codigoProducto);
        resultado = abb_buscar(indice, &entrada, sizeof(EntradaIdx), __cmp_entradasIdx);

        if ( resultado == ABB_TODO_OK )
        {
            fseek(productos, (entrada.numeroRegistro - 1) * sizeof(Producto), SEEK_SET);
            fread(&consultado, sizeof(Producto), 1, productos);
        }

        if (fprintf(archivo, FMT_ESCRIBIR_RESULTANTE,
                    leido.codigo, leido.codigoProducto, leido.cantidad, resultado == ABB_TODO_OK ? (float) (leido.cantidad) * consultado.precio : 0.0F) < 0)
        {
            perror(PATH_PEDIDOS_REALIZADOS);
            fclose(archivo);
            return;
        }
        
        total += resultado == ABB_TODO_OK ? leido.cantidad * consultado.precio : 0.0F;
    }

    if (fprintf(archivo, "TOTAL A COBRAR: %.2f\n", total) < 0)
    {
        perror(PATH_PEDIDOS_REALIZADOS);
        fclose(archivo);
        return;
    }

    fclose(archivo);
}

static void _ped_escribirPedidoFaltante(Cola *pedido)
{
    FILE *archivo;
    LineaPedido leido;

    archivo = fopen(PATH_PEDIDOS_FALTANTES, "a");
    if (!archivo) return;

    while (cola_desencolar(pedido, &leido, sizeof(LineaPedido)) == COLA_EXITO)
    {
        if (fprintf(archivo, FMT_ESCRIBIR_LINEA,
                    leido.codigo, leido.codigoProducto, leido.cantidad) < 0)
        {
            perror(PATH_PEDIDOS_FALTANTES);
            fclose(archivo);
            return;
        }
    }

    fclose(archivo);
}

/* Vuelca en 'revisadas' lo que quede en 'pedido', de modo que 'revisadas' contenga el pedido completo
   en su orden original, y lo escribe en el archivo de pedidos faltantes */
static void _ped_abortarPedido(Cola *revisadas, Cola *pedido)
{
    LineaPedido restante;

    while (cola_desencolar(pedido, &restante, sizeof(LineaPedido)) == COLA_EXITO)
        cola_encolar(revisadas, &restante, sizeof(LineaPedido));

    _ped_escribirPedidoFaltante(revisadas);
    cola_destruir(revisadas);
}

/* Se delega en esta funcion el hecho de determinar si el pedido se resolvio o no, asi como descontar lo pertinente */
/* Detalle a tener en cuenta en esta funcion: los registros del archivo productos.dat se empiezan a contar desde el 1 */
/* En esencia el tipo Pedido deberia llamarse LineaPedido. */
/* En base a esto, la cola 'pedido' tiene todas las lineas del pedido, completo */
/* La cola 'lineasAtendidas' se ira llenando con las lineas del pedido que se pueden atender */
/* El tipo LineaPedido es solo un typedef sobre pedido porque se me dificulta entender al pedido como un todo */
/* Aseveracion, o precondicion: un pedido no tiene mas de una linea para el mismo producto. */
/* La gracia es que a las funciones que escriben un pedido realizado o faltante, se les envia una cola del pedido completo */
static void _ped_procesarPedido(Cola *pedido, FILE *productos, ABB *indice)
{
    LineaPedido actual;
    EntradaIdx entrada;
    Producto consultado;
    Cola    lineasRevisadas,
            lineasAtendidas;

    cola_inicializar(&lineasRevisadas);

    while (cola_desencolar(pedido, &actual, sizeof(LineaPedido)) == COLA_EXITO)
    {
        cola_encolar(&lineasRevisadas, &actual, sizeof(LineaPedido));

        strcpy(entrada.codigoProducto, actual.codigoProducto);
        if (abb_buscar(indice, &entrada, sizeof(EntradaIdx), __cmp_entradasIdx) != ABB_TODO_OK)
        {
            _ped_abortarPedido(&lineasRevisadas, pedido);
            return;
        }

        fseek(productos, (entrada.numeroRegistro - 1) * sizeof(Producto), SEEK_SET);
        fread(&consultado, sizeof(Producto), 1, productos);

        if (consultado.stock < actual.cantidad)
        {
            _ped_abortarPedido(&lineasRevisadas, pedido);
            return;
        }
    }

    cola_inicializar(&lineasAtendidas);

    while (cola_desencolar(&lineasRevisadas, &actual, sizeof(LineaPedido)) == COLA_EXITO)
    {
        strcpy(entrada.codigoProducto, actual.codigoProducto);
        abb_buscar(indice, &entrada, sizeof(EntradaIdx), __cmp_entradasIdx);

        fseek(productos, (entrada.numeroRegistro - 1) * sizeof(Producto), SEEK_SET);
        fread(&consultado, sizeof(Producto), 1, productos);

        consultado.stock -= actual.cantidad;

        fseek(productos, (entrada.numeroRegistro - 1) * sizeof(Producto), SEEK_SET);
        fwrite(&consultado, sizeof(Producto), 1, productos);

        cola_encolar(&lineasAtendidas, &actual, sizeof(LineaPedido));
    }

    _ped_escribirPedidoRealizado(&lineasAtendidas, indice, productos);
    cola_destruir(&lineasAtendidas);
    cola_destruir(&lineasRevisadas);
}

static void _ped_rec_cargarIndiceEnMemoria(ABB *indiceEnMemoria, FILE *indice, long li, long ls)
{
    long mediana;
    EntradaIdx leido;

    if (li > ls) return;

    mediana = (li + ls) / 2;

    fseek(indice, mediana * sizeof(EntradaIdx), SEEK_SET);
    fread(&leido, sizeof(EntradaIdx), 1, indice);

    abb_insertar(indiceEnMemoria, &leido, sizeof(EntradaIdx), __cmp_entradasIdx);

    _ped_rec_cargarIndiceEnMemoria(indiceEnMemoria, indice, li, mediana - 1);
    _ped_rec_cargarIndiceEnMemoria(indiceEnMemoria, indice, mediana + 1, ls);
}

static void _ped_cargarIndiceEnMemoria(ABB *indiceEnMemoria, const char *rutaIdx)
{
    FILE *indice;
    long registros, li, ls;

    indice = fopen(rutaIdx, "rb");
    if (!indice) return;

    fseek(indice, 0, SEEK_END);
    registros = ftell(indice) / sizeof(EntradaIdx);

    li = 0;
    ls = registros - 1;

    _ped_rec_cargarIndiceEnMemoria(indiceEnMemoria, indice, li, ls);

    fclose(indice);
}

/* Utiliza una cola que representa un pedido singular, con todas las ordenes que lo integran */
int ped_procesarPedidos(const char *rutaProductos, const char *rutaPedidos, const char *rutaIdx)
{
    FILE *pedidos, *productos;
    LineaPedido leido, anterior;
    Cola pedido;
    ABB idx;

    cola_inicializar(&pedido);
    abb_inicializar(&idx);

    /* Las busquedas para optimizar el procesamiento se hacen sobre un arbol en memoria, no sobre el archivo indice */
    _ped_cargarIndiceEnMemoria(&idx, rutaIdx);

    pedidos = fopen(rutaPedidos, "r");
    if (!pedidos) return PEDIDO_ERR_ARCHIVO;

    productos = fopen(rutaProductos, "r+b");
    if (!productos) { fclose(pedidos); return PEDIDO_ERR_ARCHIVO; }

    while (fscanf(pedidos, FMT_LEER_LINEA, leido.codigo, leido.codigoProducto, &leido.cantidad) == 3)
    {
        if ( cola_peek(&pedido, &anterior, sizeof(LineaPedido)) == COLA_EXITO 
            && strcmp(anterior.codigo, leido.codigo) != 0 )
        {
            _ped_procesarPedido(&pedido, productos, &idx);
        }

        cola_encolar(&pedido, &leido, sizeof(LineaPedido));
    }

    if ( !cola_isEmpty(&pedido) )
        _ped_procesarPedido(&pedido, productos, &idx);

    cola_destruir(&pedido);
    abb_destruir(&idx);

    fclose(pedidos);
    fclose(productos);

    infra_generarIndice(rutaProductos, rutaIdx); /* Se regenera el indice para reflejar los cambios en stock */

    return PEDIDO_OK;
}