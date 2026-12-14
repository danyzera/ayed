#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <lista.h>

typedef struct
{
    char        nombre[30];
    unsigned    dni;
    float       promedio;
} Alumno;

static void mostrarAlumno(const void* a)
{
    const Alumno* mostrado;

    mostrado = (const Alumno*) a;

    printf("%-20s | %-8u | %.2f\n",
           mostrado->nombre,
           mostrado->dni,
           mostrado->promedio);
}

static int alumnoEsDniPar(const void* a, void* ctx)
{
    (void)ctx;
    const Alumno* filtrado;

    filtrado = (const Alumno*) a;

    return filtrado->dni % 2 == 0;
}

static int alumnoSuperaUmbral(const void* a, void* ctx)
{
    const Alumno* filtrado;
    float* umbral;

    filtrado = (const Alumno*) a;
    umbral = (float*) ctx;

    return filtrado->promedio > *umbral;
}

int main()
{
    Lista   prueba;
    Alumno  alguien[] =     {
                            {"David Lynch", 11222333, 10.05},
                            {"Quentin Tarantino", 99333000, 2},
                            {"Alfred Hitchcock", 11444513, 8.6},
                            {"John Ford", 99000111, 5},
                            {"Yasujiro Ozu", 11222332, 3},
                            {"David Lean", 9000000, 7.4},
                            {"Agnes Varda", 12345678, 2.4},
                            {"Jean-Luc Godard", 6000000, 1.0}
                            };
    int     i;
    float   umbral = 0.0f;

    printf("\n\n=============================================\n");
    printf("\t\tRESOLUCION ITEM A");
    printf("\n=============================================\n\n");

    lista_inicializar(&prueba);

    printf("\n\n>> INSERTANDO ALGUNOS ALUMNOS DE EJEMPLO EN LA LISTA...\n\n");

    for ( i = 0 ; i < (int)(sizeof(alguien) / sizeof(alguien[0])) ; i++ )
    {
        lista_push_front(&prueba, &alguien[i], sizeof(alguien[i]));
    }

    printf("\n\n>>RESULTADOS DE LA INSERCION, EN EL ORDEN EN EL QUE ESTAN CARGADOS:\n\n");

    lista_mostrar(&prueba, mostrarAlumno);

    printf("\n\n>>EJECUCION DE LA PRIMITIVA SOLICITADA, PARA ALUMNOS DE DNI PAR:\n");
    printf("Nota: entre los registros mostrados, deberian aparecer primeros los que esten mas hacia el final en la lista mostrada mas arriba.\n\n");

    lista_mostrarRevesCumpleFiltro(&prueba, mostrarAlumno, alumnoEsDniPar, NULL);

    printf("\n\n>>EJECUCION DE LA PRIMITIVA SOLICITADA, PARA ALUMNOS CUYO PROMEDIO SUPERA UN UMBRAL:\n\n");

    umbral = 7.4f;
    lista_mostrarRevesCumpleFiltro(&prueba, mostrarAlumno, alumnoSuperaUmbral, &umbral);

    printf("\n\n>>CASO BORDE: UMBRAL QUE DEJA AFUERA A TODOS LOS ALUMNOS (15):\n\n");

    umbral = 15.0f;
    lista_mostrarRevesCumpleFiltro(&prueba, mostrarAlumno, alumnoSuperaUmbral, &umbral);

    lista_destruir(&prueba);

    return 0;
}
