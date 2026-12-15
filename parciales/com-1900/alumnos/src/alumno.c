#include <alumno.h>
#include <lista.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define DELIMITADOR ';'
#define MAX_BUFFER 1024

void __alumno_formato(void *mostrado)
{
    Alumno mostrar;
    unsigned i;

    mostrar = *(Alumno *)mostrado;

    printf("%-10u %-20s %-20s %-5s %-4u ",
           mostrar.dni,
           mostrar.nombres,
           mostrar.apellido,
           mostrar.codigoCarrera,
           mostrar.materias.cantidadMaterias);

    for ( i = 0 ; i < mostrar.materias.cantidadMaterias ; i++ )
    {
        printf("%-6u %-10s %-3u ",
               mostrar.materias.materias[i].codigoMateria,
               mostrar.materias.materias[i].codigoCursada,
               mostrar.materias.materias[i].notaFinal);
    }

    printf("\n");
}

int alumno_crear(Alumnos *listado)
{
    if ( !listado ) return ALU_ERR_PARAMS;

    lista_crear(&listado->alumnado);

    return ALU_EXITO;
}

int alumno_listar(Alumnos *listado)
{
    if ( !listado ) return ALU_ERR_PARAMS;

    lista_recorrer(&listado->alumnado, __alumno_formato);

    return ALU_EXITO;
}

int __alumno_interpretarRegistro(char *inicioDeRegistro, Alumno *paraCompletarConDatos)
{
    char        *actual,
                *pfin;
    unsigned    i;

    if ( !inicioDeRegistro || !paraCompletarConDatos ) return ALU_ERR_PARAMS;

    actual = inicioDeRegistro;
    while ( *actual && *actual != DELIMITADOR ) actual++;
    if ( !*actual ) return ALU_ERR_ARCH;
    *actual = '\0';
    paraCompletarConDatos->dni = (unsigned) strtoul(inicioDeRegistro, &pfin, 10);
    if ( *pfin ) return ALU_ERR_ARCH;

    inicioDeRegistro = ++actual;
    while ( *actual && *actual != DELIMITADOR ) actual++;
    if ( !*actual ) return ALU_ERR_ARCH;
    *actual = '\0';
    strcpy(paraCompletarConDatos->nombres, inicioDeRegistro);

    inicioDeRegistro = ++actual;
    while ( *actual && *actual != DELIMITADOR ) actual++;
    if ( !*actual ) return ALU_ERR_ARCH;
    *actual = '\0';
    strcpy(paraCompletarConDatos->apellido, inicioDeRegistro);

    inicioDeRegistro = ++actual;
    while ( *actual && *actual != DELIMITADOR ) actual++;
    if ( !*actual ) return ALU_ERR_ARCH;
    *actual = '\0';
    strcpy(paraCompletarConDatos->codigoCarrera, inicioDeRegistro);

    inicioDeRegistro = ++actual;
    while ( *actual && *actual != DELIMITADOR ) actual++;
    if ( !*actual ) return ALU_ERR_ARCH;
    *actual = '\0';
    paraCompletarConDatos->materias.cantidadMaterias = (unsigned) strtoul(inicioDeRegistro, &pfin, 10);
    if ( *pfin ) return ALU_ERR_ARCH;

    for ( i = 0; i < paraCompletarConDatos->materias.cantidadMaterias; i++ )
    {
        inicioDeRegistro = ++actual;
        while ( *actual && *actual != DELIMITADOR ) actual++;
        if ( !*actual ) return ALU_ERR_ARCH;
        *actual = '\0';
        paraCompletarConDatos->materias.materias[i].codigoMateria = (unsigned) strtoul(inicioDeRegistro, &pfin, 10);
        if ( *pfin ) return ALU_ERR_ARCH;

        inicioDeRegistro = ++actual;
        while ( *actual && *actual != DELIMITADOR ) actual++;
        if ( !*actual ) return ALU_ERR_ARCH;
        *actual = '\0';
        strcpy(paraCompletarConDatos->materias.materias[i].codigoCursada, inicioDeRegistro);

        inicioDeRegistro = ++actual;
        while ( *actual && *actual != DELIMITADOR ) actual++;
        *actual = '\0';
        paraCompletarConDatos->materias.materias[i].notaFinal = (unsigned) strtoul(inicioDeRegistro, &pfin, 10);
        if ( *pfin ) return ALU_ERR_ARCH;
    }

    return ALU_EXITO;
}

int __alumno_cargarListaDesdeStream(Lista *pl, FILE *stream)
{
    char    buffer[MAX_BUFFER],
            *inicio;
    Alumno  leido;
    int     resultado;
    size_t  posicionSaltoDeLinea;

    while ( fgets(buffer, sizeof(buffer), stream) )
    {
        inicio = buffer;
        posicionSaltoDeLinea = strcspn(inicio, "\r\n");
        *( inicio + posicionSaltoDeLinea ) = '\0';

        if ( ( resultado = __alumno_interpretarRegistro(inicio, &leido) ) != ALU_EXITO ) return resultado;
        lista_agregarPrincipio(pl,&leido,sizeof(leido));
    }

    return ALU_EXITO;
}

int alumno_cargarDesdeCSV(Alumnos *listado, const char *ruta)
{
    FILE *lote;
    int resultado;

    if ( !listado || !ruta ) return ALU_ERR_PARAMS;

    lote = fopen(ruta, "r");
    if ( !lote ) return ALU_ERR_ARCH;

    if ( ( resultado = __alumno_cargarListaDesdeStream( &listado->alumnado, lote ) ) != ALU_EXITO )
    {
        fclose(lote);
        return resultado;
    }

    fclose(lote);

    return ALU_EXITO;
}

int alumno_ordenar(Alumnos *listado, int (*cmp)(const void *, const void *))
{
    if ( !listado ) return ALU_ERR_PARAMS;

    lista_isort(&listado->alumnado, cmp);

    return ALU_EXITO;
}

int alumno_invertir(Alumnos *listado)
{
    if ( !listado ) return ALU_ERR_PARAMS;

    lista_rec_invertir(&listado->alumnado);

    return ALU_EXITO;
}

int alumno_destruir(Alumnos *listado)
{
    if ( !listado ) return ALU_ERR_PARAMS;

    lista_destruir(&listado->alumnado);

    return ALU_EXITO;
}