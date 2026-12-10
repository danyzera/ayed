#include <abb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX(n,m)((n)>(m)?(n):(m))
#define MIN(n,m)((n)<(m)?(n):(m))

static int _asignar(NodoABB** n, size_t tamanyo)
{
    *n = malloc(sizeof(NodoABB));
    if ( !*n )
    {
        return 0;
    }
    (*n)->dato = malloc(tamanyo);
    if ( !(*n)->dato )
    {
        free(*n);
        return 0;
    }

    return 1;
}

void abb_inicializar(ABB* raiz)
{
    if ( !raiz )
    {
        return;
    }

    *raiz = NULL;
}

int abb_insertar(ABB* raiz, const void* insertado, size_t tamanyoInsertado, ABB_CMP cmp)
{
    NodoABB* nuevo;
    int comparacion;

    if ( !raiz || !insertado || !tamanyoInsertado || !cmp )
    {
        return ABB_ERR_ARGS;
    }

    while ( *raiz )
    {
        if ( ( comparacion = cmp(insertado, (*raiz)->dato) ) == 0 )
        {
            return ABB_ERR_DUP;
        }
        else if ( comparacion > 0 )
        {
            raiz = &(*raiz)->derecho;
        }
        else
        {
            raiz = &(*raiz)->izquierdo;
        }
    }

    if ( !_asignar(&nuevo, tamanyoInsertado) )
    {
        return ABB_ERR_MEM;
    }

    memcpy(nuevo->dato, insertado, tamanyoInsertado);
    nuevo->tamanyoDato = tamanyoInsertado;

    nuevo->izquierdo = NULL;
    nuevo->derecho = NULL;

    *raiz = nuevo;

    return ABB_EXITO;
}

size_t abb_altura(const ABB* raiz)
{
    if ( !*raiz )
    {
        return 0;
    }

    return MAX( abb_altura(&(*raiz)->izquierdo), abb_altura(&(*raiz)->derecho) ) + 1;
}

static void abb_mostrarHorizontal(const ABB* raiz, size_t cantidadTabsNivelCero, ABB_FMT fmt)
{
    size_t i;

    if ( !*raiz || !fmt )
    {
        return;
    }

    abb_mostrarHorizontal(&(*raiz)->derecho, cantidadTabsNivelCero + 1, fmt);
    for ( i = 0 ; i < cantidadTabsNivelCero ; i++ )
    {
        printf("\t");
    }
    fmt((*raiz)->dato);
    printf("\n");
    abb_mostrarHorizontal(&(*raiz)->izquierdo, cantidadTabsNivelCero + 1, fmt);
}

void abb_mostrar(const ABB* raiz, ABB_FMT fmt)
{
    if ( !raiz || !fmt )
    {
        return;
    }

    if ( !*raiz )
    {
        printf("(vacio)\n");
        return;
    }

    abb_mostrarHorizontal(raiz, 0, fmt);
}

/**
* Se queda con la primer aparición.
* Esto hace que no siempre haya que recorrer todo el árbol, completo.
*/

static ABB* abb_buscarNodoNoClave(const ABB* raiz, void* extraido, ABB_CMP cmp)
{
    ABB* buscado;

    if ( !*raiz )
    {
        return NULL;
    }

    if ( cmp(extraido, (*raiz)->dato) == 0 )
    {
        return (ABB*)raiz;
    }

    buscado = abb_buscarNodoNoClave(&(*raiz)->derecho, extraido, cmp);
    return buscado ? buscado : abb_buscarNodoNoClave(&(*raiz)->izquierdo, extraido, cmp);
}

int abb_buscarNoClave(const ABB* raiz, void* extraido, size_t tamanyoExtraido, ABB_CMP cmp)
{
    ABB* encontrado;

    if ( ( encontrado = abb_buscarNodoNoClave(raiz, extraido, cmp) ) == NULL )
    {
        return ABB_ERR_NOENCONTRADO;
    }

    memcpy(extraido, (*encontrado)->dato, MIN(tamanyoExtraido, (*encontrado)->tamanyoDato));

    return ABB_EXITO;
}

int abb_buscarNoClaveYMostrarSubarbol(const ABB* raiz, void* extraido, size_t tamanyoExtraido, ABB_CMP cmp, ABB_FMT fmt)
{
    ABB* encontrado;

    if ( ( encontrado = abb_buscarNodoNoClave(raiz, extraido, cmp) ) == NULL )
    {
        return ABB_ERR_NOENCONTRADO;
    }

    memcpy(extraido, (*encontrado)->dato, MIN(tamanyoExtraido, (*encontrado)->tamanyoDato));

    abb_mostrar(encontrado, fmt);

    return ABB_EXITO;
}

int abb_esVacio(const ABB* raiz)
{
    if ( !raiz )
    {
        return 1;
    }

    return *raiz == NULL;
}

void abb_destruir(ABB* raiz)
{
    if ( !raiz || !*raiz )
    {
        return;
    }

    abb_destruir(&(*raiz)->izquierdo);
    abb_destruir(&(*raiz)->derecho);

    free((*raiz)->dato);
    free(*raiz);
}
