/**
* No me pareció justificado desacoplar al main de lo que se pide en el enunciado,
* porque la verdad es que todo lo que pide es una interacción bastante directa con la lista.
* Lo que sí hice fue incluir en producto.c funciones particulares del dominio, léase trozados o comparaciones.
*/

#include <lista.h>
#include <producto.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RUTA_LOTE "file/txt/lote.txt"

static void manejarError(int codigo)
{
    switch(codigo)
    {
        case LISTA_ERR_MEM: fprintf(stderr, "ERROR: Memoria del programa.\n"); break;
        case LISTA_ERR_ARGS: fprintf(stderr, "ERROR: Pasaje de argumentos interno.\n"); break;
        case LISTA_ERR_ARCH: fprintf(stderr, "ERROR: Manejo de archivos.\n"); break;
        case LISTA_ERR_TRZ: fprintf(stderr, "ERROR: Trozado de campos.\n"); break;
    }
}

int main()
{
    Lista productos;
    Lista superanCierto;
    int respuesta;
    float ingBrutosPot = 0;
    float importeAnalizado;

    lista_inicializar(&productos);

    /* Se pide en el enunciado que la carga respete el orden del archivo. */
    /* Y que, al mismo tiempo, no se recorra la lista varias veces, con ese fin. */
    /* Solución: muy simple, las inserciones son al final, y cada vez que se inserta un nodo se actualiza el puntero original a tal nodo. */
    /* Inserción en O(1) */
    if ( ( respuesta = lista_cargarDesdeTxt(&productos, sizeof(Producto), PRODUCTO_MAX_LINEA, trozarProducto, RUTA_LOTE) ) != LISTA_EXITO )
    {
        manejarError(respuesta);
        lista_destruir(&productos);
        exit(1);
    }

    lista_mostrar(&productos, mostrarProducto, stdout);

    lista_condensarDuplicados(&productos, compararProductos, condensarProductos);

    printf("\n\n\n\n");

    lista_mostrar(&productos, mostrarProducto, stdout);

    lista_reduce(&productos, &ingBrutosPot, acumularIngresosPotenciales);

    printf("\n\n\n\nIngresos brutos potenciales: %.2f", ingBrutosPot);

    printf("\n\n\n\nIngrese un importe para evaluar: ");
    fflush(stdin);
    scanf("%f", &importeAnalizado);
    while ( getchar() != '\n' );

    lista_inicializar(&superanCierto);

    lista_filtrarEn(&superanCierto, &productos, filtrarSegunImporte, &importeAnalizado);

    printf("\n\n\n\n");
    lista_mostrar(&superanCierto, mostrarProducto, stdout);

    lista_destruir(&superanCierto);
    lista_destruir(&productos);

    return 0;
}