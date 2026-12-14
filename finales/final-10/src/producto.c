#include <abb.h>
#include <producto.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void mostrarEntradaIdx(const void* e)
{
    const EntradaIdx* mostrada;

    mostrada = (const EntradaIdx*) e;

    printf("%c|%-5s|%u", mostrada->tipo, mostrada->codigo, mostrada->registro);
}

static void escribirEntradaIdx(void* e, void* d)
{
    EntradaIdx* escrita;
    FILE* dest;

    escrita = (EntradaIdx*) e;
    dest = (FILE*) d;

    fwrite(escrita, 1, sizeof(*escrita), dest);
}

/* La consigna dice: "la clave debe ser por tipo y cod". Supongo que primero hay que comparar por tipo. */
static int compararEntradasIdx(const void* a, const void* b)
{
    const EntradaIdx    *pri,
                        *seg;
    int                 resCmp;

    pri = (const EntradaIdx*) a;
    seg = (const EntradaIdx*) b;

    resCmp = ( pri->tipo > seg->tipo ) - ( pri->tipo < seg->tipo );

    if ( resCmp != 0 )
    {
        return resCmp;
    }

    return strcmp(pri->codigo, seg->codigo);
}

static unsigned aleatorioHasta(unsigned num)
{
    unsigned valor;

    if ( num == 0 )
    {
        return 0;
    }

    /* Lo importante es la OR del medio, porque fundamentalmente es lo que logra juntar la parte alta con la baja. */
    /* La parte alta se logra shifteando 15 bits a la izquierda */
    /* La parte baja, se logra sin shiftear */
    /* 0x7FFF son 15 bits en alto; se queda con los 15 bits menos significativos de una variable */
    valor = ((unsigned)(rand() & 0x7FFF) << 15) | (unsigned)(rand() & 0x7FFF);

    return (valor % num);
}

static unsigned aleatorioEntre(unsigned inf, unsigned sup)
{
    /* Para evitar hacer lo siguiente: */
    /* return rand() % ( sup - inf + 1 ) + inf; */
    /* Se puede lograr una aleatoriedad más robusta haciendo aritmética a nivel bit */
    /* La que esta en la funcion de arriba */

    if ( inf > sup )
    {
        return 0;
    }

    return aleatorioHasta( sup - inf + 1 ) + inf ;
}

int producto_generarLote(const char* ruta)
{
    unsigned    cantidadAleatoriaRegistros;
    unsigned    indiceAleatorio;
    FILE        *lote;
    Producto    aleatorio;
    unsigned    i;

    char        codigosPosibles[][PROD_MAX_CODIGO + 1] = { "PROD1", "PROD2", "PROD3", "PROD4", "PROD5", "PROD6", "PROD7", "PROD8", "PROD9" };
    char        tiposPosibles[] = { 'L', 'S', 'M', 'X' };

    memset(&aleatorio, 0, sizeof(aleatorio)); /* Valgrind tira errores sin esta linea, es por un tema del padding de la estructura (indetectable, la posta ni idea). */

    if ( !ruta )
    {
        return PROD_ERR_ARGS;
    }

    lote = fopen(ruta, "wb");
    if ( !lote )
    {
        return PROD_ERR_ARCH;
    }

    srand(time(NULL));

    cantidadAleatoriaRegistros = aleatorioEntre(200u, 300u);
    for ( i = 0 ; i < cantidadAleatoriaRegistros ; i++ )
    {
        indiceAleatorio = aleatorioEntre(0u, 8u);
        strcpy(aleatorio.codigo, codigosPosibles[indiceAleatorio]);

        indiceAleatorio = aleatorioEntre(0u, 3u);
        aleatorio.tipo = tiposPosibles[indiceAleatorio];

        aleatorio.cant = aleatorioEntre(3u, 300u);

        if ( fwrite(&aleatorio, 1, sizeof(aleatorio), lote) != sizeof(aleatorio) )
        {
            fclose(lote);
            return PROD_ERR_ARCH;
        }
    }

    fclose(lote);

    return PROD_EXITO;
}

void producto_mostrarLoteGenerado(const char* ruta)
{
    FILE* lote;
    Producto mostrado;

    if ( !ruta )
    {
        return;
    }

    lote = fopen(ruta, "rb");
    if ( !lote )
    {
        return;
    }

    printf("\n\n>> LOTE GENERADO ALEATORIAMENTE:\n\n");
    printf("TIPO PRODUCTO | CODIGO PRODUCTO | STOCK\n");
    printf("--------------+-----------------+-------------\n");
    while ( fread(&mostrado, 1, sizeof(mostrado), lote) )
    {
        printf("%-14c| %-16s | %-5u", mostrado.tipo, mostrado.codigo, mostrado.cant);
        printf("\n");
    }

    fclose(lote);
}

/* Como el archivo esta desordenado de base, teoricamente se puede insertar en orden, dado que en ningun caso el arbol se veria degenerado (idealmente) */
static int cargarArbolDesdeArchivoDesordenado(ABB* arbol, FILE* src)
{
    Producto    leido;
    EntradaIdx  generada;
    int         pasajeResultado;
    unsigned    registroActual = 0;

    memset(&generada, 0, sizeof(generada));

    fseek(src, 0L, SEEK_END);
    if ( ftell(src) % sizeof(leido) != 0 )
    { /* Formato erroneo si la cantidad de bytes no es multiplo */
        return PROD_ERR_ARCH;
    }

    fseek(src, 0L, SEEK_SET);
    while ( fread(&leido, 1, sizeof(leido), src) )
    {
        generada.tipo = leido.tipo;
        strcpy(generada.codigo, leido.codigo);
        generada.registro = registroActual;
        if ( ( pasajeResultado = abb_insertar(arbol, &generada, sizeof(generada), compararEntradasIdx) ) != ABB_EXITO
            && pasajeResultado != ABB_ERR_DUP ) /* No se contemplan los duplicados, porque lo tomo como un problema del lote. Dado que la generacion del lote fue aleatoria, seguramente los haya */
        {
            return PROD_ERR_ABB;
        }
        registroActual++;
    }

    return PROD_EXITO;
}

int producto_generarIndice(const char* rutaLote, const char* rutaIndice)
{
    FILE    *lote,
            *idx;
    ABB     arbol;
    int     pasajeResultado;

    if ( !rutaLote || !rutaIndice )
    {
        return PROD_ERR_ARGS;
    }

    lote = fopen(rutaLote, "rb");
    if ( !lote )
    {
        return PROD_ERR_ARCH;
    }

    idx = fopen(rutaIndice, "wb");
    if ( !idx )
    {
        fclose(lote);
        return PROD_ERR_ARCH;
    }

    abb_inicializar(&arbol);

    if ( ( pasajeResultado = cargarArbolDesdeArchivoDesordenado(&arbol, lote) ) != PROD_EXITO )
    {
        abb_destruir(&arbol);
        fclose(idx);
        fclose(lote);

        return pasajeResultado;
    }

    /* Una vez cargado el arbol en memoria, para generar el archivo de indice lo que resta es hacerle un recorrido inorden (para que el indice quede ordenado por la clave) */
    /* Y que la accion de este recorrido sea escribir el dato en el archivo indice */
    abb_inorden(&arbol, escribirEntradaIdx, idx);

    /* Opte por este nombre solo para que sea congruente con el resto de la biblioteca. Es, en esencia, mostrarArbolGrafico */

    printf("\n\n>>RESOLUCION DE EJERCICIO: MOSTRAR ARBOL\n");
    printf(">>Nota: De aqui la confusion que tuve. Este arbol no es el que hay que mostrar. Este, incluso habiendo generado el lote aleatoriamente, es muy inusual que resulte balanceado.\n\n");

    abb_mostrar(&arbol, mostrarEntradaIdx);

    abb_destruir(&arbol);
    fclose(idx);
    fclose(lote);

    return PROD_EXITO;
}

void producto_mostrarIndiceGenerado(const char* rutaIndice)
{
    FILE* idx;
    EntradaIdx mostrada;

    if ( !rutaIndice )
    {
        return;
    }

    idx = fopen(rutaIndice, "rb");
    if ( !idx )
    {
        return;
    }

    printf("\n\n>>INDICE PERSISTIDO DESDE EL LOTE:\n\n");
    printf("TIPO PRODUCTO | CODIGO PRODUCTO | NRO REGISTRO\n");
    printf("--------------+-----------------+-------------\n");
    while ( fread(&mostrada, 1, sizeof(mostrada), idx) )
    {
        printf("%-14c| %-16s | %-12u", mostrada.tipo, mostrada.codigo, mostrada.registro);
        printf("\n");
    }

    fclose(idx);
}

static void cargarArbolDesdeArchivoOrdenado(ABB* arbol, long inferior, long superior, FILE* src)
{
    long med;
    EntradaIdx leida;

    if ( !arbol )
    {
        return;
    }

    if ( inferior > superior )
    {
        return;
    }

    med = ( ( superior - inferior ) / 2 ) + inferior;
    fseek(src, sizeof(EntradaIdx) * med, SEEK_SET);
    fread(&leida, 1, sizeof(leida), src);

    /* Aca no hace falta ignorar duplicados porque el archivo indice no los tiene */
    if ( abb_insertar(arbol, &leida, sizeof(leida), compararEntradasIdx) != ABB_EXITO )
    {
        return;
    }

    cargarArbolDesdeArchivoOrdenado(arbol, inferior, med - 1, src);
    cargarArbolDesdeArchivoOrdenado(arbol, med + 1, superior, src);
}

/* Esta funcion es, si se quiere, un poco mas compleja, porque para evitar que se degenere el arbol, hay que ir insertando recursivamente los "medios" */
void producto_mostrarArbolIndice(const char* rutaIndice)
{
    ABB generadoPorIndice;
    FILE* idx;
    size_t indiceMaximo;

    if ( !rutaIndice )
    {
        return;
    }

    idx = fopen(rutaIndice, "rb");
    if ( !idx )
    {
        return;
    }

    abb_inicializar(&generadoPorIndice);

    fseek(idx, 0, SEEK_END);
    indiceMaximo = ( ftell(idx) / sizeof(EntradaIdx) ) - 1;
    fseek(idx, 0, SEEK_SET);

    cargarArbolDesdeArchivoOrdenado(&generadoPorIndice, 0, indiceMaximo, idx);

    printf("\n\n>>ARBOL GENERADO POR INDICE:\n");
    printf(">>Nota: Este si, en efecto, es el que deberia estar balanceado.\n\n");

    abb_mostrar(&generadoPorIndice, mostrarEntradaIdx);

    abb_destruir(&generadoPorIndice);
    fclose(idx);
}
