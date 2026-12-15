#include <puntaje.h>
#include <lista.h>
#include <string.h>
#include <stdio.h>

static int compararPuntajesDecreciente(const void *datoi, const void *datoj)
{
    Puntaje *puntajei, *puntajej;

    puntajei = (Puntaje *)datoi;
    puntajej = (Puntaje *)datoj;

    return ( puntajei->puntaje > puntajej->puntaje ) - ( puntajei->puntaje < puntajej->puntaje );
}

static int compararIniciales(const void *datoi, const void *datoj)
{
    Puntaje *puntajei, *puntajej;

    puntajei = (Puntaje *)datoi;
    puntajej = (Puntaje *)datoj;

    return strcmp(puntajei->iniciales, puntajej->iniciales);
}

void tabla_crear(TablaPuntaje *pt, unsigned tamanyo)
{
    lista_crear(&pt->tabla);
    pt->tamanyoTabla = tamanyo;
}

int tabla_agregar(TablaPuntaje *pt, const Puntaje *agregado)
{
    Puntaje buscado;

    strcpy(buscado.iniciales, agregado->iniciales);
    if ( lista_buscar(&pt->tabla, &buscado, sizeof(buscado), compararIniciales) == LISTA_EXITO )
    {
        if ( buscado.puntaje >= agregado->puntaje )
            return TABLA_ERR_NOAGG;
        lista_eliminar(&pt->tabla, &buscado, sizeof(buscado), compararIniciales);
    }
    lista_insertarLimitadoOrdenado(&pt->tabla, agregado, sizeof(*agregado), pt->tamanyoTabla, compararPuntajesDecreciente);

    return TABLA_EXITO;
}

void tabla_imprimir(TablaPuntaje *pt)
{
    Puntaje     extraido;
    unsigned    posicion;

    printf("\n\n");

    posicion = 1;
    while ( lista_sacarPrimero(&pt->tabla, &extraido, sizeof(extraido)) == LISTA_EXITO )
    {
        printf("%u. \t\t%s ...... %u\n",
                posicion,
                extraido.iniciales,
                extraido.puntaje);
        posicion++;
    }
    
    printf("\n\n");
}

void tabla_vaciar(TablaPuntaje *pt)
{
    lista_destruir(&pt->tabla);
    pt->tamanyoTabla = 0;
}