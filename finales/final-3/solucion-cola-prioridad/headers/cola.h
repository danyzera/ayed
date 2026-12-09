#ifndef COLA_H_INCLUDED
#define COLA_H_INCLUDED

#include <nodo-simple.h>
#include <stddef.h>

#define COLA_EXITO          0
#define COLA_LLENA          1
#define COLA_VACIA          2
#define COLA_ARGS           3 /* O COLA_PARAMS... */

typedef struct cola
{
    Nodo        *frente,
                *fondo;
} Cola;

void cola_inicializar(Cola* cola);

int cola_encolar(Cola* cola, const void* encolado, size_t tamanyoEncolado);
int cola_desencolar(Cola* cola, void* desencolado, size_t tamanyoDesencolado);

int cola_verFrente(const Cola* cola, void* consultado, size_t tamanyoConsultado);

int cola_esVacia(const Cola* cola);
int cola_esLlena(const Cola* cola, size_t tamanyoPrueba);

void cola_destruir(Cola* cola);

#endif