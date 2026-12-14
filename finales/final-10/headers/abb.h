#ifndef ABB_H_INCLUDED
#define ABB_H_INCLUDED

#include <stddef.h>

typedef enum
{
    ABB_EXITO = 0,
    ABB_ERR_ARGS,
    ABB_ERR_DUP,
    ABB_ERR_MEM
} ABB_SALIDA;

typedef struct sNodoABB
{
    void            *dato;
    size_t          tamanyoDato;
    struct sNodoABB *izquierdo,
                    *derecho;
} NodoABB;

typedef NodoABB* ABB;

typedef int (*ABB_CMP)(const void*, const void*);
typedef void (*ABB_FMT)(const void*);
typedef void (*ABB_ACT)(void*, void*);

void abb_inicializar(ABB* arbol);

int abb_insertar(ABB* arbol, const void* insertado, size_t tamanyoInsertado, ABB_CMP cmp);

void abb_mostrar(const ABB* arbol, ABB_FMT fmt);

void abb_inorden(ABB* arbol, ABB_ACT act, void* ctx);

void abb_destruir(ABB* arbol);

#endif // ABB_H_INCLUDED
