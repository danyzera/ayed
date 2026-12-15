#ifndef ARBOL_H
#define ARBOL_H

#ifndef TODO_OK
    #define TODO_OK 1
#endif // TODO_OK
#ifndef SIN_MEM
    #define SIN_MEM 2
#endif // SIN_MEM
#ifndef ERROR_ARCHIVO
    #define ERROR_ARCHIVO 3
#endif // ERROR_ARCHIVO
#ifndef DUPLICADO
    #define DUPLICADO 4
#endif // DUPLICADO
#ifndef NO_EXISTE
    #define NO_EXISTE 5
#endif // NO_EXISTE
#ifndef SIN_INICIALIZAR
    #define SIN_INICIALIZAR 6
#endif // SIN_INICIALIZAR

#include <stddef.h>

typedef struct
{
    void *  contenido;
    size_t  tamanyoContenido;
} Elemento;
typedef struct nodoabb NodoABB;
typedef struct nodoabb
{
    Elemento    encapsulado;
    NodoABB     *izquierdo,
                *derecho;
} NodoABB;
typedef NodoABB *ABB;

void    abb_crear(ABB *raiz);
int     abb_insertar(ABB *raiz, const void *insertado, size_t tamanyoInsertado, int (*cmp)(const void *, const void *));
int     abb_rec_insertar(ABB *raiz, const void *insertado, size_t tamanyoInsertado, int (*cmp)(const void*, const void *));
void    abb_recorrerEnOrden(ABB *raiz, void * params, void (*actuar)(void *, size_t, size_t, void *));
void    abb_recorrerEnOrdenInverso(ABB *raiz, void * params, void (*actuar)(void *, size_t, size_t, void *));
void    abb_recorrerPreOrden(ABB *raiz, void * params, void (*actuar)(void *, size_t, size_t, void *));
void    abb_recorrerPosOrden(ABB *raiz, void * params, void (*actuar)(void *, size_t, size_t, void *));
size_t  abb_obtenerAltura(const ABB *raiz);
int     abb_eliminarRaiz(ABB *raiz);
int     abb_eliminar(ABB *raiz, void *clave, int (*cmp)(const void *, const void *));
int     abb_buscar(ABB *raiz, void *clave, size_t tamanyoClave, int (*cmp)(const void *, const void *));
int     abb_cargarDesdeArchivoOrdenado(ABB *raiz, const char * path, size_t tamanyoRegistro, int (*cmp)(const void *, const void *));

/*
int     abb_cargarDesdeDatosOrdenados(ABB *raiz, void *ds, unsigned cantReg, unsigned (*leer)(void **, void *, unsigned, void *params),  void * params);
int     abb_obtenerMayorElementoNoClave(const ABB *raiz, void *destino, size_t tamanyoDestino, int (*cmp)(const void *, const void *));
int     abb_obtenerMenorElementoNoClave(const ABB *raiz, void *destino, size_t tamanyoDestino, int (*cmp)(const void *, const void *));
int     abb_buscarElementoNoClave(const ABB *raiz, const void *dato, size_t tamanyoDato, int (*cmp)(const void *, const void *));
void    abb_eliminarElementoNoClave(ABB *raiz, const void *dato, int (*cmp)(const void *, const void *));
int     abb_cargarDesdeArchivoPreOrden(ABB *raiz, const char *path, size_t tamanyoInformacion, int (*cmp)(const void *, const void *));
int     abb_cargarDesdeDatosPreOrden(ABB *raiz, void *ds, size_t cantidadRegistros, size_t (*leer)(void **, void *, size_t, void *params), int (*cmp)(const void *, const void *), void *params);
*/
int     abb_grabarEnArchivoOrdenado(ABB *raiz, const char *path);
size_t  abb_obtenerCantidadNodos(const ABB *raiz);
size_t  abb_obtenerCantidadNodosHastaNivel(const ABB *raiz, size_t nivel);
/*
int     abb_obtenerMayorElemento(const ABB *raiz, void *destino, size_t tamanyoDestino);
int     abb_obtenerMenorElemento(const ABB *raiz, void *destino, size_t tamanyoDestino);
int     abb_esCompleto(const ABB *raiz);
int     abb_esBalanceado(const ABB *raiz);
int     abb_esAVL(const ABB *raiz);
int     abb_esCompleto2(const ABB *raiz);
int     abb_esBalanceado2(const ABB *raiz);
int     abb_esAVL2(const ABB *raiz);
*/

void    abb_vaciar(ABB *raiz);
void    abb_graficar(const ABB *raiz, void (*imprimirClave)(const void *));

#endif