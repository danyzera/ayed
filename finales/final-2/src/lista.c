#include <lista.h>
#include <stdlib.h>
#include <string.h>

#define MIN(n,m)((n)<(m)?(n):(m))

static int _asignar(NodoLista** n, size_t tamanyo)
{
    *n = malloc(sizeof(NodoLista));
    if ( !*n ) return 0;
    (*n)->dato = malloc(tamanyo);
    if ( !(*n)->dato ) { free(*n); return 0; }

    return 1;
}

void lista_inicializar(Lista* head)
{
    if ( !head )
        return;

    *head = NULL;
}

int lista_insertarOrdenado(Lista* head, const void* insertado, size_t tamanyoInsertado, LISTA_CMP cmp)
{
    NodoLista* nuevo;

    if ( !head || !insertado || !tamanyoInsertado || !cmp )
        return LISTA_ERR_PARAMS;

    if ( !_asignar(&nuevo, tamanyoInsertado) )
        return LISTA_ERR_LLENA;

    memcpy(nuevo->dato, insertado, tamanyoInsertado);
    nuevo->tamanyoDato = tamanyoInsertado;

    while ( *head && cmp( insertado, (*head)->dato ) > 0 )
        head = &(*head)->siguiente;

    nuevo->siguiente = *head;
    *head = nuevo;

    return LISTA_EXITO;
}

int lista_sacarPrimero(Lista* head, void* extraido, size_t tamanyoExtraido)
{
    NodoLista* eliminado;

    if ( !head || !extraido || !tamanyoExtraido )
        return LISTA_ERR_PARAMS;

    if ( !*head )
        return LISTA_ERR_VACIA;

    eliminado = *head;
    *head = eliminado->siguiente;

    memcpy(extraido, eliminado->dato, MIN(tamanyoExtraido, eliminado->tamanyoDato));

    free(eliminado->dato);
    free(eliminado);

    return LISTA_EXITO;
}

int lista_verPrimero(const Lista* head, void* consultado, size_t tamanyoConsultado)
{
    if ( !head || !consultado || !tamanyoConsultado )
        return LISTA_ERR_PARAMS;

    if ( !*head )
        return LISTA_ERR_VACIA;

    memcpy(consultado, (*head)->dato, MIN(tamanyoConsultado, (*head)->tamanyoDato));

    return LISTA_EXITO;
}

void lista_destruir(Lista* head)
{
    NodoLista* eliminado;

    if ( !head )
        return;

    while ( *head )
    {
        eliminado = *head;
        *head = eliminado->siguiente;
        
        free(eliminado->dato);
        free(eliminado);
    }
}