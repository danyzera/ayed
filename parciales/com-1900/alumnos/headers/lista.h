#ifndef LISTA_H_INCLUDED
#define LISTA_H_INCLUDED

#define LISTA_EXITO         0
#define LISTA_ERR_MEM       1
#define LISTA_ERR_PARAMS    2

#include <stddef.h>

typedef struct nodo Nodo;
typedef struct nodo
{
    void    *dato;
    size_t  tamanyoDato;
    Nodo    *siguiente;
} Nodo;
typedef Nodo *Lista;

int lista_crear(Lista *pl);

int lista_agregarPrincipio(Lista *pl, void *datoInsertado, size_t tamanyoDatoInsertado);
int lista_agregarFinal(Lista *pl, void *datoInsertado, size_t tamanyoDatoInsertado);

int lista_recorrer(Lista *pl, void (*actuar)(void *));

int lista_ssort(Lista *pl, int (*cmp)(const void *, const void *));
int lista_isort(Lista *pl, int (*cmp)(const void *, const void *));

int lista_invertir(Lista *pl);
int lista_rec_invertir(Lista *pl);

int lista_destruir(Lista *pl);

#endif // LISTA_H_INCLUDED