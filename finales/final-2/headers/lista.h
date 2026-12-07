#ifndef LISTA_H_INCLUDED
#define LISTA_H_INCLUDED

#include <stddef.h>

#define LISTA_EXITO         0
#define LISTA_ERR_LLENA     1
#define LISTA_ERR_VACIA     2
#define LISTA_ERR_PARAMS    3

typedef struct sNodoLista
{
    void*               dato;
    size_t              tamanyoDato;
    struct sNodoLista*  siguiente;
} NodoLista;

typedef NodoLista* Lista;

typedef int (*LISTA_CMP)(const void*, const void*);

void lista_inicializar(Lista* head);

int lista_insertarOrdenado(Lista* head, const void* insertado, size_t tamanyoInsertado, LISTA_CMP cmp);
int lista_sacarPrimero(Lista* head, void* extraido, size_t tamanyoExtraido);
int lista_verPrimero(const Lista* head, void* consultado, size_t tamanyoConsultado);

void lista_destruir(Lista* head);

#endif