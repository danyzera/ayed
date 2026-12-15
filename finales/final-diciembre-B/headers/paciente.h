#ifndef PACIENTE_H_INCLUDED
#define PACIENTE_H_INCLUDED

#define PACIENTE_MAX_APELLIDO       30

typedef enum
{
    PACIENTE_EXITO = 0,
    PACIENTE_ERR_ARGS,
    PACIENTE_ERR_ARCH,
    PACIENTE_ERR_COLA,
    PACIENTE_ERR_PARSE
} PACIENTE_SALIDA;

typedef struct
{
    unsigned    dni;
    char        apellido[PACIENTE_MAX_APELLIDO + 1];
    char        urgencia;
} Paciente;

int paciente_realizarAtencion(const char* ruta, const char* rutaSalida);

#endif // PACIENTE_H_INCLUDED
