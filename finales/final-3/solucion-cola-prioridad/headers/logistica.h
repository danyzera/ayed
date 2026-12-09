#ifndef LOGISTICA_H_INCLUDED
#define LOGISTICA_H_INCLUDED

#define LOGISTICA_SEPARADOR_PARAMETROS      ","
#define LOGISTICA_DELIMITADOR               '|'
#define LOGISTICA_DELIMITADOR_TOKEN         "|"
#define LOGISTICA_CLAVE_INGRESO             "ING"
#define LOGISTICA_CLAVE_DESPACHO            "DES"

#define LOGISTICA_FMT_INGRESO       "%s%c%s%c%u%c%c\n"
#define LOGISTICA_FMT_VACIO         "%s%c%u%c%s\n" /* DES|destino|VACIO */
#define LOGISTICA_FMT_INCOMPLETO    "%s%c%u%c%s%c%hu%c%hu\n" /* DES|destino|INCOMPLETO|K|N */

#define MAX_CODIGO              10

typedef struct sPaquete
{
    char        codigo[MAX_CODIGO+1];
    unsigned    destino;
    char        tipo;
} Paquete;

#define LOGISTICA_EXITO             0
#define LOGISTICA_ERR_ARCH          1
#define LOGISTICA_ERR_ARGS          2
#define LOGISTICA_ERR_COLA          3
#define LOGISTICA_ERR_PARSE         4
#define LOGISTICA_ERR_MEM           5

int logistica_manejarSalida(int codigoError);
int logistica_procesarOperaciones(const char* rutaOperaciones, const char* rutaIneficientes, const char* rutaPendientes);

#endif