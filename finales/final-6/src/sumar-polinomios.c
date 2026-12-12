#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <polinomio.h>

#define CLAVE_PARAMETRO_P1      "-i"
#define CLAVE_PARAMETRO_P2      "-j"
#define CLAVE_PARAMETRO_SALIDA  "-o"

static void mostrarUso(void)
{
    fprintf(stderr,
            "Deben configurarse:\n"
            "-i\tArchivo polinomio uno.\n"
            "-j\tArchivo polinomio dos.\n"
            "-o\tRuta de salida (resultado).\n");
}

int main(int argc, char** argv)
{
    int i;
    const char *rutaP1, *rutaP2, *rutaSalida;
    int resultado;

    rutaP1 = NULL;
    rutaP2 = NULL;
    rutaSalida = NULL;

    for ( i = 1 ; i < argc ; i++ )
    {
        if ( strcmp( *( argv + i ), CLAVE_PARAMETRO_P1 ) == 0 
                && argc > i + 1 )
        {
            rutaP1 = *( argv + ++i );  
        }
        else if ( strcmp( *( argv + i ), CLAVE_PARAMETRO_P2 ) == 0 
                    && argc > i + 1 )
        {
            rutaP2 = *( argv + ++i );
        }
        else if ( strcmp( *( argv + i ), CLAVE_PARAMETRO_SALIDA ) == 0 
                    && argc > i + 1 )
        {
            rutaSalida = *( argv + ++i );
        }
        else
        {
            mostrarUso();
            exit(1);
        }
    }

    if ( !rutaP1 || !rutaP2 || !rutaSalida )
    {
        mostrarUso();
        exit(1);
    }

    if ( ( resultado = pol_calcularYEscribirSalida(rutaSalida, rutaP1, rutaP2) ) 
            != POL_EXITO )
    {
        pol_manejarError(resultado);
        exit(1);
    }

    return 0;
}