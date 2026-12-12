#ifndef LISTA_H_INCLUDED
#define LISTA_H_INCLUDED

#include <stddef.h>

typedef enum
{
    LISTA_EXITO = 0,
    LISTA_ERR_MEM,
    LISTA_ERR_ARGS,
    LISTA_ERR_VACIA,
    LISTA_ERR_ARCH,
    LISTA_ERR_TRZ
} LISTA_SALIDA;

typedef struct sNodoDoble
{
    void                *dato;
    size_t              tamanyoDato;
    struct sNodoDoble   *anterior,
                        *siguiente;
} NodoDoble;

typedef NodoDoble* Lista;

typedef int (*LISTA_TRZ)(void*, char*);
typedef int (*LISTA_CMP)(const void*, const void*);
typedef void (*LISTA_FMT)(const void*, void*);
typedef void (*LISTA_ACUM)(void*, const void*);
typedef int (*LISTA_FTR)(const void*, void*);

void lista_inicializar(Lista* lista);

int lista_insertarFinal(Lista* lista, const void* insertado, size_t tamanyoInsertado);

int lista_cargarDesdeTxt(Lista* lista, size_t tamanyoRegistro, size_t maxLinea, LISTA_TRZ tz, const char* ruta);

void lista_mostrar(const Lista* lista, LISTA_FMT fm, void* ctxFmt);

void lista_condensarDuplicados(Lista* lista, LISTA_CMP cmp, LISTA_ACUM acum);

void lista_reduce(Lista* lista, void* destino, LISTA_ACUM acum);

int lista_filtrarEn(Lista* dest, const Lista* src, LISTA_FTR ftr, void* ctxFtr);

void lista_destruir(Lista* lista);

#endif