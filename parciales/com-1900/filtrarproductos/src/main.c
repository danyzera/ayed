#include <productos.h>
#include <stdlib.h>
#include <utilitarias.h>
#include <fecha.h>
#include <stdio.h>

#define RUTA_LOTE "file/txt/lote_productos.txt"
#define RUTA_LOTE_RESULTANTE "file/txt/lote_productos_resultante.txt"

int main()
{
    const char interfaz[][TAM_MENU] =   {
                                        "FX",
                                        "Filtrar por precio y fecha",
                                        "Salir"
                                        };
    Productos loteEnMemoria, filtrados;
    char opcion;
    float precio;
    Fecha f;

    productos_inicializar(&loteEnMemoria);
    productos_inicializar(&filtrados);

    productos_cargar(&loteEnMemoria, RUTA_LOTE);

    productos_mostrar(&loteEnMemoria);

    productos_optimizar(&loteEnMemoria);

    productos_mostrar(&loteEnMemoria);

    do
    {
        opcion = menu(interfaz, "Que desea realizar?");
        if ( opcion != 'X' )
        {
            printf("Ingrese un precio (se mostraran los productos que lo superen): ");
            scanf("%f", &precio);
            while ( getchar() != '\n' );
            printf("Ingrese una fecha (en orden dia, mes, y luego anio. Se mostraran los productos que la preceden): ");
            scanf("%hu", &f.dia);
            while ( getchar() != '\n' );
            scanf("%hu", &f.mes);
            while ( getchar() != '\n' );
            scanf("%hu", &f.anio);
            while ( getchar() != '\n' );

            productos_filtrar(&loteEnMemoria, &filtrados, precio, f);
            productos_mostrar(&filtrados);
            pausa("Presione algo para continuar\n");
        }
    } while ( opcion != 'X' );

    /* Vacía la lista! No se puede hacer nada después, entonces el filtrado debería ir antes */
    productos_persistir(&loteEnMemoria, RUTA_LOTE_RESULTANTE);

    limpiarConsola();

    productos_terminar(&loteEnMemoria);
    productos_terminar(&filtrados);

    return 0;
}