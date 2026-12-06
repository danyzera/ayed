#ifndef SOLUCION_H_INCLUDED
#define SOLUCION_H_INCLUDED

#include <lista.h>

/**
* Hice una estructura que es toda de números para que sea sencillo hacer un lote aleatorio de forma programática.
* En cada ejecución del programa se genera un lote aleatorio, para probar con distintos casos de uso.
* La realidad es que agregarle campos de distintos tipos solo complicaría la aleatoriedad del lote, porque la lectura y escritura del archivo binario sería igual.
*/

typedef struct
{
    unsigned    claveUno,
                claveDos,
                claveTres;
} TipoPrueba;

/**
* Las funciones que son propias a la solución toman la convención de:
* - Retorno 1: éxito.
* - Retorno 0: no éxito.
* No justifica tener más codigos de error. El único punto de los códigos es detener o no detener la ejecución.
*/

int generarLote(const char* ruta);
int cargarDesdeLote(Lista* handle, const char* ruta, int (*cmp)(const void*, const void*));

#endif