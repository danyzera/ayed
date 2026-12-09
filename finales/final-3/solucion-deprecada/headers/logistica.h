#ifndef LOGISTICA_H_INCLUDED
#define LOGISTICA_H_INCLUDED

#define LOGISTICA_DELIMITADOR       '|'
#define LOGISTICA_DELIMITADOR_TOKEN "|"

#define LOGISTICA_FMT_INGRESO       "%s%c%s%c%u%c%c\n"
#define LOGISTICA_FMT_VACIO         "%s%c%u%c%s\n" /* DES|destino|VACIO */
#define LOGISTICA_FMT_INCOMPLETO    "%s%c%u%c%s%c%hu%c%hu\n" /* DES|destino|INCOMPLETO|K|N */

#define LOGISTICA_CLAVE_INGRESO     "ING"
#define LOGISTICA_CLAVE_DESPACHO    "DES"

#define LOGISTICA_EXITO             0
#define LOGISTICA_ERR_ARCH          1
#define LOGISTICA_ERR_PARAMS        2
#define LOGISTICA_ERR_PARSE         3
#define LOGISTICA_ERR_LISTA         4
#define LOGISTICA_ERR_MEM           5

#define MAX_CODIGO                  10

typedef struct
{
    char        codigo[MAX_CODIGO+1];
    unsigned    destino;
    char        tipo;
} Paquete; /* Un paquete tiene un código, un destino, y un tipo... */

void logistica_manejarError(int codigoError);
int logistica_procesarOperaciones(const char* rutaOperaciones, const char* rutaIneficientes, const char* rutaPendientes);

#endif