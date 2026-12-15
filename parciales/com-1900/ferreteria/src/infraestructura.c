#include <infraestructura.h>
#include <pedido.h>
#include <arbol.h>
#include <string.h>
#include <stdio.h>

#define MAX_BUFFER 256

static int __cmp_entradasIdx(const void *entradaPrimera, const void *entradaSegunda)
{
    const EntradaIdx *a, *b;

    a = (const EntradaIdx *) entradaPrimera;
    b = (const EntradaIdx *) entradaSegunda;

    return strcmp(a->codigoProducto,b->codigoProducto);
}

int infra_crearArchivoProductos(const char *rutaProductos)
{
    static const Producto productos[] =
    {
        {"MARTILLO01",  "Martillo de acero",     10U,  3500.0F},  /* reg 1: primer registro */
        {"DESTORN001",  "Destornillador plano",  20U,  1200.0F},
        {"PINZA00001",  "Alicate universal",      8U,  2800.0F},
        {"TALADRO001",  "Taladro electrico",      2U, 85000.0F},
        {"SERRUCHO01",  "Serrucho de mano",       5U,  4100.0F},
        {"CINTAMET01",  "Cinta metrica 5m",      30U,   950.0F},
        {"LLAVEINGL1",  "Llave inglesa",          0U,  6200.0F},  /* stock 0 desde el inicio */
        {"NIVEL00001",  "Nivel de burbuja",       1U,  3900.0F},  /* stock 1 */
        {"CLAVOS0001",  "Caja de clavos",       999U,   450.0F},  /* stock maximo representable en el pedido */
        {"TORNILLO01",  "Tornillo autop x100",  150U,   780.0F},
        {"LIJA000001",  "Lija al agua",          50U,   150.0F},
        {"AMOLADORA1",  "Amoladora angular",      3U, 72000.0F},
        {"GUANTES001",  "Guantes de trabajo",    40U,  1800.0F},
        {"ANTEOJOS01",  "Anteojos seguridad",    12U,  2100.0F},  /* primero alfabeticamente, reg 14 */
        {"ZAPATO0001",  "Zapato de seguridad",    6U, 48000.0F}   /* ultimo registro y ultimo alfabeticamente */
    };

    FILE *archivo;
    size_t cantidad;

    cantidad = sizeof productos / sizeof productos[0];

    archivo = fopen(rutaProductos, "wb");

    if (!archivo)
    {
        perror(rutaProductos);
        return INFRA_ERROR_APERTURA;
    }

    if (fwrite(productos, sizeof productos[0], cantidad, archivo) != cantidad)
    {
        perror(rutaProductos);
        fclose(archivo);
        return INFRA_ERROR_GENERACION;
    }

    if (fclose(archivo) != 0)
    {
        perror(rutaProductos);
        return INFRA_ERROR_GENERACION;
    }

    return INFRA_TODO_OK;
}

int infra_crearArchivoPedidos(const char *rutaPedidos)
{
    static const Pedido pedidos[] =
    {
        /* 000001: OK, dos lineas */
        {"000001", "MARTILLO01",   2u},
        {"000001", "DESTORN001",   1u},

        /* 000002: OK, dos lineas */
        {"000002", "PINZA00001",   3u},
        {"000002", "TALADRO001",   1u},

        /* 000003: FALLA en la 1ra linea (stock insuficiente), nada se descuenta */
        {"000003", "MARTILLO01",  99u},
        {"000003", "DESTORN001",   1u},

        /* 000004: OK, pedido de una sola linea, cantidad minima */
        {"000004", "CINTAMET01",   1u},

        /* 000005: OK, cantidad exactamente igual al stock (queda en 0) */
        {"000005", "NIVEL00001",   1u},

        /* 000006: FALLA, el stock lo agoto el pedido anterior */
        {"000006", "NIVEL00001",   1u},

        /* 000007: OK, tres lineas */
        {"000007", "SERRUCHO01",   2u},
        {"000007", "LIJA000001",  10u},
        {"000007", "GUANTES001",   5u},

        /* 000008: FALLA en la ULTIMA linea (36 > 35): las dos primeras NO deben descontarse */
        {"000008", "SERRUCHO01",   1u},
        {"000008", "LIJA000001",  10u},
        {"000008", "GUANTES001",  36u},

        /* 000009: FALLA en la linea del MEDIO (producto con stock 0): la 1ra no debe descontarse */
        {"000009", "ANTEOJOS01",   2u},
        {"000009", "LLAVEINGL1",   1u},
        {"000009", "ZAPATO0001",   1u},

        /* 000010: OK, cantidades exactas en el limite (999 es el maximo de %03u) */
        {"000010", "TORNILLO01", 150u},
        {"000010", "CLAVOS0001", 999u},

        /* 000011: FALLA, producto inexistente en la ULTIMA linea */
        {"000011", "AMOLADORA1",   1u},
        {"000011", "INEXISTE01",   1u},

        /* 000012: FALLA, producto inexistente en la PRIMERA linea */
        {"000012", "FANTASMA01",   1u},
        {"000012", "MARTILLO01",   1u},

        /* 000013: FALLA, producto inexistente en el MEDIO */
        {"000013", "ANTEOJOS01",   1u},
        {"000013", "NOEXISTE01",   5u},
        {"000013", "ZAPATO0001",   1u},

        /* 000014: OK, pedido grande de 6 lineas, agota stock; toca el 1er y el ultimo registro del archivo */
        {"000014", "ANTEOJOS01",  12u},
        {"000014", "ZAPATO0001",   6u},
        {"000014", "AMOLADORA1",   3u},
        {"000014", "TALADRO001",   1u},
        {"000014", "PINZA00001",   5u},
        {"000014", "MARTILLO01",   8u},

        /* 000015: FALLA, MARTILLO01 quedo en 0 tras el pedido 14 */
        {"000015", "MARTILLO01",   1u},

        /* 000016: FALLA, producto con stock 0 desde el inicio, una sola linea */
        {"000016", "LLAVEINGL1",   1u},

        /* 000017: OK, cinco lineas, deja stock remanente en algunos productos */
        {"000017", "CINTAMET01",  20u},
        {"000017", "DESTORN001",  10u},
        {"000017", "GUANTES001",  30u},
        {"000017", "LIJA000001",  40u},
        {"000017", "SERRUCHO01",   3u},

        /* 000018: FALLA, es el ULTIMO pedido del archivo (prueba el procesamiento final fuera del while) */
        {"000018", "TORNILLO01",   1u},
        {"000018", "CLAVOS0001",   1u}
    };

    FILE *archivo;
    size_t i;
    size_t cantidad;

    cantidad = sizeof pedidos / sizeof pedidos[0];

    archivo = fopen(rutaPedidos, "w");

    if (!archivo)
    {
        perror(rutaPedidos);
        return INFRA_ERROR_APERTURA;
    }

    for (i = 0; i < cantidad; i++)
    {
        if (pedidos[i].cantidad > 999u)
        {
            fprintf(stderr, "Cantidad fuera del rango permitido.\n");
            fclose(archivo);
            return INFRA_ERROR_GENERACION;
        }

        if (fprintf(archivo, FMT_ESCRIBIR_LINEA,
                    pedidos[i].codigo, pedidos[i].codigoProducto, pedidos[i].cantidad) < 0)
        {
            perror(rutaPedidos);
            fclose(archivo);
            return INFRA_ERROR_GENERACION;
        }
    }

    if (fclose(archivo) != 0)
    {
        perror(rutaPedidos);
        return INFRA_ERROR_GENERACION;
    }

    return INFRA_TODO_OK;
}

int __infra_cargarDesdeArchivoDesordenado(ABB *raiz, const char *ruta)
{
    Producto leido;
    EntradaIdx aEscribir;
    FILE *src;
    unsigned long registroActual;
    size_t resultado;

    src = fopen(ruta, "rb");
    if (!src)
    {
        perror(ruta);
        return INFRA_ERROR_APERTURA;
    }

    rewind( src );
    registroActual = 1;
    while ( ( resultado = fread(&leido, 1, sizeof leido, src) ) == sizeof leido )
    {
        aEscribir.numeroRegistro = registroActual;
        strcpy(aEscribir.codigoProducto, leido.codigo);

        if ( abb_insertar(raiz, &aEscribir, sizeof(aEscribir), __cmp_entradasIdx) != ABB_TODO_OK )
        {
            fclose(src);
            return INFRA_ERROR_ARBOL;
        }

        registroActual++;
    }

    if (ferror(src))
    {
        perror(ruta);
        fclose(src);
        return INFRA_ERROR_LECTURA;
    }

    if (resultado != 0)
    {
        fprintf(stderr, "El archivo contiene un registro incompleto.\n");
        fclose(src);
        return INFRA_ERROR_LECTURA;
    }

    if ( fclose ( src ) != 0 )
    {
        perror(ruta);
        return INFRA_ERROR_LECTURA;
    }
    
    return INFRA_TODO_OK;
}

int infra_generarIndice(const char *rutaProductos, const char *rutaIdx)
{
    ABB idx;

    abb_inicializar(&idx);

    if ( __infra_cargarDesdeArchivoDesordenado(&idx, rutaProductos) != INFRA_TODO_OK)
    {
        abb_destruir(&idx);
        return INFRA_ERROR_GENERACION;
    }
    
    if ( abb_grabarEnArchivoOrdenado(&idx, rutaIdx) != ABB_TODO_OK )
    {
        abb_destruir(&idx);
        return INFRA_ERROR_GENERACION;
    }

    abb_destruir(&idx);

    return INFRA_TODO_OK;
}

int infra_listarProductos(const char *ruta)
{
    FILE *archivo;
    Producto producto;
    size_t bytes;

    archivo = fopen(ruta, "rb");

    if (!archivo)
    {
        perror(ruta);
        return INFRA_ERROR_APERTURA;
    }

    printf("%-*s | %-*s | %8s | %10s\n",
           MAX_CARACTERES_CODPROD, "CODIGO",
           MAX_CARACTERES_DESCRIPCION, "DESCRIPCION",
           "STOCK", "PRECIO");

    printf("---------------------------------------------------------------\n");

    while ((bytes = fread(&producto, 1, sizeof producto, archivo)) == sizeof producto)
    {
        printf("%-*s | %-*s | %8u | %10.2f\n",
               MAX_CARACTERES_CODPROD, producto.codigo,
               MAX_CARACTERES_DESCRIPCION, producto.descripcion,
               producto.stock, producto.precio);
    }

    if (ferror(archivo))
    {
        perror(ruta);
        fclose(archivo);
        return INFRA_ERROR_LECTURA;
    }

    if (bytes != 0)
    {
        fprintf(stderr, "El archivo contiene un registro incompleto.\n");
        fclose(archivo);
        return INFRA_ERROR_LECTURA;
    }

    if (fclose(archivo) != 0)
    {
        perror(ruta);
        return INFRA_ERROR_LECTURA;
    }

    return INFRA_TODO_OK;
}

int infra_listarPedidos(const char *ruta)
{
    FILE *archivo;
    char linea[MAX_CARACTERES_CODPED
             + MAX_CARACTERES_CODPROD
             + 3 + 3];

    archivo = fopen(ruta, "r");

    if (!archivo)
    {
        perror(ruta);
        return INFRA_ERROR_APERTURA;
    }

    printf("REGISTROS DE PEDIDOS\n");
    printf("--------------------\n");

    while (fgets(linea, sizeof linea, archivo))
    {
        fputs(linea, stdout);
    }

    if (ferror(archivo))
    {
        perror(ruta);
        fclose(archivo);
        return INFRA_ERROR_LECTURA;
    }

    if (fclose(archivo) != 0)
    {
        perror(ruta);
        return INFRA_ERROR_LECTURA;
    }

    return INFRA_TODO_OK;
}

int infra_listarIndice(const char *ruta)
{
    FILE *archivo;
    EntradaIdx entrada;
    size_t bytes;

    archivo = fopen(ruta, "rb");

    if (!archivo)
    {
        perror(ruta);
        return INFRA_ERROR_APERTURA;
    }

    printf("%-*s | %s\n",
           MAX_CARACTERES_CODPROD, "CODIGO", "NRO. REGISTRO");

    printf("-------------------------------------\n");

    while ((bytes = fread(&entrada, 1, sizeof entrada, archivo)) == sizeof entrada)
    {
        printf("%-*s | %lu\n",
               MAX_CARACTERES_CODPROD,
               entrada.codigoProducto,
               entrada.numeroRegistro);
    }

    if (ferror(archivo))
    {
        perror(ruta);
        fclose(archivo);
        return INFRA_ERROR_LECTURA;
    }

    if (bytes != 0)
    {
        fprintf(stderr, "El archivo contiene una entrada incompleta.\n");
        fclose(archivo);
        return INFRA_ERROR_LECTURA;
    }

    if (fclose(archivo) != 0)
    {
        perror(ruta);
        return INFRA_ERROR_LECTURA;
    }

    return INFRA_TODO_OK;
}

int infra_listarPedidosRealizados(const char *ruta)
{
    FILE *archivo;
    char linea[MAX_BUFFER];

    archivo = fopen(ruta, "r");

    if (!archivo)
    {
        perror(ruta);
        return INFRA_ERROR_APERTURA;
    }

    printf("REGISTROS DE PEDIDOS REALIZADOS\n");
    printf("-------------------------------\n");

    while (fgets(linea, sizeof linea, archivo))
    {
        fputs(linea, stdout);
    }

    if (ferror(archivo))
    {
        perror(ruta);
        fclose(archivo);
        return INFRA_ERROR_LECTURA;
    }

    if (fclose(archivo) != 0)
    {
        perror(ruta);
        return INFRA_ERROR_LECTURA;
    }

    return INFRA_TODO_OK;
}

int infra_listarPedidosFaltantes(const char *ruta)
{
    FILE *archivo;
    char linea[MAX_CARACTERES_CODPED
             + MAX_CARACTERES_CODPROD
             + 3 + 3];

    archivo = fopen(ruta, "r");

    if (!archivo)
    {
        perror(ruta);
        return INFRA_ERROR_APERTURA;
    }

    printf("REGISTROS DE PEDIDOS FALTANTES\n");
    printf("------------------------------\n");

    while (fgets(linea, sizeof linea, archivo))
    {
        fputs(linea, stdout);
    }

    if (ferror(archivo))
    {
        perror(ruta);
        fclose(archivo);
        return INFRA_ERROR_LECTURA;
    }

    if (fclose(archivo) != 0)
    {
        perror(ruta);
        return INFRA_ERROR_LECTURA;
    }

    return INFRA_TODO_OK;
}