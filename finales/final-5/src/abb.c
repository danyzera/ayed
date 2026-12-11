#include <abb.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fabricarNodo(NodoABB** nuevo, const void* dato, size_t tamanyo)
{
    *nuevo = malloc(sizeof(**nuevo));
    if ( !*nuevo )
    {
        return 0;
    }
    (*nuevo)->dato = malloc(tamanyo);
    if ( !(*nuevo)->dato )
    {
        free(*nuevo);
        return 0;
    }

    memcpy((*nuevo)->dato, dato, tamanyo);
    (*nuevo)->tamanyoDato = tamanyo;

    (*nuevo)->izquierdo = NULL;
    (*nuevo)->derecho = NULL;

    return 1;
}

void abb_inicializar(ABB* arbol)
{
    if ( !arbol )
    {
        return;
    }

    *arbol = NULL;
}

int abb_insertar(ABB* arbol, const void* insertado, size_t tamanyoInsertado, ABB_CMP cmp)
{
    NodoABB* nuevo;
    int resultadoComparacion;

    if ( !arbol || !insertado || !tamanyoInsertado )
    {
        return ABB_ARGS;
    }

    if ( !*arbol )
    {
        if ( !fabricarNodo(&nuevo, insertado, tamanyoInsertado) )
        {
            return ABB_MEM;
        }

        *arbol = nuevo;

        return ABB_EXITO;
    }
    else if ( ( resultadoComparacion = cmp(insertado, (*arbol)->dato) ) == 0 )
    {
        return ABB_DUP;
    }
    else if ( resultadoComparacion > 0 )
    {
        return abb_insertar(&(*arbol)->derecho, insertado, tamanyoInsertado, cmp);
    }
    else
    {
        return abb_insertar(&(*arbol)->izquierdo, insertado, tamanyoInsertado, cmp);
    }
}

/* Asume un registro por linea. */
int abb_cargarDesdeTextoPreorden(ABB* arbol, ABB_CMP cmp, ABB_TRZ trz, size_t tamanyoDatoLeido, const char* ruta, size_t maxLinea)
{
    FILE    *src;
    void    *registro,
            *linea;
    size_t  posicionSaltoLinea;
    int     resultado;

    if ( !arbol || *arbol || !cmp || !trz || !maxLinea || !tamanyoDatoLeido || !ruta )
    {
        return ABB_ARGS;
    }

    src = fopen(ruta, "rt");
    if ( !src )
    {
        return ABB_ARCH;
    }

    registro = malloc(tamanyoDatoLeido);
    if ( !registro )
    {
        fclose(src);
        return ABB_MEM;
    }

    linea = malloc(maxLinea);
    if ( !linea )
    {
        free(registro);
        fclose(src);
        return ABB_MEM;
    }

    while ( fgets(linea, maxLinea, src) )
    {
        posicionSaltoLinea = strcspn((char*)linea, "\r\n");
        *( (char*)linea + posicionSaltoLinea ) = '\0';

        trz(registro, linea);
        if ( ( resultado = abb_insertar(arbol, registro, tamanyoDatoLeido, cmp) ) != ABB_EXITO )
        {
            free(linea);
            free(registro);
            fclose(src);

            return resultado;
        }
    }

    free(linea);
    free(registro);
    fclose(src);

    return ABB_EXITO;
}

static void abb_imprimirHorizontalTabulado(const ABB* arbol, size_t tabulacionesNivelCero, ABB_FMT fmt)
{
    size_t i;

    if ( !arbol || !fmt )
    {
        return;
    }

    if ( !*arbol )
    {
        return;
    }

    abb_imprimirHorizontalTabulado(&(*arbol)->derecho, tabulacionesNivelCero + 1, fmt);
    for ( i = 0 ; i < tabulacionesNivelCero ; i++)
    {
        printf("\t");
    }
    fmt((*arbol)->dato);
    printf("\n");
    abb_imprimirHorizontalTabulado(&(*arbol)->izquierdo, tabulacionesNivelCero + 1, fmt);
}

static size_t abb_nodosNivelActual(const ABB* arbol, size_t nivelActual, size_t nivelObjetivo)
{
    if ( !arbol )
    {
        return 0;
    }

    if ( !*arbol )
    {
        return 0;
    }

    if ( nivelActual == nivelObjetivo )
    {
        return 1;
    }

    return  abb_nodosNivelActual(&(*arbol)->izquierdo, nivelActual + 1, nivelObjetivo) 
            + abb_nodosNivelActual(&(*arbol)->derecho, nivelActual + 1, nivelObjetivo);
}

size_t abb_nodosNivelN(const ABB* arbol, size_t nivel)
{
    if ( !arbol )
    {
        return 0;
    }

    return abb_nodosNivelActual(arbol, 0, nivel);
}

int abb_esCompletoNivelN(const ABB* arbol, size_t* faltantes, size_t nivel)
{
    size_t      nodosEsperados,
                nodosReales;

    if ( !arbol )
    {
        return 0;
    }

    nodosEsperados = pow(2, nivel);
    nodosReales = abb_nodosNivelN(arbol, nivel);

    *faltantes = nodosEsperados - nodosReales;

    return nodosReales == nodosEsperados;
}

void abb_visualizar(const ABB* arbol, ABB_FMT fmt)
{
    if ( !arbol || !fmt )
    {
        return;
    }

    abb_imprimirHorizontalTabulado(arbol, 0, fmt);
}

void abb_liberar(ABB* arbol)
{
    if ( !arbol || !*arbol )
    {
        return;
    }

    abb_liberar(&(*arbol)->izquierdo);
    abb_liberar(&(*arbol)->derecho);

    free((*arbol)->dato);
    free(*arbol);

    *arbol = NULL;
}