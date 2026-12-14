#ifndef LISTA_H_INCLUDED
#define LISTA_H_INCLUDED

#include <nodo_simple.h>
#include <stddef.h>

typedef enum
{
    LISTA_EXITO = 0,
    LISTA_ERR_MEM,
    LISTA_ERR_ARGS,
    LISTA_ERR_VACIA
} LISTA_SALIDA;

typedef Nodo* Lista;

typedef int (*LISTA_FTR)(const void*, void*);
typedef void (*LISTA_FMT)(const void*);

void lista_inicializar(Lista* lista);

int lista_push_front(Lista* lista, const void* insertado, size_t tamanyoInsertado);

void lista_mostrar(const Lista* lista, LISTA_FMT fmt);
void lista_mostrarRevesCumpleFiltro(const Lista* lista, LISTA_FMT fmt, LISTA_FTR ftr, void* ctx);

void lista_destruir(Lista* lista);

#endif // LISTA_H_INCLUDED
