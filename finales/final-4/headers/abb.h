#ifndef ABB_H_INCLUDED
#define ABB_H_INCLUDED

#include <stddef.h>

#define ABB_EXITO               0
#define ABB_ERR_MEM             1
#define ABB_ERR_ARGS            2
#define ABB_ERR_DUP             3
#define ABB_ERR_NOENCONTRADO    4

typedef struct sNodoABB
{
    void*               dato;
    size_t              tamanyoDato;
    struct sNodoABB     *izquierdo,
                        *derecho;
} NodoABB;

typedef NodoABB* ABB;

typedef int (*ABB_CMP)(const void*, const void*);
typedef void (*ABB_FMT)(const void*);

void abb_inicializar(ABB* raiz);

int abb_insertar(ABB* raiz, const void* insertado, size_t tamanyoInsertado, ABB_CMP cmp);

void abb_mostrar(const ABB* raiz, ABB_FMT fmt);

int abb_buscarNoClave(const ABB* raiz, void* extraido, size_t tamanyoExtraido, ABB_CMP cmp);

int abb_buscarNoClaveYMostrarSubarbol(const ABB* raiz, void* extraido, size_t tamanyoExtraido, ABB_CMP cmp, ABB_FMT fmt);

int abb_esVacio(const ABB* raiz);

void abb_destruir(ABB* raiz);

#endif // ABB_H_INCLUDED
