#ifndef ARBOL_H
#define ARBOL_H

#include <stddef.h>

#define ABB_TODO_OK         0
#define ABB_SIN_MEM         1
#define ABB_ERR_ARCH        2
#define ABB_ERR_PARAM       3
#define ABB_DUP             4

typedef struct
{
    void *contenido;
    size_t tamanyoContenido;
} Objeto;
typedef struct nodoabb NodoABB;
typedef struct nodoabb
{
    Objeto  encapsulado;
    NodoABB *izquierdo,
            *derecho;
} NodoABB;
typedef NodoABB *ABB;

typedef int (*ABB_CMP)(const void *, const void *);
typedef void (*ABB_ACT)(void *, size_t, size_t, void *);

void abb_inicializar(ABB *raiz);
int abb_insertar(ABB *raiz, const void *insertado, size_t tamanyoInsertado, ABB_CMP cmp);
int abb_buscar(ABB *raiz, void *buscado, size_t tamanyoBuscado, ABB_CMP cmp);
void abb_recorrerEnOrden(ABB *raiz, void * params, ABB_ACT actuar);
int abb_cargarDesdeArchivoDesordenado(ABB *raiz, const char *path, size_t tamanyoRegistro, ABB_CMP cmp);
int abb_grabarEnArchivoOrdenado(ABB *raiz, const char *path);
void abb_destruir(ABB *raiz);

#endif