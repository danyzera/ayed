#include <lista.h>
#include <solucion.h>
#include <stdio.h>
#include <stdlib.h>
#include <utils.h>

#define RUTA_LOTE "file/dat/lote.dat"

static void __mostrar(const void* a)
{
    const TipoPrueba* mostrado;

    mostrado = (const TipoPrueba*) a;

    printf("%u\t\t%u\t\t%u",
            mostrado->claveUno,
            mostrado->claveDos,
            mostrado->claveTres);
}

static int __comparar(const void* a, const void* b)
{
    const TipoPrueba *pri, *seg;

    pri = (const TipoPrueba*) a;
    seg = (const TipoPrueba*) b;

    return ( pri->claveUno > seg->claveUno ) - ( pri->claveUno < seg->claveUno );
}

static int __compararDos(const void* a, const void* b)
{
    const TipoPrueba *pri, *seg;
    int resultado;

    pri = (const TipoPrueba*) a;
    seg = (const TipoPrueba*) b;

    resultado = ( pri->claveUno > seg->claveUno ) - ( pri->claveUno < seg->claveUno );
    if ( resultado ) return resultado;
    else return ( pri->claveDos > seg->claveDos ) - ( pri->claveDos < seg->claveDos );
}

static int __compararTres(const void* a, const void* b)
{
    const TipoPrueba *pri, *seg;
    int resultado;

    pri = (const TipoPrueba*) a;
    seg = (const TipoPrueba*) b;

    resultado = ( pri->claveUno > seg->claveUno ) - ( pri->claveUno < seg->claveUno );
    if ( resultado ) return resultado;
    resultado = ( pri->claveDos > seg->claveDos ) - ( pri->claveDos < seg->claveDos );
    if ( resultado ) return resultado;
    else return ( pri->claveTres > seg->claveTres ) - ( pri->claveTres < seg->claveTres );
}

int main()
{
    const char opciones[][TAMANYO_MENU] =   {
                                            "CMRX",
                                            "Cargar la lista usando insercion ordenada (destructivo si ya hay lista).",
                                            "Mostrar la lista de principio a fin.",
                                            "Mostrar la lista al reves.",
                                            "Salir."
                                            };
    const char opcionesTipo[][TAMANYO_MENU] =   {
                                                "UDT",
                                                "Solo por primer clave.",
                                                "Por claves uno y dos.",
                                                "Por claves uno, dos, y tres."
                                                };
    char opc, tipoCarga;
    Lista l;

    if ( !generarLote(RUTA_LOTE) ) exit(1);

    lista_inicializar(&l);

    do
    {
        opc = menu(opciones, "MENU DE LA SOLUCION");
        switch ( opc )
        {
            case 'C':
                lista_destruir(&l);
                tipoCarga = menu(opcionesTipo, "ELIJA EL ORDEN DE LA CARGA");
                switch ( tipoCarga )
                {
                    case 'U':
                        if ( !cargarDesdeLote(&l, RUTA_LOTE, __comparar) ) { lista_destruir(&l); exit(1); }
                        break;
                    case 'D':
                        if ( !cargarDesdeLote(&l, RUTA_LOTE, __compararDos) ) { lista_destruir(&l); exit(1); }
                        break;
                    case 'T':
                        if ( !cargarDesdeLote(&l, RUTA_LOTE, __compararTres) ) { lista_destruir(&l); exit(1); }
                        break;
                }
                break;
            case 'M':
                if ( lista_mostrar(&l, __mostrar) == LISTA_VACIA ) printf("\n\n(vacia)\n\n");
                pausa("Lista mostrada. Presione alguna tecla para continuar ");
                break;
            case 'R':
                if ( lista_mostrarInverso(&l, __mostrar) == LISTA_VACIA ) printf("\n\n(vacia)\n\n");
                pausa("Lista mostrada. Presione alguna tecla para continuar ");
                break;
        }
    } while( opc != 'X' );

    lista_destruir(&l);

    return 0;
}