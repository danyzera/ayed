#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <xmlverif.h>

#define CLAVE_PARAMETRO_ARCHIVO "-i"

void mostrarUso()
{
    fprintf(stderr,
            "El programa necesita:\n"
            "-i\tRuta del archivo XML a verificar.\n");
}

int main(int argc, char** argv)
{
    int     i;
    char    *rutaValidar;
    Xml     xml;
    FILE    *archivoValidar;

    for ( i = 1 ; i < argc ; i++ )
    {
        if ( strcmp( *(argv + i), CLAVE_PARAMETRO_ARCHIVO ) == 0
            && i + 1 < argc )
        {
            rutaValidar = *( argv + ++i );
        }
        else
        {
            mostrarUso();
            exit(1);
        }
    }

    if ( argc <= 1 )
    {
        mostrarUso();
        exit(1);
    }

    archivoValidar = fopen(rutaValidar, "rb");
    if ( !archivoValidar )
    {
        fprintf(stderr, "Error al abrir el archivo %s.\n", rutaValidar);
        exit(1);
    }

    xml_obtenerDesdeArchivo(&xml, archivoValidar);

    fclose(archivoValidar);

    xml_mostrar(&xml);

    printf("\n\n");

    printf( xml_esValido(&xml) ? "XML Valido." : "XML no valido." );

    printf("\n\n");

    /* Si no se libera hay leak como cualquier TDA */
    xml_destruir(&xml);

    return 0;
}
