#include <stdio.h>
#include <stdlib.h>
#include <paciente.h>
#include <string.h>

#define RUTA_LOTE "file/txt/eventos.txt"
#define RUTA_SALIDA "file/txt/atenciones.txt"

#define RUTA_LOTE_DOS "file/txt/eventosdos.txt"
#define RUTA_SALIDA_DOS "file/txt/atencionesdos.txt"

#define RUTA_LOTE_TRES "file/txt/eventostres.txt"
#define RUTA_SALIDA_TRES "file/txt/atencionestres.txt"

/**
* Parte elegida: B
*/

/**
* Elegi una cola de prioridades implementada sobre una lista porque hay pacientes mas urgentes que otros
* La cola de prioridades no puede ser sobre una cola, porque en la parte B hay que realizar operaciones sobre elementos determinados,
* No solo el frente y el fondo de la cola.
* Para lograr el caracter cola sobre una lista, se toma la convencion de que el frente de la lista es el primero encolado, y el fondo el ultimo.
* Esto es, cuando se tenga que atender a un paciente, se atenderá al paciente que esté al frente en la lista de mayor prioridad.
* Cuando llegue un paciente nuevo con una prioridad determinada, se agrega al final de la lista de tal prioridad.
*/

#define MAX_LINEA 128

static void mostrarTexto(const char* ruta)
{
    FILE *pf;
    char linea[MAX_LINEA];

    pf = fopen(ruta, "rt");
    if ( !pf )
    {
        return;
    }

    while ( fgets(linea, sizeof(linea), pf) )
    {
        linea[strcspn(linea, "\r\n")] = '\0';
        printf("%s\n", linea);
    }

    fclose(pf);
}

int main()
{
    if ( paciente_realizarAtencion(RUTA_LOTE, RUTA_SALIDA) != PACIENTE_EXITO )
    {
        fprintf(stderr, "Error al procesar atencion de los pacientes\n");
        exit(1);
    }

    printf(">> Entrada:\n\n");

    mostrarTexto(RUTA_LOTE);

    printf("\n\n\n\n");

    printf(">> Salida:\n\n");

    mostrarTexto(RUTA_SALIDA);

    if ( paciente_realizarAtencion(RUTA_LOTE_DOS, RUTA_SALIDA_DOS) != PACIENTE_EXITO )
    {
        fprintf(stderr, "Error al procesar atencion de los pacientes\n");
        exit(1);
    }

    printf("\n\n\n\n");

    printf(">> Entrada dos:\n\n");

    mostrarTexto(RUTA_LOTE_DOS);

    printf("\n\n\n\n");

    printf(">> Salida dos:\n\n");

    mostrarTexto(RUTA_SALIDA_DOS);
    
    if ( paciente_realizarAtencion(RUTA_LOTE_TRES, RUTA_SALIDA_TRES) != PACIENTE_EXITO )
    {
        fprintf(stderr, "Error al procesar atencion de los pacientes\n");
        exit(1);
    }

    printf("\n\n\n\n");

    printf(">> Entrada tres:\n\n");

    mostrarTexto(RUTA_LOTE_TRES);

    printf("\n\n\n\n");

    printf(">> Salida tres:\n\n");

    mostrarTexto(RUTA_SALIDA_TRES);
    
    return 0;
}