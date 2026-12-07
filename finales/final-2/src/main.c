#include <deuda.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <utils.h>

#define OPT_IN      "-i"
#define OPT_OUT     "-o"

int main(int argc, char ** argv)
{
    char opcionElegida;
    unsigned char i;
    const char  *rutaEntrada, /* No hace falta alloc para estos strings, las opciones se cargan en memoria con el programa */
                *rutaSalida,
                opciones[][MENU_LEN] =  {
                                        "DPX",
                                        "Consolidar deuda por DNI.",
                                        "Consolidar deuda por DNI y patente.",
                                        "Salir."
                                        };
    int respuesta;

    for ( i = 1 ; i < argc ; i++ )
    {
        if ( strcmp( *(argv + i), OPT_IN ) == 0 && argc > i + 1  )
            rutaEntrada = *( argv + ++i );
        else if ( strcmp( *(argv + i), OPT_OUT ) == 0 && argc > i + 1 )
            rutaSalida = *( argv + ++i);
        else
        {
            printf("\n\nDeben configurarse:\n"
                    "i. Ruta del archivo de entrada (-i).\n"
                    "ii. Ruta del archivo de salida (-o).\n");
            exit(1);
        }
    }

    if ( ( respuesta = deuda_generarLote(rutaEntrada) ) != DEUDA_EXITO )
    {
        printf("\n\nNo se pudo generar un lote de prueba.\n\n");
        deuda_manejarError(respuesta);
        exit(1);
    }
    else
    {
        printf("\n\nLote generado:\n\n");
        deuda_mostrarEntrada(rutaEntrada);
        pausar("\n\nPresione una tecla para continuar al menu: ");
    }

    do
    {
        opcionElegida = menu(opciones, "APLICACION REPORTE DE IMPUESTOS VENCIDOS");
        switch ( opcionElegida )
        {
            case 'D':
                respuesta = deuda_generarSalida(rutaEntrada, rutaSalida, CRP_DNI);
                break;
            case 'P':
                respuesta = deuda_generarSalida(rutaEntrada, rutaSalida, CRP_DNI_PAT);
                break;
            /*  
                Acá iría, por ejemplo:
                case 'T': respuesta = deuda_generarSalida(rutaEntrada, rutaSalida, CRP_TITULAR); break;
                Aunque habría que agregar pocas líneas de código en deuda.h y deuda.c
            */
        }

        if ( opcionElegida != 'X' && respuesta != DEUDA_EXITO )
        {
            deuda_manejarError(respuesta);
            exit(1);
        }
        else if ( opcionElegida != 'X' )
        {
            printf("Salida generada con exito:\n\n");
            deuda_mostrarSalida(rutaSalida);
            pausar("presione una tecla para continuar: ");
        }

    } while ( opcionElegida != 'X' );
    
    return 0;
}