#ifndef PUNTAJE_H_INCLUDED
#define PUNTAJE_H_INCLUDED

#include <lista.h>

#define TABLA_EXITO     0
#define TABLA_ERR_NOAGG 1

#define MAX_INICIALES 3

typedef struct
{
    char        iniciales[MAX_INICIALES+1];
    unsigned    puntaje;
} Puntaje;

typedef struct
{
    Lista       tabla;
    unsigned    tamanyoTabla;
} TablaPuntaje;

void tabla_crear(TablaPuntaje *pt, unsigned tamanyo);
int tabla_agregar(TablaPuntaje *pt, const Puntaje *dato);
void tabla_imprimir(TablaPuntaje *pt);
void tabla_vaciar(TablaPuntaje *pt);

#endif // PUNTAJE_H_INCLUDED