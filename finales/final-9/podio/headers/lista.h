#ifndef LISTA_H_INCLUDED
#define LISTA_H_INCLUDED

#include <nodo_simple.h>

typedef enum
{
    LISTA_EXITO = 0,
    LISTA_ERR_MEM,
    LISTA_ERR_ARGS,
    LISTA_ERR_VACIA,
    LISTA_ERR_LLENA,
    LISTA_ERR_NOEXIST
} LISTA_SALIDA;

typedef NodoSimple* Lista;

typedef void (*LISTA_ACCION)(void*, void*);
typedef int (*LISTA_CMP)(const void*, const void*);

void lista_inicializar(Lista* lista);
void lista_destruir(Lista* lista);
int lista_insertarRankeado(Lista* lista, const void* insertado, size_t tamanyoInsertado, size_t n, LISTA_CMP cmp);
int lista_insertarDenseRankeado(Lista* lista, const void* insertado, size_t tamanyoInsertado, size_t n, LISTA_CMP cmp);
void lista_recorrer(const Lista* lista, LISTA_ACCION act, void* ctxAct);
int lista_buscar(const Lista* lista, void* consultado, size_t tamanyoConsultado, LISTA_CMP cmp);
int lista_eliminar(Lista* lista, void* eliminado, size_t tamanyoEliminado, LISTA_CMP cmp);

#endif