#include <lista.h>
#include <podio.h>
#include <stdio.h>
#include <string.h>

typedef struct
{
    FILE*               destino;
    int                 (*cmp)(const void*, const void*);
    const Participante* anterior;
    unsigned            nodosAntes;
    unsigned            puesto;
} CtxMostrarParticipante;

static int empiezaGrupo(const CtxMostrarParticipante* ctx, const Participante* actual)
{
    return !ctx->anterior || ctx->cmp(ctx->anterior, actual) != 0;
}

static void escribirLinea(CtxMostrarParticipante* ctx, const Participante* actual)
{
    fprintf(ctx->destino, "%u. %s ...... %u\n",
            ctx->puesto, actual->descripcion, actual->puntos);
    ctx->anterior = actual;
}

static void escribirParticipante(void* p, void* contexto)
{
    CtxMostrarParticipante* ctx = contexto;
    const Participante*     actual = p;

    if ( empiezaGrupo(ctx, actual) )
    {
        ctx->puesto = ctx->nodosAntes + 1;
    }
    ctx->nodosAntes++;

    escribirLinea(ctx, actual);
}

static void escribirParticipanteDenso(void* p, void* contexto)
{
    CtxMostrarParticipante* ctx = contexto;
    const Participante*     actual = p;

    if ( empiezaGrupo(ctx, actual) )
    {
        ctx->puesto++;
    }

    escribirLinea(ctx, actual);
}

static int compararDescripcion(const void* a, const void* b)
{
    const Participante  *pri,
                        *seg;

    pri = (const Participante*) a;
    seg = (const Participante*) b;

    return strcmp(pri->descripcion, seg->descripcion);
}

static int compararParticipantes(const void* a, const void* b)
{
    const Participante  *pri,
                        *seg;

    pri = (const Participante*) a;
    seg = (const Participante*) b;

    return ( pri->puntos < seg->puntos ) - ( pri->puntos > seg->puntos );
}

void podio_crear(Podio* podio, unsigned tamanyo, PODIO_MODO modo)
{
    if ( !podio || !tamanyo || ( modo != PODIO_DENSO && modo != PODIO_RANK ) )
    {
        return;
    }

    lista_inicializar(&podio->puestos);
    podio->tamanyo = tamanyo;
    podio->modo = modo;
}

int podio_agregar(Podio* podio, const Participante* nuevo)
{
    Participante buscadoPorDescripcion;

    if ( !podio || !nuevo || podio->modo == PODIO_INVALID )
    {
        return PODIO_ERR_ARGS;
    }


    strcpy(buscadoPorDescripcion.descripcion, nuevo->descripcion);
    if ( lista_buscar(&podio->puestos, &buscadoPorDescripcion, sizeof(buscadoPorDescripcion), compararDescripcion) 
        == LISTA_EXITO )
    {
        if ( nuevo->puntos <= buscadoPorDescripcion.puntos )
        {
            return PODIO_EXITO;
        }
        else
        {
            lista_eliminar(&podio->puestos, &buscadoPorDescripcion, sizeof(buscadoPorDescripcion), compararDescripcion);
        }
    }

    switch ( podio->modo )
    {
        case PODIO_DENSO:
            if ( lista_insertarDenseRankeado(&podio->puestos, nuevo, sizeof(*nuevo), podio->tamanyo, compararParticipantes) 
                                            != LISTA_EXITO )
            {
                return PODIO_ERR_LISTA;
            }
            break;
        case PODIO_RANK:
            if ( lista_insertarRankeado(&podio->puestos, nuevo, sizeof(*nuevo), podio->tamanyo, compararParticipantes) 
                                            != LISTA_EXITO )
            {
                return PODIO_ERR_LISTA;
            }
            break;
        case PODIO_INVALID:
            return PODIO_ERR_ARGS;
            break;
    }

    return PODIO_EXITO;
}

void podio_imprimir(const Podio* podio, FILE* dest)
{
    CtxMostrarParticipante  ctx;

    if ( !podio || !dest || podio->modo == PODIO_INVALID )
    {
        return;
    }

    ctx.destino = dest;
    ctx.cmp = compararParticipantes;
    ctx.anterior = NULL;
    ctx.nodosAntes = 0;
    ctx.puesto = 0;
    
    switch ( podio->modo )
    {
        case PODIO_DENSO: lista_recorrer(&podio->puestos, escribirParticipanteDenso, &ctx); break;
        case PODIO_RANK: lista_recorrer(&podio->puestos, escribirParticipante, &ctx); break;
        case PODIO_INVALID: return; break;
    }
}

void podio_vaciar(Podio* podio)
{
    if ( !podio )
    {
        return;
    }

    lista_destruir(&podio->puestos);
    podio->tamanyo = 0;
    podio->modo = PODIO_INVALID;
}