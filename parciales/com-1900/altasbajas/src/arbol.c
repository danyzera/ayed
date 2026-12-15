#include "../headers/arbol.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX(n,m) ((n)>(m)?(n):(m))
#define MIN(n,m) ((n)<(m)?(n):(m))

void abb_crear(ABB *raiz)
{
    *raiz = NULL;
}

int abb_insertar(ABB *raiz, const void *insertado, size_t tamanyoInsertado, int (*cmp)(const void *, const void *))
{
    NodoABB *nuevo;
    int comparativa;

    while ( *raiz )
    {
        if ( ( comparativa = cmp( insertado, (*raiz)->encapsulado.contenido ) ) > 0 )
            raiz = &(*raiz)->derecho;
        else if ( comparativa < 0 )
            raiz = &(*raiz)->izquierdo;
        else return DUPLICADO;
    }

    nuevo = malloc( sizeof(NodoABB) );
    if ( !nuevo ) return SIN_MEM;
    nuevo->encapsulado.contenido = malloc ( tamanyoInsertado );
    if ( !nuevo->encapsulado.contenido ) { free( nuevo ); return SIN_MEM; }

    memcpy( nuevo->encapsulado.contenido, insertado, tamanyoInsertado );
    nuevo->encapsulado.tamanyoContenido = tamanyoInsertado;

    nuevo->izquierdo = NULL;
    nuevo->derecho = NULL;

    *raiz = nuevo;

    return TODO_OK;
}

int abb_rec_insertar(ABB *raiz, const void *insertado, size_t tamanyoInsertado, int (*cmp)(const void*, const void *))
{
    NodoABB *nuevo;
    int comparativa;

    while ( *raiz )
    {
        if ( ( comparativa = cmp( insertado, (*raiz)->encapsulado.contenido ) ) > 0 )
            abb_rec_insertar( &(*raiz)->derecho, insertado, tamanyoInsertado, cmp );
        else if ( comparativa < 0 )
            abb_rec_insertar( &(*raiz)->izquierdo, insertado, tamanyoInsertado, cmp );
        else return DUPLICADO;
    }

    nuevo = malloc( sizeof(NodoABB) );
    if ( !nuevo ) return SIN_MEM;
    nuevo->encapsulado.contenido = malloc ( tamanyoInsertado );
    if ( !nuevo->encapsulado.contenido ) { free( nuevo ); return SIN_MEM; }

    memcpy( nuevo->encapsulado.contenido, insertado, tamanyoInsertado );
    nuevo->encapsulado.tamanyoContenido = tamanyoInsertado;

    nuevo->izquierdo = NULL;
    nuevo->derecho = NULL;

    *raiz = nuevo;

    return TODO_OK;
}

void __abb_recorrerEnOrden(ABB *raiz, void * params, void (*actuar)(void *, size_t, size_t, void*), size_t nivel)
{
    if ( !*raiz ) return;
    __abb_recorrerEnOrden( &(*raiz)->izquierdo, params, actuar, nivel+1 );
    actuar( (*raiz)->encapsulado.contenido, (*raiz)->encapsulado.tamanyoContenido, nivel, params );
    __abb_recorrerEnOrden( &(*raiz)->derecho, params, actuar, nivel+1 );
}

void abb_recorrerEnOrden(ABB *raiz, void * params, void (*actuar)(void *, size_t, size_t, void *))
{
    __abb_recorrerEnOrden( raiz, params, actuar, 0 );
}

void __abb_recorrerEnOrdenInverso(ABB *raiz, void * params, void (*actuar)(void *, size_t, size_t, void*), size_t nivel)
{
    if ( !*raiz ) return;
    __abb_recorrerEnOrdenInverso( &(*raiz)->derecho, params, actuar, nivel+1 );
    actuar( (*raiz)->encapsulado.contenido, (*raiz)->encapsulado.tamanyoContenido, nivel, params );
    __abb_recorrerEnOrdenInverso( &(*raiz)->izquierdo, params, actuar, nivel+1 );
}

void abb_recorrerEnOrdenInverso(ABB *raiz, void * params, void (*actuar)(void *, size_t, size_t, void *))
{
    __abb_recorrerEnOrdenInverso( raiz, params, actuar, 0 );
}

void __abb_recorrerPreOrden(ABB *raiz, void * params, void (*actuar)(void *, size_t, size_t, void*), size_t nivel)
{
    if ( !*raiz ) return;
    actuar( (*raiz)->encapsulado.contenido, (*raiz)->encapsulado.tamanyoContenido, nivel, params );
    __abb_recorrerPreOrden( &(*raiz)->izquierdo, params, actuar, nivel+1 );
    __abb_recorrerPreOrden( &(*raiz)->derecho, params, actuar, nivel+1 );
}

void abb_recorrerPreOrden(ABB *raiz, void * params, void (*actuar)(void *, size_t, size_t, void *))
{
    __abb_recorrerPreOrden( raiz, params, actuar, 0 );
}

void __abb_recorrerPosOrden(ABB *raiz, void * params, void (*actuar)(void *, size_t, size_t, void *), size_t nivel)
{
    if ( !*raiz ) return;
    __abb_recorrerPosOrden( &(*raiz)->izquierdo, params, actuar, nivel+1 );
    __abb_recorrerPosOrden( &(*raiz)->derecho, params, actuar, nivel+1 );
    actuar( (*raiz)->encapsulado.contenido, (*raiz)->encapsulado.tamanyoContenido, nivel, params );
}

void abb_recorrerPosOrden(ABB *raiz, void * params, void (*actuar)(void *, size_t, size_t, void *))
{
    __abb_recorrerPosOrden( raiz, params, actuar, 0 );
}

ABB* __abb_buscarMinimoNodo(ABB* raiz)
{
    if ( !raiz || !*raiz )
        return NULL;

    while ( (*raiz)->izquierdo )
        raiz = &(*raiz)->izquierdo;

    return raiz;
}

ABB* __abb_buscarMaximoNodo(ABB* raiz)
{
    if ( !raiz || !*raiz )
        return NULL;

    while ( (*raiz)->derecho )
        raiz = &(*raiz)->derecho;

    return raiz;
}

size_t abb_obtenerAltura(const ABB *raiz)
{
    if ( !raiz || !*raiz ) return 0;
    return MAX( abb_obtenerAltura( &(*raiz)->izquierdo ), abb_obtenerAltura( &(*raiz)->derecho ) ) + 1 ;
}

int abb_eliminarRaiz(ABB *raiz)
{
    ABB* reemplazante;
    NodoABB* eliminado;

    if ( !*raiz )
        return NO_EXISTE;

    free( (*raiz)->encapsulado.contenido );

    if ( !(*raiz)->izquierdo && !(*raiz)->derecho )
    {
        free( *raiz );
        *raiz = NULL;
        return TODO_OK;
    }

    reemplazante =
        abb_obtenerAltura( &(*raiz)->izquierdo ) > abb_obtenerAltura( &(*raiz)->derecho )
        ? __abb_buscarMaximoNodo( &(*raiz)->izquierdo )
        : __abb_buscarMinimoNodo( &(*raiz)->derecho );

    eliminado = *reemplazante;

    (*raiz)->encapsulado.contenido = eliminado->encapsulado.contenido;
    (*raiz)->encapsulado.tamanyoContenido = eliminado->encapsulado.tamanyoContenido;

    *reemplazante = eliminado->izquierdo ? eliminado->izquierdo : eliminado->derecho;

    free( eliminado );
    return TODO_OK;
}

/* Voy a empezar a comentar algunas implementaciones porque me queda mas clara la idea */
/* Impl recursiva de buscar un nodo */
/* Retorna un puntero al subarbol cuya raiz contiene la clave */
/* Caso base two-way: o la raiz es vacia (por ejemplo se llego a un hijo inexistente de una hoja), o se encontro la clave */
/* Caso recursivo tambien two-way: o por izquierda, o por derecha */

ABB* __abb_buscarNodo(ABB* raiz, const void* clave, int (*cmp)(const void *, const void *))
{
    int comparativa;

    if ( !*raiz )
        return NULL;

    comparativa = cmp( clave, (*raiz)->encapsulado.contenido );

    if ( comparativa == 0 )
        return raiz;
    else if ( comparativa < 0 )
        return __abb_buscarNodo( &(*raiz)->izquierdo, clave, cmp );
    else
        return __abb_buscarNodo( &(*raiz)->derecho, clave, cmp );
}

int abb_eliminar(ABB *raiz, void *clave, int (*cmp)(const void *, const void *))
{
    ABB *nodoAEliminar;

    nodoAEliminar = __abb_buscarNodo( raiz, clave, cmp );

    if ( !nodoAEliminar )
        return NO_EXISTE;

    return abb_eliminarRaiz( nodoAEliminar );
}

int abb_buscar(ABB *raiz, void *clave, size_t tamanyoClave, int (*cmp)(const void *, const void *))
{
    ABB *nodoEncontrado;

    nodoEncontrado = __abb_buscarNodo( raiz, clave, cmp );
    if ( !nodoEncontrado )
        return NO_EXISTE;

    memcpy( clave, (*nodoEncontrado)->encapsulado.contenido, MIN(tamanyoClave, (*nodoEncontrado)->encapsulado.tamanyoContenido) );

    return TODO_OK;
}

int __abb_rec_cargarDesdeArchivoOrdenado(ABB *raiz, FILE *src, size_t tamanyoRegistro, size_t inferior, size_t superior, int (*cmp)(const void *, const void *))
{
    size_t medio;
    void *registro;
    int resultado;

    if ( inferior >= superior )
        return TODO_OK;

    medio = ( inferior + superior ) / 2;

    registro = malloc( tamanyoRegistro );
    if ( !registro ) return SIN_MEM;

    fseek( src, medio * tamanyoRegistro, SEEK_SET );
    fread( registro, tamanyoRegistro, 1, src );

    resultado = abb_insertar( raiz, registro, tamanyoRegistro, cmp );

    free( registro );

    if ( resultado != TODO_OK ) return resultado;

    resultado = __abb_rec_cargarDesdeArchivoOrdenado( raiz, src, tamanyoRegistro, inferior, medio, cmp );
    if ( resultado != TODO_OK ) return resultado;
    
    resultado = __abb_rec_cargarDesdeArchivoOrdenado( raiz, src, tamanyoRegistro, medio + 1, superior, cmp );
    if ( resultado != TODO_OK ) return resultado;

    return TODO_OK;
}

int __abb_cargarDesdeArchivoOrdenado(ABB *raiz, FILE *src, size_t tamanyoRegistro, int (*cmp)(const void *, const void *))
{
    fseek( src, 0, SEEK_END );
    return __abb_rec_cargarDesdeArchivoOrdenado( raiz, src, tamanyoRegistro, 0, ftell( src ) / tamanyoRegistro, cmp );
}

int abb_cargarDesdeArchivoOrdenado(ABB *raiz, const char * path, size_t tamanyoRegistro, int (*cmp)(const void *, const void *))
{
    FILE *src;
    int resultado;

    src = fopen( path, "rb" );
    if ( !src ) return ERROR_ARCHIVO;

    resultado = __abb_cargarDesdeArchivoOrdenado( raiz, src, tamanyoRegistro, cmp );

    fclose( src );
    return resultado;
}

/*
int abb_cargarDesdeDatosOrdenados(ABB *raiz, void *ds, unsigned cantReg, unsigned (*leer)(void **, void *, unsigned, void *params),  void * params)
{
    return 1;
}

int abb_obtenerMayorElementoNoClave(const ABB *raiz, void *destino, size_t tamanyoDestino, int (*cmp)(const void *, const void *))
{
    return 1;
}

int abb_obtenerMenorElementoNoClave(const ABB *raiz, void *destino, size_t tamanyoDestino, int (*cmp)(const void *, const void *))
{
    return 1;
}

int abb_buscarElementoNoClave(const ABB *raiz, const void *dato, size_t tamanyoDato, int (*cmp)(const void *, const void *))
{
    return 1;
}

void abb_eliminarElementoNoClave(ABB *raiz, const void *dato, int (*cmp)(const void *, const void *))
{
    return 1;
}

int abb_cargarDesdeArchivoPreOrden(ABB *raiz, const char *path, size_t tamanyoInformacion, int (*cmp)(const void *, const void *))
{
    return 1;
}

int abb_cargarDesdeDatosPreOrden(ABB *raiz, void *ds, size_t cantidadRegistros, size_t (*leer)(void **, void *, size_t, void *params), int (*cmp)(const void *, const void *), void *params)
{
    return 1;
}
*/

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
    if ( !persistenciaArbol ) return ERROR_ARCHIVO;

    __abb_grabarEnArchivoOrdenado( raiz, persistenciaArbol );

    fclose ( persistenciaArbol );

    return TODO_OK;
}

size_t abb_obtenerCantidadNodos(const ABB *raiz)
{
    if ( !*raiz ) return 0;
    return 1 + abb_obtenerCantidadNodos( &(*raiz)->izquierdo ) + abb_obtenerCantidadNodos( &(*raiz)->derecho ) ;
}

size_t abb_obtenerCantidadNodosHastaNivel(const ABB *raiz, size_t nivel)
{
    if ( !*raiz ) return 0;
    if ( nivel == 0 ) return 1;
    return 1 + abb_obtenerCantidadNodosHastaNivel( &(*raiz)->izquierdo, nivel - 1 ) + abb_obtenerCantidadNodosHastaNivel( &(*raiz)->derecho, nivel - 1 );
}

/*
int abb_obtenerMayorElemento(const ABB *raiz, void *destino, size_t tamanyoDestino)
{
    return 1;
}

int abb_obtenerMenorElemento(const ABB *raiz, void *destino, size_t tamanyoDestino)
{
    return 1;
}

int abb_esCompleto(const ABB *raiz)
{
    return 1;
}

int abb_esBalanceado(const ABB *raiz)
{
    return 1;
}

int abb_esAVL(const ABB *raiz)
{
    return 1;
}

int abb_esCompleto2(const ABB *raiz)
{
    return 1;
}

int abb_esBalanceado2(const ABB *raiz)
{
    return 1;
}

int abb_esAVL2(const ABB *raiz)
{
    return 1;
}
*/

void abb_vaciar(ABB *raiz)
{
    if ( !*raiz ) return;
    abb_vaciar( &(*raiz)->izquierdo );
    abb_vaciar( &(*raiz)->derecho );
    free( (*raiz)->encapsulado.contenido );
    free( *raiz );

    *raiz = NULL;
}

void __abb_imprimirHorizontal(
    const ABB *raiz,
    size_t nivel,
    void (*imprimirClave)(const void *)
)
{
    size_t i;

    if (!*raiz)
        return;

    __abb_imprimirHorizontal(
        &(*raiz)->derecho,
        nivel + 1,
        imprimirClave
    );

    for (i = 0; i < nivel; i++)
        printf("    ");

    imprimirClave((*raiz)->encapsulado.contenido);
    putchar('\n');

    __abb_imprimirHorizontal(
        &(*raiz)->izquierdo,
        nivel + 1,
        imprimirClave
    );
}

void abb_graficar(const ABB *raiz, void (*imprimirClave)(const void *))
{
    if (!raiz || !imprimirClave) return;

    if ( !*raiz )
    {
        printf("(arbol vacio)\n");
        return;
    }

    __abb_imprimirHorizontal( raiz, 0, imprimirClave );
}