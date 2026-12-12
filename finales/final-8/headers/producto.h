#ifndef PRODUCTO_H_INCLUDED
#define PRODUCTO_H_INCLUDED

typedef struct sFecha
{
    unsigned char   dia,
                    mes;
    unsigned short  anio;
} Fecha;

#define PRODUCTO_CODIGO_LEN         8
#define PRODUCTO_DESCRIPCION_LEN    30
#define PRODUCTO_MAX_LINEA          256

#define PRODUCTO_DELIMITADOR_CAMPOS ";"
#define PRODUCTO_CARACTER_DELIM     ';'

#define PRODUCTO_FMT_ESCRITURA      "%s%c%s%c%u%c%.2f%c%hhu%c%hhu%c%hu\n"

typedef struct sProducto
{
    char        codigo[PRODUCTO_CODIGO_LEN + 1];
    char        descripcion[PRODUCTO_DESCRIPCION_LEN + 1];
    unsigned    stock;
    float       precioUnitario;
    Fecha       ultimaActualizacion;
} Producto;

/* Genericas del dominio para mandarle a las primitivas —genericas tambien— de lista doble. */
int trozarProducto(void* x, char* fuente);
void mostrarProducto(const void* x, void* ctx);
int compararProductos(const void* x, const void* y);
void condensarProductos(void* r, const void* a);
void acumularIngresosPotenciales(void* dest, const void* agregado);
int filtrarSegunImporte(const void* p, void* ctx);

#endif