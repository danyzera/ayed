#ifndef FECHA_H_INCLUDED
#define FECHA_H_INCLUDED

/**
 * Utilidades de fecha. Es utilizada por productos.c
 */

typedef struct 
{
    short unsigned  dia,
                    mes,
                    anio;
} Fecha;

int fecha_comparar(Fecha uno, Fecha dos);
int fecha_esValidaMinimal(Fecha estudiada);
int fecha_esAnterior(Fecha f, Fecha limiteSuperior);

#endif