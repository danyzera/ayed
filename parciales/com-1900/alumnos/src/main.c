#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <alumno.h>

#define RUTA_LOTE "file/txt/lote_alumnos.txt"

typedef struct
{
    unsigned    cantidad,
                total;
    float       resultado;
} Promedio;

void manejarError(int resultado);
int alu_compararDNI(const void *a, const void *b);
int alu_compararApellidoNombresDNI(const void *a, const void *b);
int alu_compararCarreraApellidoNombresDNI(const void *a, const void *b);
int alu_compararPromedio(const void *a, const void *b);
int alu_compararCarreraPromedioSinAplazos(const void *a, const void *b);

/* Parcial del demonio, era larguisimo */
/* Igual no lo pude hacer nada mas porque me trabe con como joraca hacer el lote con tantas estructuras anidadas */
/* Despues descubri que el lote lo podia hacer como se me cante, total el que diseña la carga en memoria soy yo mismo */

int main()
{
    int resultado;
    Alumnos alumnadoEnMemoria;

    alumno_crear(&alumnadoEnMemoria);

    if ( ( resultado = alumno_cargarDesdeCSV(&alumnadoEnMemoria, RUTA_LOTE) ) != ALU_EXITO )
    {
        manejarError(resultado);
        exit(1);
    }

    alumno_listar(&alumnadoEnMemoria);

    printf("\n\n");

    alumno_ordenar(&alumnadoEnMemoria, alu_compararDNI);

    printf("\nOrdenado por DNI\n");

    alumno_listar(&alumnadoEnMemoria);

    printf("\n\n");

    alumno_ordenar(&alumnadoEnMemoria, alu_compararApellidoNombresDNI);

    printf("\nOrdenado por Apellido, Nombres y DNI\n");

    alumno_listar(&alumnadoEnMemoria);

    printf("\n\n");

    alumno_ordenar(&alumnadoEnMemoria, alu_compararCarreraApellidoNombresDNI);

    printf("\nOrdenado por Carrera, Apellido, Nombres y DNI\n");

    alumno_listar(&alumnadoEnMemoria);

    printf("\n\n");

    alumno_ordenar(&alumnadoEnMemoria, alu_compararPromedio);

    printf("\nOrdenado por Promedio\n");

    alumno_listar(&alumnadoEnMemoria);

    printf("\n\n");

    alumno_ordenar(&alumnadoEnMemoria, alu_compararCarreraPromedioSinAplazos);

    printf("\nOrdenado por Carrera y Promedio sin aplazos\n");

    alumno_listar(&alumnadoEnMemoria);

    /* Probar invertir lista */

    printf("\n\n");

    alumno_invertir(&alumnadoEnMemoria);

    printf("\nInvertido\n");

    alumno_listar(&alumnadoEnMemoria);

    alumno_destruir(&alumnadoEnMemoria);

    return 0;
}

void manejarError(int resultado)
{
    printf("Codigo de error %d: ", resultado);

    switch ( resultado )
    {
        case ALU_ERR_PARAMS:    printf("Parametros\n"); break;
        case ALU_ERR_LISTA:     printf("Lista\n"); break;
        case ALU_ERR_ARCH:      printf("Lectura de archivo\n"); break;
    }
}

int alu_compararDNI(const void *a, const void *b)
{
    Alumno  primerComparado,
            segundoComparado;

    primerComparado = *(const Alumno*)a;
    segundoComparado = *(const Alumno*)b;

    return  ( primerComparado.dni > segundoComparado.dni ) - ( primerComparado.dni < segundoComparado.dni );
}

int alu_compararApellidoNombresDNI(const void *a, const void *b)
{
    Alumno  primerComparado,
            segundoComparado;
    int     auxComparativa;

    primerComparado = *(const Alumno*)a;
    segundoComparado = *(const Alumno*)b;

    if ( ( auxComparativa = strcmp(primerComparado.apellido, segundoComparado.apellido) ) != 0 ) return auxComparativa;
    if ( ( auxComparativa = strcmp(primerComparado.nombres, segundoComparado.nombres) ) != 0 ) return auxComparativa;

    return  ( primerComparado.dni > segundoComparado.dni ) - ( primerComparado.dni < segundoComparado.dni );
}

int alu_compararCarreraApellidoNombresDNI(const void *a, const void *b)
{
    Alumno  primerComparado,
            segundoComparado;
    int     auxComparativa;

    primerComparado = *(const Alumno*)a;
    segundoComparado = *(const Alumno*)b;

    if ( ( auxComparativa = strcmp(primerComparado.codigoCarrera, segundoComparado.codigoCarrera ) ) != 0 ) return auxComparativa;
    if ( ( auxComparativa = strcmp(primerComparado.apellido, segundoComparado.apellido) ) != 0 ) return auxComparativa;
    if ( ( auxComparativa = strcmp(primerComparado.nombres, segundoComparado.nombres) ) != 0 ) return auxComparativa;

    return  ( primerComparado.dni > segundoComparado.dni ) - ( primerComparado.dni < segundoComparado.dni );
}

int alu_compararPromedio(const void *a, const void *b)
{
    Alumno      primerComparado,
                segundoComparado;
    Promedio    delPrimero,
                delSegundo;
    unsigned    i;

    primerComparado = *(const Alumno*)a;
    segundoComparado = *(const Alumno*)b;

    delPrimero.cantidad = 0;
    delPrimero.total = 0;

    delSegundo.cantidad = 0;
    delSegundo.total = 0;

    for ( i = 0 ; i < primerComparado.materias.cantidadMaterias ; i++ )
    {
        delPrimero.total += primerComparado.materias.materias[i].notaFinal;
        delPrimero.cantidad ++;
    }
    delPrimero.resultado = delPrimero.cantidad > 0 ? (float)delPrimero.total / delPrimero.cantidad : 0;

    for ( i = 0 ; i < segundoComparado.materias.cantidadMaterias ; i++ )
    {
        delSegundo.total += segundoComparado.materias.materias[i].notaFinal;
        delSegundo.cantidad ++;
    }
    delSegundo.resultado = delSegundo.cantidad > 0 ? (float)delSegundo.total / delSegundo.cantidad : 0;

    return ( delPrimero.resultado < delSegundo.resultado ) - ( delPrimero.resultado > delSegundo.resultado );
}

int alu_compararCarreraPromedioSinAplazos(const void *a, const void *b)
{
    Alumno      primerComparado,
                segundoComparado;
    Promedio    delPrimero,
                delSegundo;
    unsigned    i;
    int         auxComparativa;

    primerComparado = *(const Alumno*)a;
    segundoComparado = *(const Alumno*)b;

    if ( ( auxComparativa = strcmp(primerComparado.codigoCarrera, segundoComparado.codigoCarrera) ) != 0 ) return auxComparativa;

    delPrimero.cantidad = 0;
    delPrimero.total = 0;

    delSegundo.cantidad = 0;
    delSegundo.total = 0;

    for ( i = 0 ; i < primerComparado.materias.cantidadMaterias ; i++ )
    {
        if ( primerComparado.materias.materias[i].notaFinal >= 4 )
        {
            delPrimero.total += primerComparado.materias.materias[i].notaFinal;
            delPrimero.cantidad ++;
        }
    }
    delPrimero.resultado = delPrimero.cantidad > 0 ? (float)delPrimero.total / delPrimero.cantidad : 0;

    for ( i = 0 ; i < segundoComparado.materias.cantidadMaterias ; i++ )
    {
        if ( segundoComparado.materias.materias[i].notaFinal >= 4 )
        {
            delSegundo.total += segundoComparado.materias.materias[i].notaFinal;
            delSegundo.cantidad ++;
        }
    }
    delSegundo.resultado = delSegundo.cantidad > 0 ? (float)delSegundo.total / delSegundo.cantidad : 0;

    return ( delPrimero.resultado < delSegundo.resultado ) - ( delPrimero.resultado > delSegundo.resultado );
}