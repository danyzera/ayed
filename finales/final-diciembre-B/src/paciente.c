#include <colaprioridades.h>
#include <paciente.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINEA   128
#define DELIMITADOR ";"

static int compararPacientes(const void* p1, const void* p2)
{
    const Paciente  *pri,
                    *seg;

    pri = (const Paciente*) p1;
    seg = (const Paciente*) p2;

    return ( pri->dni > seg->dni ) - ( pri->dni < seg->dni );
}

static void cambiarUrgenciaPaciente(void* p, void* u)
{
    Paciente* modificado;
    char*   urgenciaModificada;

    modificado = (Paciente*) p;
    urgenciaModificada = (char*) u;

    modificado->urgencia = *urgenciaModificada;
}

static int manejarLlegada(ColaP* llegadas, char* datosEvento)
{
    Paciente    leido;
    char        *campo;
    char        *fin;
    char        tipoPrioridad;

    if ( !datosEvento || !*datosEvento )
    {
        return PACIENTE_ERR_ARGS;
    }

    campo = strtok(datosEvento, DELIMITADOR);
    if ( !campo )
    {
        return PACIENTE_ERR_PARSE;
    }

    leido.dni = (unsigned) strtoul(campo, &fin, 10);
    if ( campo == fin )
    {
        return PACIENTE_ERR_PARSE;
    }

    campo = strtok(NULL, DELIMITADOR);
    if ( !campo )
    {
        return PACIENTE_ERR_PARSE;
    }

    strncpy(leido.apellido, campo, sizeof(leido.apellido) - 1);
    leido.apellido[sizeof(leido.apellido) - 1] = '\0';

    campo = strtok(NULL, DELIMITADOR);
    if ( !campo )
    {
        return PACIENTE_ERR_PARSE;
    }

    tipoPrioridad = *campo;
    leido.urgencia = tipoPrioridad;

    switch ( tipoPrioridad )
    {
        case 'V':
            if ( colap_encolar(llegadas, &leido, sizeof(leido), 2)
                != COLAP_EXITO )
            {
                return PACIENTE_ERR_COLA;
            }
            break;
        case 'A':
            if ( colap_encolar(llegadas, &leido, sizeof(leido), 1)
                != COLAP_EXITO )
            {
                return PACIENTE_ERR_COLA;
            }
            break;
        case 'R':
            if ( colap_encolar(llegadas, &leido, sizeof(leido), 0)
                != COLAP_EXITO )
            {
                return PACIENTE_ERR_COLA;
            }
            break;
        default:
            return PACIENTE_ERR_PARSE;
            break;
    }

    return PACIENTE_EXITO;
}

static void escribirFalta(FILE* atenciones)
{
    fprintf(atenciones, "SIN PACIENTES\n");
}

static void escribirAtencion(Paciente* escrito, FILE* atenciones)
{
    fprintf(atenciones, "%u;%s;%c\n", escrito->dni, escrito->apellido, escrito->urgencia);
}

static void escribirPendiente(Paciente* escrito, FILE* atenciones)
{
    fprintf(atenciones, "EN ESPERA;%u;%s;%c\n", escrito->dni, escrito->apellido, escrito->urgencia);
}

static void manejarRetiro(ColaP* llegadas, char* datosEvento, FILE* atenciones)
{
    Paciente borrado;
    char    *fin,
            *campoDni;

    memset(&borrado, 0, sizeof(borrado));

    campoDni = strtok(datosEvento, DELIMITADOR);
    if ( !campoDni )
    {
        return;
    }

    borrado.dni = (unsigned) strtoul(campoDni, &fin, 10);
    if ( fin == campoDni )
    {
        return;
    }

    if ( colap_borrar(llegadas, &borrado, sizeof(borrado), compararPacientes) != COLAP_EXITO )
    {
        return;
    }

    fprintf(atenciones, "RETIRADO;%u;%s;%c\n", borrado.dni, borrado.apellido, borrado.urgencia);
}

static void manejarCambio(ColaP* llegadas, char* datosEvento)
{
    Paciente borrado;
    char    *campo,
            *fin,
            *campoDni;
    char    tipoPrioridad;

    campoDni = strtok(datosEvento, DELIMITADOR);
    if ( !campoDni )
    {
        return;
    }

    borrado.dni = (unsigned) strtoul(campoDni, &fin, 10);
    campo = strtok(NULL, DELIMITADOR);
    if ( !campo )
    {
        return;
    }

    tipoPrioridad = *campo;
    borrado.urgencia = tipoPrioridad;

    switch( tipoPrioridad )
    {
        case 'V':
            colap_cambiarPrioridad(llegadas, &borrado, sizeof(borrado), 2, compararPacientes, cambiarUrgenciaPaciente, &tipoPrioridad);
            break;
        case 'A':
            colap_cambiarPrioridad(llegadas, &borrado, sizeof(borrado), 1, compararPacientes, cambiarUrgenciaPaciente, &tipoPrioridad);
            break;
        case 'R':
            colap_cambiarPrioridad(llegadas, &borrado, sizeof(borrado), 0, compararPacientes, cambiarUrgenciaPaciente, &tipoPrioridad);
            break;
    }

}

int paciente_realizarAtencion(const char* ruta, const char* rutaSalida)
{
    FILE        *eventos,
                *atenciones;
    char        linea[MAX_LINEA];
    char        tipoEvento;
    char        *datosEvento;
    ColaP       llegadas;
    Paciente    atendido;
    int         resultado;

    if ( !ruta || !rutaSalida )
    {
        return PACIENTE_ERR_ARGS;
    }

    eventos = fopen(ruta, "rt");
    if ( !eventos )
    {
        return PACIENTE_ERR_ARCH;
    }

    atenciones = fopen(rutaSalida, "wt");
    if ( !atenciones )
    {
        fclose(eventos);
        return PACIENTE_ERR_ARCH;
    }

    if ( colap_inicializar(&llegadas, 3) != COLAP_EXITO ) /* Prioridades verde, rojo, amarillo */
    {
        fclose(atenciones);
        fclose(eventos);
        return PACIENTE_ERR_COLA;
    }

    while ( fgets(linea, sizeof(linea), eventos) )
    {
        linea[strcspn(linea, "\r\n")] = '\0';
        /* Dado que todos los registros son validos, no hace falta complejizar la interpretacion */
        tipoEvento = linea[0];

        switch ( tipoEvento )
        {
            case 'L':
                datosEvento =  &linea[2];
                if ( ( resultado = manejarLlegada(&llegadas, datosEvento) )
                    != PACIENTE_EXITO )
                {
                    return resultado;
                }
                break;
            case 'A':
                if ( colap_desencolar(&llegadas, &atendido, sizeof(atendido)) != COLAP_EXITO )
                {
                    escribirFalta(atenciones);
                }
                else
                {
                    escribirAtencion(&atendido, atenciones);
                }
                break;
            case 'R':
                datosEvento = &linea[2];
                manejarRetiro(&llegadas, datosEvento, atenciones);
                break;
            case 'C':
                datosEvento = &linea[2];
                manejarCambio(&llegadas, datosEvento);
                break;
        }
    }

    while ( colap_desencolar(&llegadas, &atendido, sizeof(atendido)) == COLAP_EXITO )
    {
        escribirPendiente(&atendido, atenciones);
    }

    colap_destruir(&llegadas);
    fclose(atenciones);
    fclose(eventos);

    return PACIENTE_EXITO;
}
