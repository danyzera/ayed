#ifndef COLAPRIORIDADES_H_INCLUDED
#define COLAPRIORIDADES_H_INCLUDED

#include <lista.h>

typedef enum
{
    COLAP_EXITO = 0,
    COLAP_ERR_ARGS,
    COLAP_ERR_MEM,
    COLAP_ERR_VACIA,
    COLAP_ERR_LISTA,
    COLAP_ERR_NOEXIST
} COLAP_SALIDA;

typedef struct sColaP
{
    Lista       *listas;
    size_t      cantidadPrioridades;
} ColaP;

typedef int (*COLAP_CMP)(const void*, const void*);
typedef void (*COLAP_ACT)(void*, void*);

int colap_inicializar(ColaP* cola, size_t cantidadPrioridades);

int colap_encolar(ColaP* cola, const void* encolado, size_t tamanyoEncolado, size_t prioridad);

int colap_desencolar(ColaP* cola, void* desencolado, size_t tamanyoDesencolado);

int colap_borrar(ColaP* cola, void* borrado, size_t tamanyoBorrado, COLAP_CMP cmp);

int colap_cambiarPrioridad(ColaP* cola, void* cambiado, size_t tamanyoCambiado, size_t nuevaPrioridad, COLAP_CMP cmp, COLAP_ACT act, void* ctxAct);

void colap_destruir(ColaP* cola);

#endif // COLAPRIORIDADES_H_INCLUDED
