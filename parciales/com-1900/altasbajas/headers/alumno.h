#ifndef ALUMNO_H
#define ALUMNO_H

#include "arbol.h"
#include <stdio.h>

#define MAX_NOMBRE      25
#define MAX_APELLIDO    30

typedef struct
{
    unsigned    dni,
                materias;
    char        nombre[MAX_NOMBRE+1],
                apellido[MAX_APELLIDO+1],
                estado;
    float       promedio;
} Alumno;

typedef struct
{
    unsigned    dni,
                registro;
} EntradaIdx;

void alu_mostrarLote(FILE *lote);
void alu_restaurarPrueba(const char *rutaAlumnos, const char *rutaIndice);
void alu_ingresar(Alumno *paraRellenar);
int alu_alta(const Alumno *insertado, FILE *baseDeDatos, ABB *indiceEnMemoria);
void alu_ingresarPorDni(Alumno *alu);
int alu_baja(const Alumno *darDeBaja, FILE *baseDeDatos, ABB *indiceEnMemoria);
int alu_agregarMateria(const Alumno *alu, FILE *baseDeDatos, ABB *indiceEnMemoria);
int alu_bajaUltimo(FILE *baseDeDatos, ABB *indiceEnMemoria);

#endif