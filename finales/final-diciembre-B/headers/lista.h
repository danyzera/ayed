#ifndef LISTA_H_INCLUDED
#define LISTA_H_INCLUDED

#include <nodosimple.h>

typedef enum
{
    LISTA_EXITO = 0,
    LISTA_ERR_ARGS,
    LISTA_ERR_MEM,
    LISTA_ERR_VACIA,
    LISTA_ERR_NOEXIST
} LISTA_SALIDA;

typedef NodoSimple* Lista;

typedef int (*LISTA_CMP)(const void*, const void*);

void lista_inicializar(Lista* lista);

int lista_push_back(Lista* lista, const void* insertado, size_t tamanyoInsertado);
int lista_pop_front(Lista* lista, void* extraido, size_t tamanyoExtraido);

int lista_borrar(Lista* lista, void* borrado, size_t tamanyoExtraido, LISTA_CMP cmp);

void lista_destruir(Lista* lista);

#endif // LISTA_H_INCLUDED
