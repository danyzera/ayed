#include <abb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fabricarNodo(NodoABB** nuevo, const void* dato, size_t tamanyo)
{
    if ( !nuevo || !dato || !tamanyo )
    {
        return 0;
    }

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
    int comparacion;
    NodoABB* nuevo;

    if ( !arbol || !insertado || !tamanyoInsertado || !cmp )
    {
        return ABB_ERR_ARGS;
    }

    if ( !*arbol )
    {
        if ( !fabricarNodo(&nuevo, insertado, tamanyoInsertado) )
        {
            return ABB_ERR_MEM;
        }

        *arbol = nuevo;

        return ABB_EXITO;
    }

    if ( ( comparacion = cmp(insertado, (*arbol)->dato) ) == 0 )
    {
        return ABB_ERR_DUP;
    }
    else if ( comparacion > 0 )
    {
        return abb_insertar(&(*arbol)->derecho, insertado, tamanyoInsertado, cmp);
    }
    else
    {
        return abb_insertar(&(*arbol)->izquierdo, insertado, tamanyoInsertado, cmp);
    }
}

static void mostrarTabeadoHorizontal(const ABB* arbol, size_t tabsNivelCero, ABB_FMT fmt)
{
    size_t i;

    if ( !*arbol )
    {
        return;
    }

    /* Inorden inverso, los registros mas grandes (segun la clave) del arbol aparecen más arriba en la impresión */
    mostrarTabeadoHorizontal(&(*arbol)->derecho, tabsNivelCero + 1, fmt);
    for ( i = 0 ; i < tabsNivelCero ; i++ )
    {
        printf("\t\t");
    }
    fmt((*arbol)->dato);
    printf("\n");
    mostrarTabeadoHorizontal(&(*arbol)->izquierdo, tabsNivelCero + 1, fmt);
}

void abb_mostrar(const ABB* arbol, ABB_FMT fmt)
{
    if ( !arbol || !fmt )
    {
        return;
    }

    mostrarTabeadoHorizontal(arbol, 2, fmt);
}

void abb_inorden(ABB* arbol, ABB_ACT act, void* ctx)
{
    if ( !arbol || !act )
    {
        return;
    }

    if ( !*arbol )
    {
        return;
    }

    abb_inorden(&(*arbol)->izquierdo, act, ctx);
    act((*arbol)->dato, ctx);
    abb_inorden(&(*arbol)->derecho, act, ctx);
}

void abb_destruir(ABB* arbol)
{
    if ( !arbol || !*arbol )
    {
        return;
    }

    abb_destruir(&(*arbol)->izquierdo);
    abb_destruir(&(*arbol)->derecho);

    free((*arbol)->dato);
    free(*arbol);

    *arbol = NULL;
}
