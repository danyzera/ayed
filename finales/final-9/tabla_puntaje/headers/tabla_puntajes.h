#ifndef PUNTAJE_H_INCLUDED
#define PUNTAJE_H_INCLUDED

#include <lista.h>
#include <stdio.h>

typedef enum
{
    TABLA_EXITO = 0,
    TABLA_ERR_ARGS,
    TABLA_ERR_LISTA
} TABLA_SALIDA;

#define PUNTAJE_INICIALES_MAX       3

typedef struct
{
    char iniciales[PUNTAJE_INICIALES_MAX + 1];
    unsigned puntaje;
} Puntaje;

typedef struct
{
    Lista puestos;
    unsigned tamanyo;
} Tabla;

void tabla_puntaje_crear(Tabla* tabla, unsigned tamanyo);
int tabla_puntaje_agregar(Tabla* tabla, const Puntaje* nuevo);
void tabla_puntaje_imprimir(const Tabla* tabla, FILE* dest);
void tabla_puntaje_vaciar(Tabla* tabla);

#endif
