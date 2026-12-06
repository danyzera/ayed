#ifndef LISTA_H_INCLUDED
#define LISTA_H_INCLUDED

#include <stddef.h>

#define LISTA_EXITO         0
#define LISTA_LLENA         1
#define LISTA_VACIA         2
#define LISTA_PARAMS        3
#define LISTA_DUPLICADO     4

typedef struct nodo
{
    void            *dato;
    size_t          tamanyoDato;
    struct nodo     *siguiente;
} Nodo;

typedef Nodo *Lista;

typedef int (*LISTA_CMP)(const void*, const void*);
typedef void (*LISTA_FMT)(const void*);

void lista_inicializar(Lista* head);

int lista_insertarOrdenado(Lista* head, const void* insertado, size_t tamanyoInsertado, LISTA_CMP cmp);

int lista_mostrar(const Lista* head, LISTA_FMT fmt);
int lista_mostrarInverso(const Lista* head, LISTA_FMT fmt);

void lista_destruir(Lista* head);

#endif