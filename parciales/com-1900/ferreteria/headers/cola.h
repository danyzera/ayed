#ifndef COLA_H_INCLUDED
#define COLA_H_INCLUDED

#include <stddef.h>

#define COLA_EXITO      0
#define COLA_ERR_MEM    1
#define COLA_ERR_VACIA  2
#define COLA_ERR_PARAMS 3

typedef struct nodo Nodo;
typedef struct nodo
{
    void    *dato;
    size_t  tamanyoDato;
    Nodo    *siguiente;
} Nodo;
typedef struct
{
    Nodo *primero;
    Nodo *ultimo;
} Cola;

void    cola_inicializar(Cola *cola);
int     cola_encolar(Cola *cola, const void *encolado, size_t tamanyoEncolado);
int     cola_peek(const Cola *cola, void *consultado, size_t tamanyoConsultado);
int     cola_desencolar(Cola *cola, void *desencolado, size_t tamanyoDesencolado);
int     cola_isEmpty(const Cola *cola);
int     cola_isFull(const Cola *cola, size_t tamanyoDato);
void    cola_destruir(Cola *cola);

#endif