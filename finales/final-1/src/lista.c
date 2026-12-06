#include <lista.h>
#include <pila.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int __asignar(Nodo **n, size_t tamanyo)
{
    *n = malloc(sizeof(Nodo));
    if ( !*n ) return 0;
    (*n)->dato = malloc(tamanyo);
    if ( !(*n)->dato ) { free(*n); return 0; }
    
    return 1;
}

void lista_inicializar(Lista* head)
{
    if ( !head ) return;

    *head = NULL;
}

int lista_insertarOrdenado(Lista* head, const void* insertado, size_t tamanyoInsertado, LISTA_CMP cmp)
{
    Nodo* nuevo;
    int res;

    if ( !head || !insertado || !tamanyoInsertado || !cmp )
        return LISTA_PARAMS;

    if ( !__asignar(&nuevo, tamanyoInsertado) )
        return LISTA_LLENA;

    memcpy(nuevo->dato, insertado, tamanyoInsertado);
    nuevo->tamanyoDato = tamanyoInsertado;

    while ( *head && ( res = cmp( insertado, (*head)->dato ) ) > 0 )
        head = &(*head)->siguiente;

    nuevo->siguiente = *head;
    *head = nuevo;
    
    return LISTA_EXITO;
}

int lista_mostrar(const Lista* head, LISTA_FMT fmt)
{
    if ( !head || !fmt )
        return LISTA_PARAMS;

    if ( !*head )
        return LISTA_VACIA;

    while ( *head )
    {
        fmt((*head)->dato);
        printf("\n");
        head = &(*head)->siguiente;
    }

    return LISTA_EXITO;
}

int lista_mostrarInverso(const Lista* head, LISTA_FMT fmt)
{
    Pila nodosRestantes;
    Nodo* actual;

    if ( !head || !fmt )
        return LISTA_PARAMS;

    if ( !*head )
        return LISTA_VACIA;

    pila_inicializar(&nodosRestantes);

    while ( *head )
    {
        actual = *head;
        
        if ( pila_apilar(&nodosRestantes, &actual, sizeof(actual)) != PILA_EXITO )
        {
            pila_destruir(&nodosRestantes);
            return LISTA_LLENA;
        }
        
        head = &actual->siguiente;
    }
    
    while ( pila_desapilar(&nodosRestantes, &actual, sizeof(actual)) == PILA_EXITO )
    {
        fmt(actual->dato);
        printf("\n");
    }

    pila_destruir(&nodosRestantes);

    return LISTA_EXITO;
}

void lista_destruir(Lista* head)
{
    Nodo* eliminado;

    if ( !head || !*head ) return;

    while ( *head )
    {
        eliminado = *head;
        *head = eliminado->siguiente;
        free(eliminado->dato);
        free(eliminado);
    }
}