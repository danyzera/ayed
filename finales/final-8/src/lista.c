#include <lista.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fabricarNodo(NodoDoble** nuevo, const void* dato, size_t tamanyoDato)
{
    *nuevo = malloc(sizeof(**nuevo));
    if ( !*nuevo )
    {
        return 0;
    }

    (*nuevo)->dato = malloc(tamanyoDato);
    if ( !(*nuevo)->dato )
    {
        free(*nuevo);
        return 0;
    }

    memcpy((*nuevo)->dato, dato, tamanyoDato);
    (*nuevo)->tamanyoDato = tamanyoDato;

    (*nuevo)->anterior = NULL;
    (*nuevo)->siguiente = NULL;

    return 1;
}

void lista_inicializar(Lista* lista)
{
    if ( !lista )
    {
        return;
    }

    *lista = NULL;
}

int lista_insertarFinal(Lista* lista, const void* insertado, size_t tamanyoInsertado)
{
    NodoDoble   *nuevo,
                *actual;

    if ( !lista || !insertado || !tamanyoInsertado )
    {
        return LISTA_ERR_ARGS;
    }

    if ( !fabricarNodo(&nuevo, insertado, tamanyoInsertado) )
    {
        return LISTA_ERR_MEM;
    }

    actual = *lista;
    if ( actual )
    {
        while ( actual->siguiente )
        {
            actual = actual->siguiente;
        }
    }

    nuevo->anterior = actual;
    nuevo->siguiente = NULL;
    if ( actual ) actual->siguiente = nuevo;

    *lista = nuevo;

    return LISTA_EXITO;
}

int lista_cargarDesdeTxt(Lista* lista, size_t tamanyoRegistro, size_t maxLinea, LISTA_TRZ tz, const char* ruta)
{
    FILE* pf;
    char* buf;
    void* elem;
    int resultado;

    pf = fopen(ruta, "rt");
    if ( !pf )
    {
        return LISTA_ERR_ARCH;
    }

    buf = malloc(maxLinea);
    if ( !buf )
    {
        fclose(pf);
        return LISTA_ERR_MEM;
    }

    elem = malloc(tamanyoRegistro);
    if ( !elem )
    {
        free(buf);
        fclose(pf);
        return LISTA_ERR_MEM;
    }

    while ( fgets(buf, maxLinea, pf) )
    {
        buf[strcspn(buf, "\r\n")] = '\0';
        if ( !tz(elem, buf) )
        {
            free(elem);
            free(buf);
            fclose(pf);
            return LISTA_ERR_TRZ;        
        }

        if ( ( resultado = lista_insertarFinal(lista, elem, tamanyoRegistro) ) != LISTA_EXITO )
        {
            free(elem);
            free(buf);
            fclose(pf);
            return resultado;
        }
    }

    free(elem);
    free(buf);
    fclose(pf);

    return LISTA_EXITO;
}

void lista_mostrar(const Lista* lista, LISTA_FMT fm, void* ctxFmt)
{
    NodoDoble* actual;

    if ( !lista || !fm )
    {
        return;
    }

    actual = *lista;
    if ( !actual )
    {
        return;
    }

    while ( actual->anterior )
    {
        actual = actual->anterior;
    }

    while ( actual )
    {
        fm(actual->dato, ctxFmt);
        actual = actual->siguiente;
    }
}

void lista_condensarDuplicados(Lista* lista, LISTA_CMP cmp, LISTA_ACUM acum)
{
    NodoDoble* actual;
    NodoDoble* fijo;
    NodoDoble* revisado;
    NodoDoble* eliminado;

    if ( !lista || !cmp || !acum )
    {
        return;
    }

    actual = *lista;
    if ( !actual )
    {
        return;
    }

    while ( actual->anterior )
    {
        actual = actual->anterior;
    }

    /* Para evitar que la lista quede apuntando a un posible nodo liberado, actualizo el puntero original a actual, que al ser el primer fijo, nunca va a ser eliminado, */
    /* porque en todo caso se eliminan los que están duplicados pero a continuación suya. */

    *lista = actual; /* En esto le pifie en mi parcial, es una linea bastante importante porque sino se rompe todo. */

    while ( actual )
    {
        fijo = actual;
        revisado = fijo->siguiente;
        while ( revisado )
        {
            if ( cmp(fijo->dato, revisado->dato) == 0 )
            {
                eliminado = revisado;

                if ( eliminado->anterior ) eliminado->anterior->siguiente = eliminado->siguiente;
                if ( eliminado->siguiente ) eliminado->siguiente->anterior = eliminado->anterior;
                
                revisado = eliminado->siguiente;

                acum(fijo->dato, eliminado->dato);

                free(eliminado->dato);
                free(eliminado);
            }
            else
            {
                revisado = revisado->siguiente;
            }
        }
        
        actual = actual->siguiente;
    }
}

void lista_reduce(Lista* lista, void* destino, LISTA_ACUM acum)
{
    NodoDoble* actual;

    if ( !lista || !acum )
    {
        return;
    }

    if ( !*lista )
    {
        return;
    }

    actual = *lista;
    while ( actual->anterior )
    {
        actual = actual->anterior;
        acum(destino, actual->dato);
    }

    actual = *lista;
    while ( actual->siguiente )
    {
        actual = actual->siguiente;
        acum(destino, actual->dato);
    }

    acum(destino, (*lista)->dato);
}

int lista_filtrarEn(Lista* dest, const Lista* src, LISTA_FTR ftr, void* ctxFtr)
{
    int resultado;
    NodoDoble* actual;

    if ( !dest || *dest || !src || !ftr )
    {
        return LISTA_ERR_ARGS;
    }

    actual = *src;
    if ( !actual )
    {
        return LISTA_ERR_VACIA;
    }

    while ( actual->anterior )
    {
        actual = actual->anterior;
    }

    while ( actual )
    {
        if ( ftr(actual->dato, ctxFtr) )
        {
            if ( ( resultado = lista_insertarFinal(dest, actual->dato, actual->tamanyoDato) ) != LISTA_EXITO )
            {
                lista_destruir(dest);
                return resultado;
            }
        }
        actual = actual->siguiente;
    }

    return LISTA_EXITO;
}

void lista_destruir(Lista* lista)
{
    NodoDoble* eliminado;

    if ( !lista || !*lista )
    {
        return;
    }

    while ( (*lista)->anterior )
    {
        eliminado = (*lista)->anterior;
        (*lista)->anterior = eliminado->anterior;

        free(eliminado->dato);
        free(eliminado);
    }

    while ( (*lista)->siguiente )
    {
        eliminado = (*lista)->siguiente;
        (*lista)->siguiente = eliminado->siguiente;

        free(eliminado->dato);
        free(eliminado);
    }

    free((*lista)->dato);
    free(*lista);

    *lista = NULL;
}