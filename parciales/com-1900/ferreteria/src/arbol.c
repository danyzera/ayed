#include "../headers/arbol.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN(n,m) ((n)<(m)?(n):(m))

void abb_inicializar(ABB *raiz)
{
    *raiz = NULL;
}

int abb_insertar(ABB *raiz, const void *insertado, size_t tamanyoInsertado, ABB_CMP cmp)
{
    NodoABB *nuevo;
    int resultado;
    
    if ( !raiz || !insertado || tamanyoInsertado == 0 || !cmp ) return ABB_ERR_PARAM;

    while ( *raiz )
    {
        resultado = cmp( insertado, (*raiz)->encapsulado.contenido );
        if ( resultado == 0 ) return ABB_DUP;
        else if ( resultado < 0 ) raiz = &(*raiz)->izquierdo;
        else raiz = &(*raiz)->derecho;
    }

    nuevo = malloc( sizeof(NodoABB) );
    if ( !nuevo ) return ABB_SIN_MEM;
    nuevo->encapsulado.contenido = malloc( tamanyoInsertado );
    if ( !nuevo->encapsulado.contenido ) { free( nuevo ); return ABB_SIN_MEM; }

    memcpy(nuevo->encapsulado.contenido, insertado, tamanyoInsertado);
    nuevo->encapsulado.tamanyoContenido = tamanyoInsertado;

    nuevo->izquierdo = NULL;
    nuevo->derecho = NULL;
    *raiz = nuevo;

    return ABB_TODO_OK;
}

int abb_buscar(ABB *raiz, void *buscado, size_t tamanyoBuscado, ABB_CMP cmp)
{
    int resultado;

    if ( !raiz || !buscado || tamanyoBuscado == 0 || !cmp ) return ABB_ERR_PARAM;

    while ( *raiz )
    {
        resultado = cmp( buscado, (*raiz)->encapsulado.contenido );
        if ( resultado == 0 )
        {
            memcpy(buscado, (*raiz)->encapsulado.contenido, MIN(tamanyoBuscado, (*raiz)->encapsulado.tamanyoContenido));
            return ABB_TODO_OK;
        }

        else if ( resultado < 0 ) raiz = &(*raiz)->izquierdo;
        else raiz = &(*raiz)->derecho;
    }

    return ABB_ERR_ARCH;
}

void __abb_recorrerEnOrden(ABB *raiz, void * params, ABB_ACT actuar, size_t nivel)
{
    if ( !*raiz ) return;
    __abb_recorrerEnOrden( &(*raiz)->izquierdo, params, actuar, nivel+1 );
    actuar( (*raiz)->encapsulado.contenido, (*raiz)->encapsulado.tamanyoContenido, nivel, params );
    __abb_recorrerEnOrden( &(*raiz)->derecho, params, actuar, nivel+1 );
}

void abb_recorrerEnOrden(ABB *raiz, void * params, ABB_ACT actuar)
{
    __abb_recorrerEnOrden( raiz, params, actuar, 0 );
}

int __abb_cargarDesdeArchivoDesordenado(ABB *raiz, FILE *desordenadoBinarioAbierto, size_t tamanyoRegistro, ABB_CMP cmp)
{
    void *registro;
    int resultado;

    registro = malloc ( tamanyoRegistro );
    if ( !registro ) return ABB_SIN_MEM;

    rewind( desordenadoBinarioAbierto );
    while ( ( resultado = fread(registro, tamanyoRegistro, 1, desordenadoBinarioAbierto) ) )
    {
        if ( resultado != 1 )
        {
            free( registro );
            return ABB_ERR_ARCH;
        }

        resultado = abb_insertar(raiz, registro, tamanyoRegistro, cmp);
        if ( resultado != ABB_TODO_OK )
        {
            free( registro );
            return resultado;
        }
    }

    free( registro );
    return ABB_TODO_OK;
}

int abb_cargarDesdeArchivoDesordenado(ABB *raiz, const char *path, size_t tamanyoRegistro, ABB_CMP cmp)
{
    FILE *desordenadoBinarioAbierto;
    int resultado;

    if ( !raiz || *raiz || !path || tamanyoRegistro == 0 || !cmp ) return ABB_ERR_PARAM;

    desordenadoBinarioAbierto = fopen( path, "rb" );
    if ( !desordenadoBinarioAbierto ) return ABB_ERR_ARCH;

    resultado = __abb_cargarDesdeArchivoDesordenado(raiz, desordenadoBinarioAbierto, tamanyoRegistro, cmp);

    fclose ( desordenadoBinarioAbierto );

    return resultado;
}

void __abb_grabarRegistroBinario(void * elemento, size_t tamanyoElemento, size_t nivel, void *params)
{
    (void)nivel;
    fwrite(elemento, tamanyoElemento, 1, params);
}

void __abb_grabarEnArchivoOrdenado(ABB *raiz, FILE *persistenciaArbol)
{
    rewind( persistenciaArbol );
    abb_recorrerEnOrden( raiz, persistenciaArbol, __abb_grabarRegistroBinario );
}

int abb_grabarEnArchivoOrdenado(ABB *raiz, const char *path)
{
    FILE *persistenciaArbol;

    persistenciaArbol = fopen( path, "wb" );
    if ( !persistenciaArbol ) return ABB_ERR_ARCH;

    __abb_grabarEnArchivoOrdenado( raiz, persistenciaArbol );

    fclose ( persistenciaArbol );

    return ABB_TODO_OK;
}

void abb_destruir(ABB *raiz)
{
    if ( !raiz || !*raiz ) return;

    abb_destruir( &(*raiz)->izquierdo );
    abb_destruir( &(*raiz)->derecho );
    free( (*raiz)->encapsulado.contenido );
    free( *raiz );

    *raiz = NULL;
}