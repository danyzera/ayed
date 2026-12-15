#ifndef LISTA_H_INCLUDED
#define LISTA_H_INCLUDED

#include <stddef.h>

#define LISTA_EXITO         0
#define LISTA_ERR_MEM       1
#define LISTA_ERR_PARAMS    2
#define LISTA_VACIA         3

typedef struct snodo Nodo;
typedef struct snodo
{
    void    *dato;
    size_t  tamanyoDato;
    Nodo    *siguiente;
} Nodo;
typedef Nodo *Lista;

int lista_crear(Lista *pl);
int lista_insertarOrdenado(Lista *pl, const void *insertado, size_t tamanyoInsertado,
    int (*cmp)(const void *, const void *));
int lista_sacarPrimero(Lista *pl, void *extraido, size_t tamanyoExtraido);
int lista_map(Lista *pl,
    void (*funcion)(void *));
int lista_condensarDuplicados(Lista *pl,
    int (*cmp)(const void *, const void *), void (*condensar)(void *, const void *));
int lista_condensarDuplicadosListaOrdenada(Lista *pl,
    int (*cmp)(const void *, const void *), void (*condensar)(void *, const void *) );
int lista_filtrarEn(const Lista *pl, Lista *pf,
    int (*filtro)(const void *, const void *), const void *contexto);
int lista_destruir(Lista *pl);

#endif