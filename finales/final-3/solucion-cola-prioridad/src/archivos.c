#include <archivos.h>
#include <stdarg.h>
#include <stdio.h>

int archivos_abrir(FILE** pf, const char* ruta, const char* modo)
{
    if ( !pf || !ruta || !modo )
    {
        return ARCHIVOS_ERR;
    }

    *pf = fopen(ruta, modo);
    if ( !*pf )
    {
        fprintf(stderr, "Error al abrir el archivo: %s\n", ruta);
        return ARCHIVOS_ERR;
    }

    return ARCHIVOS_EXITO;
}

void archivos_cerrar(int cantidad, ...)
{
    va_list args;
    FILE*   archivo;
    int     i;

    va_start(args, cantidad);

    for ( i = 0 ; i < cantidad ; i++ )
    {
        archivo = va_arg(args, FILE*);

        if ( archivo )
        {
            fclose(archivo);
        }
    }

    va_end(args);
}

void archivos_error(const char* mensaje)
{
    if ( !mensaje )
    {
        return;
    }

    fprintf(stderr, "%s\n", mensaje);
}