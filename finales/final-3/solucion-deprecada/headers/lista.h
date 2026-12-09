#ifndef LISTA_H_INCLUDED
#define LISTA_H_INCLUDED

#include <stddef.h>

#define LISTA_EXITO         0
#define LISTA_ERR_LLENA     1
#define LISTA_ERR_VACIA     2
#define LISTA_ERR_PARAMS    3
#define LISTA_ERR_NOEXIST   4

typedef struct sNodo
{
    void*           dato;
    size_t          tamanyoDato;
    struct sNodo*   anterior;
    struct sNodo*   siguiente;
} Nodo;

typedef Nodo* Lista;

typedef int (*LISTA_CMP)(const void*, const void*);

void lista_inicializar(Lista* pl);

int lista_prepend(Lista* pl, const void* insertado, size_t tamanyoInsertado);
int lista_insertarOrdenado(Lista* pl, const void* insertado, size_t tamanyoInsertado, LISTA_CMP cmp);
int lista_primeraAparicionOrdenado(Lista* pl, void* clave, size_t tamanyoClave, LISTA_CMP cmp);

int lista_sacarActual(Lista* pl, void* extraido, size_t tamanyoExtraido);
int lista_sacarPrimero(Lista* pl, void* extraido, size_t tamanyoExtraido);

int lista_verActual(const Lista* pl, void* consultado, size_t tamanyoConsultado);

int lista_isEmpty(const Lista* pl);

void lista_destruir(Lista* pl);

#endif