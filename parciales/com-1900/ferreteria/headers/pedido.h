#ifndef PEDIDO_H
#define PEDIDO_H

#define PEDIDO_OK             0
#define PEDIDO_ERR_ARCHIVO    1

#define PATH_PRODUCTOS "file/dat/productos.dat"
#define PATH_INDICE_PRODUCTOS "file/idx/productos.idx"
#define PATH_PEDIDOS "file/txt/pedidos.txt"
#define PATH_PEDIDOS_REALIZADOS "file/txt/pedidos_realizados.txt"
#define PATH_PEDIDOS_FALTANTES "file/txt/pedidos_faltantes.txt"

#define FMT_ESCRIBIR_LINEA  "%s;%s;%03u\n"
#define FMT_ESCRIBIR_RESULTANTE "%s;%s;%03u;%.2f\n"
#define FMT_LEER_LINEA      " %6[^;];%10[^;];%3u"

#define MAX_CARACTERES_CODPROD      10
#define MAX_CARACTERES_DESCRIPCION  20
#define MAX_CARACTERES_CODPED       6

typedef struct
{
    char            codigo[MAX_CARACTERES_CODPROD+1],
                    descripcion[MAX_CARACTERES_DESCRIPCION+1];
    unsigned        stock; // cantidad en almacen
    float           precio; // precio unitario
} Producto;

typedef struct
{
    char        codigo[MAX_CARACTERES_CODPED + 1],
                codigoProducto[MAX_CARACTERES_CODPROD + 1];
    unsigned    cantidad;
} Pedido;

typedef struct
{
    char            codigoProducto[MAX_CARACTERES_CODPROD+1];
    unsigned long   numeroRegistro;
} EntradaIdx;

typedef Pedido LineaPedido;

int ped_procesarPedidos(const char *rutaProductos, const char *rutaPedidos, const char *rutaIdx);

#endif