#ifndef LISTA_H_INCLUDED
#define LISTA_H_INCLUDED

#include <stddef.h>

#define LISTA_EXITO         0
#define LISTA_ERR_ARGS      1
#define LISTA_ERR_MEM       2
#define LISTA_ERR_VACIA     3
#define LISTA_ERR_NOEXIST   4

typedef struct sNodoLista
{
    void* dato;
    size_t tamanyoDato;
    struct sNodoLista* siguiente;
} NodoLista;

typedef NodoLista* Lista;

typedef int (*LISTA_CMP)(const void*, const void*);
typedef void (*LISTA_ACM)(void*, const void*);

void lista_inicializar(Lista* lista);

int lista_insertarOrdenadoMergeDuplicados(Lista* lista, const void* insertado, size_t tamanyoInsertado, LISTA_CMP cmp, LISTA_ACM acm);
int lista_sacarPrimero(Lista* lista, void* extraido, size_t tamanyoExtraido);

void lista_destruir(Lista* lista);

#endif