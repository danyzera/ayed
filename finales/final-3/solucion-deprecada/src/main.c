#include <logistica.h>
#include <stdlib.h>

#define RUTA_OPERACIONES "file/txt/operaciones.txt"
#define RUTA_INEFICIENTES "file/txt/despachos_ineficientes.txt"
#define RUTA_PENDIENTES "file/txt/pendientes.txt"

int main()
{
    int respuesta;

    if ( ( respuesta = logistica_procesarOperaciones(RUTA_OPERACIONES, RUTA_INEFICIENTES, RUTA_PENDIENTES) ) != LOGISTICA_EXITO )
    {
        logistica_manejarError(respuesta);
        exit(1);
    }
    
    return 0;
}