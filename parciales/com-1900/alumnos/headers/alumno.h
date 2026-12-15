#ifndef ALUMNO_H_INCLUDED
#define ALUMNO_H_INCLUDED

#define ALU_EXITO           0
#define ALU_ERR_PARAMS      1
#define ALU_ERR_LISTA       2
#define ALU_ERR_ARCH        3

#define MAX_NOMBRES         20
#define MAX_APELLIDO        20
#define MAX_COD_CARRERA     3
#define MAX_COD_CURSADA     6

#define MAX_MATERIAS        50

#include <lista.h>

typedef struct
{
    unsigned    codigoMateria,
                notaFinal;
    char        codigoCursada[MAX_COD_CURSADA+1];
} Materia;

typedef struct
{
    Materia     materias[MAX_MATERIAS];
    unsigned    cantidadMaterias;
} Materias;

typedef struct
{
    unsigned    dni;
    char        nombres[MAX_NOMBRES+1],
                apellido[MAX_APELLIDO+1],
                codigoCarrera[MAX_COD_CARRERA+1];
    Materias    materias;
} Alumno;

typedef struct
{
    Lista alumnado;
} Alumnos;

int alumno_crear(Alumnos *listado);
int alumno_listar(Alumnos *listado);
int alumno_cargarDesdeCSV(Alumnos *listado, const char *ruta);
int alumno_ordenar(Alumnos *listado, int (*cmp)(const void *, const void *));
int alumno_invertir(Alumnos *listado);
int alumno_destruir(Alumnos *listado);

#endif // ALUMNO_H_INCLUDED