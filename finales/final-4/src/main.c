#include <alumno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <utils.h>

#define RUTA_LOTE           "lote_prueba.dat"
#define EPSILON             1e-10f

/* Comparaciones para buscar elementos no clave */

static int compararAlumnosDni(const void* x, const void* y)
{
    const Alumno    *pri,
                    *seg;

    pri = (const Alumno*) x;
    seg = (const Alumno*) y;

    return ( pri->dni > seg->dni ) - ( pri->dni < seg->dni );
}

static int compararAlumnosCarrera(const void* x, const void* y)
{
    const Alumno    *pri,
                    *seg;

    pri = (const Alumno*) x;
    seg = (const Alumno*) y;

    return ( pri->carrera > seg->carrera ) - ( pri->carrera < seg->carrera );
}

static int compararAlumnosPromedio(const void* x, const void* y)
{
    const Alumno    *pri,
                    *seg;

    pri = (const Alumno*) x;
    seg = (const Alumno*) y;

    if ( fabsf( pri->promedio - seg->promedio ) <= EPSILON )
    {
        return 0;
    }
    else if ( pri->promedio > seg->promedio )
    {
        return 1;
    }
    else
    {
        return -1;
    }
}

/* Comparación para cargar el árbol (el orden que tienen los registros del archivo inicialmente; la clave dicho de otra forma). */

static int compararAlumnos(const void* a, const void* b)
{
    const Alumno    *pri,
                    *seg;
    int             resultado;

    pri = (const Alumno*) a;
    seg = (const Alumno*) b;

    resultado = strcmp(pri->apellido, seg->apellido);
    if ( resultado != 0 )
    {
        return resultado;
    }

    resultado = strcmp(pri->nombre, seg->nombre);
    if ( resultado != 0 )
    {
        return resultado;
    }

    return ( pri->dni > seg->dni ) - ( pri->dni < seg->dni );
}

int main()
{
    /* Menúes */
    const char      opciones[][MENU_LEN] = { "CBX", "Cargar desde lote.", "Buscar dato no clave.", "Salir." },
                    opcionesBusqueda[][MENU_LEN] = { "DCPX", "DNI.", "Carrera.", "Promedio.", "Volver." };
    /* Opciones */
    char            opcionElegida,
                    opcionElegidaBusqueda,
                    opcionFinDePrograma;
    /* Llanamente un árbol, o sea puntero a nodo */
    Alumnos         alumnos;
    /* Pasamanos de códigos de error */
    int             respuesta;
    /* Datos buscados */
    Alumno          buscado;
    /* Generico para unificar la busqueda */
    ALU_CMP         compararBuscado;

    if ( ( respuesta = alumnos_utils_generarLotePrueba(RUTA_LOTE) ) != ALU_EXITO )
    {
        alumnos_manejarError(respuesta);
        exit(1);
    }

    opcionFinDePrograma = opciones[0][strcspn(opciones[0], "\0") - 1];
    alumnos_inicializar(&alumnos);

    do
    {

        opcionElegida = menu(opciones, "APLICACION DE CARGA Y BUSQUEDA DE ALUMNOS");

        switch ( opcionElegida )
        {
            case 'C':
                if ( ( respuesta = alumnos_cargarDesdeArchivoBinarioOrdenado(&alumnos, RUTA_LOTE, compararAlumnos) )
                    != ALU_EXITO )
                {
                    alumnos_manejarError(respuesta);
                    alumnos_finalizar(&alumnos);
                    exit(1);
                }
                alumnos_mostrar(&alumnos);
                pausar("Presione una tecla para continuar: ");
                break;
            case 'B':   /* Tomo por esta opción toda la segunda parte de la consigna: buscar el nodo, informar los datos del encontrado, y mostrar el subarbol. */
                        /* Todo lo mencionado está embebido en la primitiva alumnos_buscarSegunAtributo. */
                opcionElegidaBusqueda = menu(opcionesBusqueda, "¿QUE ATRIBUTO DESEA BUSCAR?");
                if ( opcionElegidaBusqueda != 'X' )
                {
                    switch ( opcionElegidaBusqueda ) /* Este manejo de entrada tan manual es simplemente para reutilizar la misma primitiva */
                    {                                /* El TDA alumnos ofrece el contrato, que es flexible, y es la aplicación la que se adapta */
                        case 'D':
                            printf("Ingrese el DNI a buscar: ");
                            scanf("%u", &buscado.dni);
                            while ( getchar() != '\n' );
                            compararBuscado = compararAlumnosDni;
                            break;

                        case 'C':
                            printf("Ingrese la carrera a buscar: ");
                            scanf("%hu", &buscado.carrera);
                            while ( getchar() != '\n' );
                            compararBuscado = compararAlumnosCarrera;
                            break;
                        case 'P':
                            printf("Ingrese el promedio a buscar: ");
                            scanf("%f", &buscado.promedio);
                            while ( getchar() != '\n' );
                            compararBuscado = compararAlumnosPromedio;
                            break;
                    }

                    if ( ( respuesta = alumnos_buscarSegunAtributo(&alumnos, &buscado, compararBuscado) )
                            != ALU_EXITO )
                    {
                        alumnos_manejarError(respuesta);
                        alumnos_finalizar(&alumnos);
                        exit(1);
                    }
                }
                pausar("Presione una tecla para continuar: ");
                break;
        }

    } while ( opcionElegida != opcionFinDePrograma );

    alumnos_finalizar(&alumnos);

    return 0;
}