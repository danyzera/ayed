#include <puntaje.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UNO "file/txt/lote_base.txt"
#define DOS "file/txt/lote_ceros.txt"
#define TRES "file/txt/lote_duplicado_empeora.txt"
#define CUATRO "file/txt/lote_duplicado_expulsado.txt"
#define CINCO "file/txt/lote_duplicado_mejora.txt"
#define SEIS "file/txt/lote_empates_corte.txt"
#define SIETE "file/txt/lote_grande_repetitivo.txt"
#define OCHO "file/txt/lote_menos_que_n.txt"
#define NUEVE "file/txt/lote_orden_creciente.txt"
#define DIEZ "file/txt/lote_orden_decreciente.txt"
#define ONCE "file/txt/lote_tamanyo_uno.txt"
#define DOCE "file/txt/lote_vacio.txt"

#define MAX_BUFFER_REGISTRO 1024
#define DELIMITADOR ';'

void interpretarRegistro(Puntaje *registro, char *buffer);
void procesarLote(const char *ruta);

int main()
{

    printf("\n\nLOTE BASE\n\n");
    procesarLote(UNO);

    printf("\n\nLOTE CEROS\n\n");
    procesarLote(DOS);

    printf("\n\nLOTE CON DUPLICADO QUE EMPEORA PUNTAJE\n\n");
    procesarLote(TRES);

    printf("\n\nLOTE CON DUPLICADO QUE ES SOBREPASADO PERO VUELVE\n\n");
    procesarLote(CUATRO);

    printf("\n\nLOTE CON DUPLICADO QUE MEJORA PUNTAJE\n\n");
    procesarLote(CINCO);

    printf("\n\nLOTE CON EMPATES EN EL CORTE\n\n");
    procesarLote(SEIS);

    printf("\n\nLOTE GRANDE CON VARIAS INICIALES DUPLICADAS\n\n");
    procesarLote(SIETE);

    printf("\n\nLOTE MENOS QUE N\n\n");
    procesarLote(OCHO);

    printf("\n\nLOTE CRECIENTE\n\n");
    procesarLote(NUEVE);

    printf("\n\nLOTE DECRECIENTE\n\n");
    procesarLote(DIEZ);

    printf("\n\nLOTE DE TAMANYO UNO\n\n");
    procesarLote(ONCE);

    printf("\n\nLOTE VACIO\n\n");
    procesarLote(DOCE);
    
    return 0;
}

void interpretarRegistro(Puntaje *registro, char *buffer)
{
    char    *cursor,
            *pfin;

    cursor = buffer;
    while ( *cursor && *cursor != DELIMITADOR ) cursor++;
    *cursor = '\0';
    strcpy(registro->iniciales, buffer);

    buffer = ++cursor;
    while ( *cursor && *cursor != DELIMITADOR ) cursor++;
    *cursor = '\0';
    registro->puntaje = (unsigned) strtoul(buffer, &pfin, 10);
}

void procesarLote(const char *ruta)
{
    TablaPuntaje    tabla;
    unsigned        tamanyoTabla;
    
    Puntaje         registro;
    char            buffer[MAX_BUFFER_REGISTRO],
                    *fin;
    size_t          saltoDeLinea;
    
    FILE            *stream;

    stream = fopen(ruta, "r");
    if ( !stream ) return;

    fgets(buffer, sizeof(buffer), stream);
    saltoDeLinea = strcspn(buffer, "\r\n");
    buffer[saltoDeLinea] = '\0';
    tamanyoTabla = (unsigned) strtoul(buffer, &fin, 10);

    tabla_crear(&tabla, tamanyoTabla);

    while ( fgets(buffer, sizeof(buffer), stream) )
    {
        saltoDeLinea = strcspn(buffer, "\r\n");
        buffer[saltoDeLinea] = '\0';
        interpretarRegistro(&registro, buffer);
        tabla_agregar(&tabla, &registro);
    }

    tabla_imprimir(&tabla);
    tabla_vaciar(&tabla);

    fclose(stream);
}