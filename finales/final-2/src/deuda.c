#include <deuda.h>
#include <lista.h>
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER 256

int deuda_generarLote(const char* ruta)
{
    FILE* entrada;
    /* Me copie un lote del drive y lo expandi un poco con la IA */
    Deuda lote[] =  {
                        {"AA000AA", 4, "Rodriguez Maria Alejandra", 99999999, {10,  7, 2026}, 99999.99f},
                        {"GH222IJ", 2, "Zeballos Exequiel",         56789012, { 7,  3, 2026},   990.00f},
                        {"AA123BB", 3, "Cavani Edinson",            12345678, {10,  3, 2026},   980.75f},
                        {"EF111GH", 1, "Merentiel Miguel",          45678901, { 5,  2, 2026},  1800.00f},
                        {"AB200CD", 2, "Gomez Juan",                10000000, {10,  3, 2026},   500.50f},
                        {"BC456CD", 2, "Zenon Kevin",               23456789, {15,  2, 2026},  2300.50f},
                        {"AA000AA", 1, "Rodriguez Maria Alejandra", 99999999, {10,  1, 2026}, 99999.99f},
                        {"CD789EF", 2, "Paredes Leandro",           34567890, {20,  2, 2026},  2750.00f},
                        {"AC300EF", 1, "Gomez Juan",                 9999999, {31, 12, 2025},  1000.10f},
                        {"GH222IJ", 1, "Zeballos Exequiel",         56789012, { 7,  2, 2026},  1250.00f},
                        {"AA123BA", 2, "Cavani Edinson",            12345678, { 1,  1, 2026},   400.25f},
                        {"CD789EF", 1, "Paredes Leandro",           34567890, {20,  1, 2026},  3100.00f},
                        {"AA000AA", 6, "Rodriguez Maria Alejandra", 99999999, {10, 11, 2026}, 99999.99f},
                        {"AA123BB", 1, "Cavani Edinson",            12345678, {10,  1, 2026},  1500.00f},
                        {"BC456CD", 4, "Paredes Leandro",           34567890, {15,  4, 2026},   820.40f},
                        {"AA000AA", 2, "Rodriguez Maria Alejandra", 99999999, {10,  3, 2026}, 99999.99f},
                        {"EF111GH", 2, "Merentiel Miguel",          45678901, { 5,  3, 2026},  1650.00f},
                        {"AA123BA", 1, "Cavani Edinson",            12345678, {29,  2, 2024},   350.00f},
                        {"AA000AA", 5, "Rodriguez Maria Alejandra", 99999999, {10,  9, 2026}, 99999.99f},
                        {"BC456CD", 3, "Zenon Kevin",               23456789, {15,  3, 2026},   750.25f},
                        {"AC300EF", 2, "Gomez Juan",                 9999999, {28,  2, 2026},  1000.20f},
                        {"AA000AA", 3, "Rodriguez Maria Alejandra", 99999999, {10,  5, 2026}, 99999.99f},
                        {"ZZ999ZZ", 6, "Paz Ana",                    1000000, { 1, 12, 2026},     0.01f}
                    };

    entrada = fopen(ruta, "wb");
    if ( !entrada ) return DEUDA_ERR_ARCH;

    if ( fwrite(lote, 1, sizeof(lote), entrada) < sizeof(lote) )
    {
        fclose(entrada);
        return DEUDA_ERR_ARCH;
    }

    fclose(entrada);

    return DEUDA_EXITO;
}

/**
* Genéricas internas. En caso de expandirse los requerimientos, habría que agregar, por ejemplo, la función de comparación pertinente.
* Pero la gracia es que el código está preparado para que la adición sean unas pocas líneas, idealmente.
*/

static void __escribirDeudaDni(const void* dato, float total, FILE* salida)
{
    const Deuda* d;

    d = (const Deuda*) dato;

    fprintf(salida,
            "%u%c%.2f\n",
            d->dni,
            DEUDA_SEPARADOR_SALIDA,
            total);
}

static void __escribirDeudaDniPatente(const void* dato, float total, FILE* salida)
{
    const Deuda* d;

    d = (const Deuda*) dato;

    fprintf(salida,
            "%u%c%s%c%.2f\n",
            d->dni,
            DEUDA_SEPARADOR_SALIDA,
            d->patente,
            DEUDA_SEPARADOR_SALIDA,
            total);
}

static void __formatoDeuda(const void* dato)
{
    const Deuda* d;

    d = (const Deuda*) dato;

    printf(FMT_DEUDA_ENTRADA,
            d->patente,
            d->nroCuota,
            d->titular,
            d->dni,
            d->vto.dia,
            d->vto.mes,
            d->vto.anio,
            d->importe);
}

static int __cmpDeudaDni(const void* a, const void* b)
{
    const Deuda* pri, *seg;

    pri = (const Deuda*) a;
    seg = (const Deuda*) b;

    return ( pri->dni > seg->dni ) - ( pri->dni < seg->dni );
}

static int __cmpDeudaDniPatente(const void* a, const void* b)
{
    const Deuda* pri, *seg;
    int resultado;

    pri = (const Deuda*) a;
    seg = (const Deuda*) b;

    resultado = ( pri->dni > seg->dni ) - ( pri->dni < seg->dni );
    return resultado != 0
        ? resultado
        : strcmp( pri->patente, seg->patente );
}

/**
* Interfaz para interpretar el error que pueda devolver una primitiva de esta biblioteca.
*/

void deuda_manejarError(int error)
{
    printf("\n\nError: ");
    switch ( error )
    {
        case DEUDA_ERR_ARCH: printf("Apertura de archivos.\n\n"); break;
        case DEUDA_ERR_LISTA: printf("Lista.\n\n"); break;
        case DEUDA_ERR_CRP: printf("Correspondencia (codigo de ordenamiento).\n\n"); break;
        case DEUDA_ERR_PARAMS: printf("Pasaje de parametros.\n\n"); break;
        default: printf("Desconocido.\n\n"); break;
    }
}

/**
* Con el archivo de entrada ya abierto, y conociendo la estructura de una Deuda, las carga en memoria.
* La carga se realiza sobre una estructura de lista (ya inicializada) y de manera ordenada, en base a una comparación genérica.
*/

static int __deuda_cargarListaOrdenada(Lista* deudas, FILE* entrada, int (*cmp)(const void*, const void*))
{
    Deuda leida;
    size_t bytesLeidos;

    if ( !deudas || !entrada || !cmp )
        return DEUDA_ERR_PARAMS;

    while ( ( bytesLeidos = fread(&leida, 1, sizeof(leida), entrada) ) )
    {
        if ( bytesLeidos != sizeof(leida) )
            return DEUDA_ERR_ARCH;
        
        if ( lista_insertarOrdenado(deudas, &leida, sizeof(leida), cmp) != LISTA_EXITO )
            return DEUDA_ERR_LISTA;
    }

    return DEUDA_EXITO;
}

/**
* Con el archivo de salida ya abierto, y la lista ya cargada de manera ordenada según la clave pertinente.
* Va sacando registros de la lista, y los acumula mientras correspondan a la misma clave.
* Se garantiza que la escritura es ordenada gracias a que la inserción en la lista fue ordenada, y se van sacando nodos contiguos.
*/

static int __deuda_escribirSalidaDesdeLista(Lista* deudas, FILE* salida, 
            int (*cmp)(const void*, const void*), void (*escribir)(const void*, float, FILE*))
{
    Deuda   actualSegunClave,
            leida;
    float   acumuladorDeudaParcial,
            acumuladorDeudaTotal;

    if ( !deudas || !salida )
        return DEUDA_ERR_PARAMS;

    acumuladorDeudaParcial = 0.0f;
    acumuladorDeudaTotal = 0.0f;

    if ( lista_sacarPrimero(deudas, &actualSegunClave, sizeof(actualSegunClave)) != LISTA_EXITO )
        return DEUDA_ERR_LISTA;

    acumuladorDeudaParcial += actualSegunClave.importe;
    
    while ( lista_sacarPrimero(deudas, &leida, sizeof(leida)) == LISTA_EXITO )
    {
        if ( cmp(&leida, &actualSegunClave) == 0 ) acumuladorDeudaParcial += leida.importe;
        else
        {
            escribir(&actualSegunClave, acumuladorDeudaParcial, salida);
            acumuladorDeudaTotal += acumuladorDeudaParcial;
            acumuladorDeudaParcial = leida.importe;
            actualSegunClave = leida;
        }
    }

    escribir(&actualSegunClave, acumuladorDeudaParcial, salida);
    acumuladorDeudaTotal += acumuladorDeudaParcial;

    fprintf(salida,
            "TOTAL%c%.2f",
            DEUDA_SEPARADOR_SALIDA,
            acumuladorDeudaTotal);

    return DEUDA_EXITO;
}

int deuda_generarSalida(const char* rutaEntrada, const char* rutaSalida, Correspondencia orden)
{
    FILE* entrada, *salida;
    Lista deudas;
    int respuesta;
    int (*comparacionCorrespondiente)(const void*, const void*); /* Hoy descubri que esto se puede hacer y es ANSI C. */
    void (*escrituraCorrespondiente)(const void*, float, FILE*); /* Manera de escribir el registro en el archivo de salida. */

    switch ( orden )
    {
        case CRP_DNI:
            comparacionCorrespondiente = __cmpDeudaDni;
            escrituraCorrespondiente = __escribirDeudaDni;
            break;
        case CRP_DNI_PAT:
            comparacionCorrespondiente = __cmpDeudaDniPatente;
            escrituraCorrespondiente = __escribirDeudaDniPatente;
            break;
        default:
            printf("\n\nCorrespondencia invalida.\n\n");
            return DEUDA_ERR_CRP;
            break;
    }

    entrada = fopen(rutaEntrada, "rb");
    if ( !entrada ) return DEUDA_ERR_ARCH;

    lista_inicializar(&deudas);

    respuesta = __deuda_cargarListaOrdenada(&deudas, entrada, comparacionCorrespondiente);
    if ( respuesta != DEUDA_EXITO )
    {
        lista_destruir(&deudas);
        fclose(entrada);
        return respuesta;
    }

    salida = fopen(rutaSalida, "w");
    if ( !salida ) { lista_destruir(&deudas); fclose(entrada); return DEUDA_ERR_ARCH; }

    respuesta = __deuda_escribirSalidaDesdeLista(&deudas, salida, comparacionCorrespondiente, escrituraCorrespondiente);
    if ( respuesta != DEUDA_EXITO )
    {
        lista_destruir(&deudas);
        fclose(salida);
        fclose(entrada);
        return respuesta;
    }

    lista_destruir(&deudas);
    fclose(salida);
    fclose(entrada);

    return DEUDA_EXITO;
}

/* ================================================ */
/* ==================SOLO PARA DEBUG=============== */
/* ================================================ */

void deuda_mostrarEntrada(const char* ruta)
{
    FILE* entrada;
    Deuda leida;
    size_t bytesLeidos;

    if ( !ruta )
        return;

    entrada = fopen(ruta, "rb");
    if ( !entrada )
        return;

    printf("\n\n");

    while ( ( bytesLeidos = fread(&leida, 1, sizeof(leida), entrada) ) )
    {
        if ( bytesLeidos != sizeof(leida) )
        {
            fclose(entrada);
            return;
        }

        __formatoDeuda(&leida);
        printf("\n");
    }
    
    fclose(entrada);
}

void deuda_mostrarSalida(const char* ruta)
{
    FILE* salida;
    char buffer[MAX_BUFFER];

    salida = fopen(ruta, "r");
    if ( !salida )
        return;

    while ( fgets(buffer, sizeof(buffer), salida) )
    {
        buffer[strcspn(buffer, "\r\n")] = '\0';
        printf("%s\n", buffer);
    }

    printf("\n\n");
    
    fclose(salida);
}