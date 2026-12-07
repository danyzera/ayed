#ifndef DEUDA_H_INCLUDED
#define DEUDA_H_INCLUDED

#include <fecha.h>

#define DEUDA_EXITO         0
#define DEUDA_ERR_ARCH      1
#define DEUDA_ERR_LISTA     2
#define DEUDA_ERR_CRP       3
#define DEUDA_ERR_PARAMS    4

#define FMT_DEUDA_ENTRADA       "%-10s%-3hhu%-30s%-10u%02hhu/%02hhu/%02hu\t%.2f"
#define DEUDA_SEPARADOR_SALIDA  '|'

#define PATENTE_LEN         7
#define TITULAR_LEN         25

typedef enum
{
    CRP_DNI,
    CRP_DNI_PAT
} Correspondencia;

typedef struct
{
    char            patente[PATENTE_LEN+1];
    unsigned char   nroCuota;
    char            titular[TITULAR_LEN+1];
    unsigned int    dni;
    Fecha           vto;
    float           importe;
} Deuda;

int deuda_generarLote(const char* ruta);
void deuda_manejarError(int error);
int deuda_generarSalida(const char* rutaEntrada, const char* rutaSalida, Correspondencia orden);
void deuda_mostrarEntrada(const char* ruta);
void deuda_mostrarSalida(const char* ruta);

#endif