#ifndef ALUMNO_H_INCLUDED
#define ALUMNO_H_INCLUDED

/**
* La idea de esta biblioteca es abstraer a la aplicación del uso de un árbol.
*/

#include <abb.h>

#define ALU_EXITO               0
#define ALU_ERR_ARGS            1
#define ALU_ERR_ARCH            2
#define ALU_ERR_ABB             3
#define ALU_ERR_VAL             4

#define ALU_APELLIDO_LEN        20
#define ALU_NOMBRE_LEN          20

#define ALU_DNI_MAX             99999999

typedef struct sAlumno
{
    unsigned        dni; /* unsigned short no alcanza */
    char            apellido[ALU_APELLIDO_LEN + 1],
                    nombre[ALU_NOMBRE_LEN + 1];
    unsigned short  carrera; /* acá sí, van del 100 al 999 */
    float           promedio;
} Alumno;

typedef ABB Alumnos;

typedef int (*ALU_CMP)(const void*, const void*);

int alumnos_utils_generarLotePrueba(const char* ruta);

void alumnos_manejarError(int codigo);

void alumnos_inicializar(Alumnos* alumnos);

int alumnos_cargarDesdeArchivoBinarioOrdenado(Alumnos* alumnos, const char* ruta, ALU_CMP orden);

void alumnos_mostrar(const Alumnos* alumnos);

int alumnos_buscarSegunAtributo(const Alumnos* alumnos, Alumno* buscado, ALU_CMP cmpAtributo);

void alumnos_finalizar(Alumnos* alumnos);

#endif // ALUMNO_H_INCLUDED
