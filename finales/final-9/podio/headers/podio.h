#ifndef PODIO_H_INCLUDED
#define PODIO_H_INCLUDED

#include <lista.h>
#include <stdio.h>

typedef enum
{
    PODIO_EXITO = 0,
    PODIO_ERR_LISTA,
    PODIO_ERR_ARGS
} PODIO_SALIDA;

typedef enum
{
    PODIO_INVALID = -1,
    PODIO_DENSO = 0,
    PODIO_RANK = 1
} PODIO_MODO;

#define PODIO_DESC_MAX       50

typedef struct
{
    char descripcion[PODIO_DESC_MAX + 1];
    unsigned puntos;
} Participante;

typedef struct
{
    Lista       puestos;
    unsigned    tamanyo;
    PODIO_MODO  modo;
} Podio;

void podio_crear(Podio* podio, unsigned tamanyo, PODIO_MODO modo);
int podio_agregar(Podio* podio, const Participante* participante);
void podio_imprimir(const Podio* podio, FILE* dest);
void podio_vaciar(Podio* podio);

#endif