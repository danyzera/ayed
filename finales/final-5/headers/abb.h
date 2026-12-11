#ifndef ABB_H_INCLUDED
#define ABB_H_INCLUDED

#include <stddef.h>

#define ABB_EXITO           0
#define ABB_MEM             1
#define ABB_DUP             2
#define ABB_ARCH            3
#define ABB_ARGS            4

typedef struct sNodoABB
{
    void* dato;
    size_t tamanyoDato;
    struct sNodoABB *izquierdo,
                    *derecho;
} NodoABB;

typedef NodoABB* ABB;

typedef int (*ABB_CMP)(const void*, const void*);
typedef void (*ABB_TRZ)(void*, char*);
typedef void (*ABB_FMT)(const void*);

void abb_inicializar(ABB* arbol);

int abb_insertar(ABB* arbol, const void* insertado, size_t tamanyoInsertado, ABB_CMP cmp);

/* Quizás me excedí con los parámetros, pero la idea es mantener la primitiva lo más genérica posible, y una forma de lograrlo es parametrizarla. */
int abb_cargarDesdeTextoPreorden(ABB* arbol, ABB_CMP cmp, ABB_TRZ trz, size_t tamanyoDatoLeido, const char* ruta, size_t maxLinea);

size_t abb_nodosNivelN(const ABB* arbol, size_t nivel);

int abb_esCompletoNivelN(const ABB* arbol, size_t* faltantes, size_t nivel);

void abb_visualizar(const ABB* arbol, ABB_FMT fmt);

void abb_liberar(ABB* arbol);

#endif