#include <infraestructura.h>
#include <pedido.h>
#include <stdio.h>
#include <stdlib.h>

int resolucion_completa();

int main()
{
    /* Generación de los tres archivos: productos, pedidos e índice de productos */
    if ( infra_crearArchivoProductos(PATH_PRODUCTOS) != INFRA_TODO_OK ) exit(1);
    if ( infra_crearArchivoPedidos(PATH_PEDIDOS) != INFRA_TODO_OK ) exit(1);
    if ( infra_generarIndice(PATH_PRODUCTOS, PATH_INDICE_PRODUCTOS) != INFRA_TODO_OK ) exit(1);

    /* Primer vistazo para comparar con los resultados */
    infra_listarProductos(PATH_PRODUCTOS);
    printf("\n\n");
    infra_listarPedidos(PATH_PEDIDOS);
    printf("\n\n");
    infra_listarIndice(PATH_INDICE_PRODUCTOS);

    return resolucion_completa();
}

/**
*       Esta función debe realizar la actualización del achivo de stock de productos
*       a partir de los pedidos. Procesando uno por uno los pedidos y validando el stock.
*       Si alguno de los productos solicitados en el pedido no se puede completar, el stock
*       no debe ser actualizado para ningun producto del pedido y el mismo debe ser informado
*       en el archivo de pedidos rechazados, mostrando por pantalla las lineas de pedidos que no
*       pudieron ser completadas.
*       En cambio, si todos los productos del pedido pueden ser completados debe informar el pedido en el
*       archivo pedidos realizados y actualizar el stock de los productos en el archivo productos. Ademas
*       debe informar el total a cobrar por pedido.
*/
int resolucion_completa()
{   
    ped_procesarPedidos(PATH_PRODUCTOS,PATH_PEDIDOS, PATH_INDICE_PRODUCTOS);

    printf("\n\n********  RESULTADOS  ***********\n");

    infra_listarProductos(PATH_PRODUCTOS);

    printf("\n\n*********  REALIZADOS  ***********\n");
    infra_listarPedidosRealizados(PATH_PEDIDOS_REALIZADOS);
    printf("\n*********  FIN REALIZADOS  ***********\n\n");

    printf("\n\n*********  FALTANTES  ***********\n");
    infra_listarPedidosFaltantes(PATH_PEDIDOS_FALTANTES);
    printf("\n*********  FIN FALTANTES  ***********\n\n");

    return 0;
}