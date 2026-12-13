#include <lista.h>
#include <stdio.h>
#include <string.h>
#include <tabla_puntajes.h>

typedef struct
{
    int *actual;
    FILE* dondeEscribir;
} CtxMostrarTabla;

static int compararIniciales(const void* a, const void* b)
{
    const Puntaje   *pri,
                    *seg;

    pri = (const Puntaje*) a;
    seg = (const Puntaje*) b;

    return strcmp(pri->iniciales, seg->iniciales);
}

static int compararPuntajes(const void* p1, const void* p2)
{
    const Puntaje   *pri,
                    *seg;
    
    pri = (const Puntaje*) p1;
    seg = (const Puntaje*) p2;

    return ( pri->puntaje < seg->puntaje ) - ( pri->puntaje > seg->puntaje );
}

static void escribirPuntaje(void* m, void* ctx)
{
    Puntaje* mostrado;
    CtxMostrarTabla* contextoMostrado;

    mostrado = (Puntaje*) m;
    contextoMostrado = (CtxMostrarTabla*) ctx;

    (*(contextoMostrado->actual))++;

    fprintf(contextoMostrado->dondeEscribir,
            "%d. %s ...... %u\n",
            *(contextoMostrado->actual),
            mostrado->iniciales,
            mostrado->puntaje);
}

void tabla_puntaje_crear(Tabla* tabla, unsigned tamanyo)
{
    if ( !tabla || !tamanyo )
    {
        return;
    }

    lista_inicializar(&tabla->puestos);
    tabla->tamanyo = tamanyo;
}

int tabla_puntaje_agregar(Tabla* tabla, const Puntaje* nuevo)
{
    Puntaje buscadoPorIniciales;

    if ( !tabla || !nuevo )
    {
        return TABLA_ERR_ARGS;
    }

    strcpy(buscadoPorIniciales.iniciales, nuevo->iniciales);
    /* Si se cumple que las iniciales ya tienen un registro, y se da que el registro es mejor o igual que el nuevo, chau chau adios */
    /* Si se cumple la primer parte, pero el nuevo registro es mejor, se elimina el viejo, y a continuacion se agrega el nuevo */
    if ( lista_buscar(&tabla->puestos, &buscadoPorIniciales, sizeof(buscadoPorIniciales), compararIniciales) 
        == LISTA_EXITO )
    {
        if ( nuevo->puntaje <= buscadoPorIniciales.puntaje )
        {
            return TABLA_EXITO;
        }
        else
        {
            lista_eliminar(&tabla->puestos, &buscadoPorIniciales, sizeof(buscadoPorIniciales), compararIniciales);
        }
    }

    /* En este punto, es que tengo que insertar el registro nuevo, que puede ser porque no tenia registro anterior, o porque el nuevo mejora al anterior. */
    if ( lista_insertarOrdenadoHastaN(&tabla->puestos, nuevo, sizeof(*nuevo), tabla->tamanyo, compararPuntajes) 
            != LISTA_EXITO )
    {
        return TABLA_ERR_LISTA;
    }

    return TABLA_EXITO;
}

/* Aunque en la firma original no esté el parámetro ctx, creo que simplifica mucho todo. */
void tabla_puntaje_imprimir(const Tabla* tabla, FILE* dest)
{
    CtxMostrarTabla ctx;
    int actual = 0;

    if ( !tabla || !dest )
    {
        return;
    }

    ctx.actual = &actual;
    ctx.dondeEscribir = dest;

    lista_recorrer(&tabla->puestos, escribirPuntaje, &ctx);
}

void tabla_puntaje_vaciar(Tabla* tabla)
{
    if ( !tabla )
    {
        return;
    }

    lista_destruir(&tabla->puestos);
    tabla->tamanyo = 0;
}