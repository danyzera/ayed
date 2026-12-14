#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <abb.h>
#include <producto.h>

#define RUTA_LOTE   "file/dat/productos.dat"
#define RUTA_INDICE "file/dat/prodTC.idx"

int main()
{
    if ( producto_generarLote(RUTA_LOTE) != PROD_EXITO )
    {
        fprintf(stderr, "Error al generar el lote aleatorio.\n");
        exit(1);
    }

    producto_mostrarLoteGenerado(RUTA_LOTE);

    if (producto_generarIndice(RUTA_LOTE, RUTA_INDICE) != PROD_EXITO )
    {
        fprintf(stderr, "Error al generar el indice del lote aleatorio.\n");
        exit(1);
    }

    producto_mostrarIndiceGenerado(RUTA_INDICE);

    producto_mostrarArbolIndice(RUTA_INDICE);

    return 0;
}
