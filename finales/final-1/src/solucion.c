#include <lista.h>
#include <solucion.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Retorna entero porque le mando valores muy chicos de inf y sup. No justifica en esta aplicación que retorne valores más grandes. */
static unsigned int aleatorioEntre(int inf, int sup)
{
    return inf + ( rand() % ( sup - inf + 1 ) );
}

int generarLote(const char* ruta)
{
    FILE*           pf;
    TipoPrueba*     generados;
    unsigned        cantidadRegistros;
    short unsigned  i;

    /* Generación aleatoria */

    srand(time(NULL));

    cantidadRegistros = aleatorioEntre(100,150);

    generados = malloc( cantidadRegistros * sizeof(*generados) );
    if ( !generados ) return 0;

    for ( i = 0; i < cantidadRegistros ; i++ )
    {
        generados[i].claveUno = aleatorioEntre(1,3);
        generados[i].claveDos = aleatorioEntre(1,10);
        generados[i].claveTres = aleatorioEntre(1,25);
    }

    pf = fopen(ruta, "wb");
    if ( !pf ){ free(generados); return 0; }

    if ( fwrite(generados, sizeof(*generados), cantidadRegistros, pf) != cantidadRegistros )
    {
        fclose(pf);
        free(generados);
        return 0;
    }

    fclose(pf);
    free(generados);

    return 1;
}

int cargarDesdeLote(Lista* handle, const char* ruta, int (*cmp)(const void*, const void*))
{
    FILE* pf;
    TipoPrueba leido;
    size_t cantidad;

    pf = fopen(ruta, "rb");
    if ( !pf ) return 0;

    while ( ( cantidad = fread(&leido, sizeof(leido), 1, pf) ) )
    {
        if ( cantidad != 1 ){ fclose(pf); return 0; }
        if ( lista_insertarOrdenado(handle, &leido, sizeof(leido), cmp) == LISTA_LLENA ){ fclose(pf); return 0; }
    }

    fclose(pf);

    return 1;
}