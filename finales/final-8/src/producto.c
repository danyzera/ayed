#include <producto.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int trozarProducto(void* x, char* fuente)
{
    Producto    *trozado;
    char        *campo,
                *fin;

    trozado = (Producto*) x;

    if ( !trozado || !fuente )
    {
        return 0;
    }

    campo = strtok(fuente, PRODUCTO_DELIMITADOR_CAMPOS);
    if ( !campo )
    {
        return 0;
    }

    strncpy(trozado->codigo, campo, sizeof(trozado->codigo) - 1);
    trozado->codigo[sizeof(trozado->codigo) - 1] = '\0';

    campo = strtok(NULL, PRODUCTO_DELIMITADOR_CAMPOS);
    if ( !campo )
    {
        return 0;
    }

    strncpy(trozado->descripcion, campo, sizeof(trozado->descripcion) - 1);
    trozado->descripcion[sizeof(trozado->descripcion) - 1] = '\0';

    campo = strtok(NULL, PRODUCTO_DELIMITADOR_CAMPOS);
    if ( !campo )
    {
        return 0;
    }

    trozado->stock = (unsigned) strtoul(campo, &fin, 10);
    if ( campo == fin )
    {
        return 0;
    }    

    campo = strtok(NULL, PRODUCTO_DELIMITADOR_CAMPOS);
    if ( !campo )
    {
        return 0;
    }

    trozado->precioUnitario = (float) strtod(campo, &fin);
    if ( campo == fin )
    {
        return 0;
    }

    /* Dia, mes, anio */

    campo = strtok(NULL, PRODUCTO_DELIMITADOR_CAMPOS);
    if ( !campo )
    {
        return 0;
    }

    trozado->ultimaActualizacion.dia = (unsigned char) strtoul(campo, &fin, 10);
    if ( campo == fin )
    {
        return 0;
    }

    campo = strtok(NULL, PRODUCTO_DELIMITADOR_CAMPOS);
    if ( !campo )
    {
        return 0;
    }

    trozado->ultimaActualizacion.mes = (unsigned char) strtoul(campo, &fin, 10);
    if ( campo == fin )
    {
        return 0;
    }

    campo = strtok(NULL, PRODUCTO_DELIMITADOR_CAMPOS);
    if ( !campo )
    {
        return 0;
    }

    trozado->ultimaActualizacion.anio = (unsigned) strtoul(campo, &fin, 10);
    if ( campo == fin )
    {
        return 0;
    }

    return 1;
}

void mostrarProducto(const void* x, void* ctx)
{
    const Producto* mostrado;
    FILE* stream;

    mostrado = (const Producto*) x;
    stream = (FILE*) ctx;

    if ( !mostrado || !stream )
    {
        return;
    }

    fprintf(stream, PRODUCTO_FMT_ESCRITURA,
            mostrado->codigo,
            PRODUCTO_CARACTER_DELIM,
            mostrado->descripcion,
            PRODUCTO_CARACTER_DELIM,
            mostrado->stock,
            PRODUCTO_CARACTER_DELIM,
            mostrado->precioUnitario,
            PRODUCTO_CARACTER_DELIM,
            mostrado->ultimaActualizacion.dia,
            PRODUCTO_CARACTER_DELIM,
            mostrado->ultimaActualizacion.mes,
            PRODUCTO_CARACTER_DELIM,
            mostrado->ultimaActualizacion.anio);
}

int compararProductos(const void* x, const void* y)
{
    const Producto  *primero,
                    *segundo;

    primero = (const Producto*) x;
    segundo = (const Producto*) y;

    return strcmp(primero->codigo, segundo->codigo);
}

static int compararFechas(Fecha f1, Fecha f2)
{
    if ( f1.anio != f2.anio ) return ( f1.anio > f2.anio ) - ( f1.anio < f2.anio );
    else if ( f1.mes != f2.mes ) return ( f1.mes > f2.mes ) - ( f1.mes < f2.mes );
    else return ( f1.dia > f2.dia ) - ( f1.mes < f2.mes );
}

void condensarProductos(void* r, const void* a)
{
    Producto    *ref;
    const Producto *agg;


    ref = (Producto*) r;
    agg = (const Producto*) a;

    ref->stock += agg->stock;
    /* No se contempla codigo + fecha duplicado en el lote. */
    if ( compararFechas(ref->ultimaActualizacion, agg->ultimaActualizacion) < 0 )
    {
        ref->ultimaActualizacion.dia = agg->ultimaActualizacion.dia;
        ref->ultimaActualizacion.mes = agg->ultimaActualizacion.mes;
        ref->ultimaActualizacion.anio = agg->ultimaActualizacion.anio;
        
        ref->precioUnitario = agg->precioUnitario;
        strcpy(ref->descripcion, agg->descripcion);
    }
}

void acumularIngresosPotenciales(void* d, const void* agg)
{
    float* dest;
    const Producto* agregado;

    dest = (float*) d;
    agregado = (const Producto*) agg;

    *dest += agregado->precioUnitario * agregado->stock;
}

int filtrarSegunImporte(const void* p, void* ctx)
{
    Producto *producto;
    float* umbralImporte;
    float importe;

    producto = (Producto*) p;
    umbralImporte = (float*) ctx;

    importe = producto->precioUnitario * producto->stock;

    return importe > *umbralImporte;
}