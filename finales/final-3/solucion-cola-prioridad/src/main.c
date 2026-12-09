#include <logistica.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char** argv)
{
    int i;
    const char  *rutaOperaciones,
                *rutaIneficientes,
                *rutaPendientes;

    for ( i = 1 ; i < argc ; i++ )
    {
        if ( strcmp(*(argv + i), "-o") == 0
            && i + 1 < argc )
        {
            rutaOperaciones = *(argv + ++i);
        }
        else if ( strcmp(*(argv + i), "-i") == 0
            && i + 1 < argc )
        {
            rutaIneficientes = *(argv + ++i);
        }
        else if ( strcmp(*(argv + i), "-p") == 0
            && i + 1 < argc )
        {
            rutaPendientes = *(argv + ++i);
        }
        else
        {
            printf("Deben configurarse:\n\n"
                    "i. Ruta del archivo de operaciones (-o).\n"
                    "ii. Ruta del archivo de despachos ineficientes (-i).\n"
                    "iii. Ruta del archivo de despachos pendientes (-p).\n");
            exit(1);
        }
    }

    if ( logistica_manejarSalida( logistica_procesarOperaciones(rutaOperaciones, rutaIneficientes, rutaPendientes) ) 
            != LOGISTICA_EXITO )
    {
        exit(1);
    }

    return 0;
}