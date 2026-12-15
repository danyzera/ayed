#ifndef LISTA_H_INCLUDED
#define LISTA_H_INCLUDED

#include <stddef.h>

#define LISTA_EXITO         0
#define LISTA_ERR_MEM       1
#define LISTA_ERR_NOEXIST   2
#define LISTA_ERR_INSERT    3

typedef struct nodo Nodo;
typedef struct nodo
{
    void    *dato;
    size_t  tamanyoDato;
    Nodo    *siguiente;
} Nodo;
typedef Nodo *Lista;

typedef int (*Comparador)(const void *, const void *);
typedef void (*Actuador)(void *);
typedef void (*Merger)(void *, const void *);

void lista_crear(Lista *pl);
int lista_buscar(Lista *pl, void *buscado, size_t tamanyoBuscado, Comparador cmp);
int lista_eliminar(Lista *pl, void *clave, size_t tamanyoClave, Comparador cmp);
int lista_insertarLimitadoOrdenado(Lista *pl, const void *insertado, size_t tamanyoInsertado, size_t maximoNodos, Comparador cmp);
int lista_sacarPrimero(Lista *pl, void *extraido, size_t tamanyoExtraido);
void lista_destruir(Lista *pl);

#endif // LISTA_H_INCLUDED