#include "../headers/alumno.h"
#include "../headers/arbol.h"
#include "../headers/utilitarias.h"
#include <stdio.h>
#include <stdlib.h>

#define PATH_ARCH_ALUMNOS "file/dat/alumnos.dat"
#define PATH_ARCH_INDICE "file/idx/alumnos.idx"

int __alu_cmpEntradaIndice(const void *a, const void *b)
{
    const EntradaIdx *e1 = a;
    const EntradaIdx *e2 = b;

    if (e1->dni < e2->dni) return -1;
    if (e1->dni > e2->dni) return 1;

    return 0;
}

void imprimirMensaje(int res);
void opAlta(FILE * baseDeDatos, ABB * indiceEnMemoria);
void opBaja(FILE * baseDeDatos, ABB * indiceEnMemoria);
void opAgregarMateria(FILE * baseDeDatos, ABB * indiceEnMemoria);
void opListarIndice(ABB * indiceEnMemoria);
void opListarAlumnos(FILE * baseDeDatos);
void opEliminarUltimoIngresado(FILE * baseDeDatos, ABB * indiceEnMemoria);

int main()
{
    FILE * baseDeDatos;
    
    const char opciones [][TAM_MENU] = {"ABEILUS",
                                        "Alta",
                                        "Baja",
                                        "Agregar Materia",
                                        "Listar Indice",
                                        "Listar Alumnos",
                                        "Eliminar el ultimo ingresado",
                                        "Salir"};
    char op;
    ABB indiceEnMemoria;
    
    /* Descomentar para generar nuevamente una base de datos, y el índice persistente asociado */
    // alu_restaurarPrueba(PATH_ARCH_ALUMNOS, PATH_ARCH_INDICE);
    
    /* En la duración del programa, se estará consultando tanto el archivo en sí como su indice asociado
    Que estara cargado en memoria principal. Se considera que hay un indice persistente de antemano. */
    baseDeDatos = fopen(PATH_ARCH_ALUMNOS, "r+b");
    if (!baseDeDatos)
        exit(1);
    abb_crear(&indiceEnMemoria);
    if( abb_cargarDesdeArchivoOrdenado( &indiceEnMemoria, PATH_ARCH_INDICE, sizeof(EntradaIdx), __alu_cmpEntradaIndice ) != TODO_OK )
    {
        abb_vaciar(&indiceEnMemoria);
        exit(1);
    }

    do{
        op=menu(opciones, "Menu Principal");
        switch (op)
        {
            case 'A':
                opAlta(baseDeDatos, &indiceEnMemoria);
                break;
            case 'B':
                opBaja(baseDeDatos, &indiceEnMemoria);
                break;
            case 'E':
                opAgregarMateria(baseDeDatos, &indiceEnMemoria);
                break;
            case 'I':
                opListarIndice(&indiceEnMemoria);
                break;
            case 'L':
                opListarAlumnos(baseDeDatos);
                break;
            case 'U':
                opEliminarUltimoIngresado(baseDeDatos, &indiceEnMemoria);
                break;
        }
    }while(op!='S');

    abb_grabarEnArchivoOrdenado(&indiceEnMemoria, PATH_ARCH_INDICE);

    abb_vaciar(&indiceEnMemoria);

    fclose(baseDeDatos);

    return 0;
}

void opAlta(FILE * baseDeDatos, ABB * indiceEnMemoria)
{
    int res;
    Alumno insertado;
    alu_ingresar(&insertado);
    res = alu_alta(&insertado, baseDeDatos, indiceEnMemoria);
    imprimirMensaje(res);
    limpiarConsola();
}

void opBaja(FILE * baseDeDatos, ABB * indiceEnMemoria)
{
    int res;
    Alumno darDeBaja;
    alu_ingresarPorDni(&darDeBaja);
    res = alu_baja(&darDeBaja, baseDeDatos, indiceEnMemoria);
    imprimirMensaje(res);
    limpiarConsola();
}

void opAgregarMateria(FILE * baseDeDatos, ABB * indiceEnMemoria)
{
    int res;
    Alumno agregarleMateria;
    alu_ingresarPorDni(&agregarleMateria);
    res = alu_agregarMateria(&agregarleMateria, baseDeDatos, indiceEnMemoria);
    imprimirMensaje(res);
    limpiarConsola();
}

void __mostrarDni(const void * contenido)
{
    EntradaIdx *entrada = (EntradaIdx*)contenido;
    printf("%u", entrada->dni);
}

void opListarIndice(ABB * indiceEnMemoria)
{
    printf("\n\n");
    abb_graficar(indiceEnMemoria, __mostrarDni);
    pausa("\n\n");
    limpiarConsola();
}

void opListarAlumnos(FILE * baseDeDatos)
{
    printf("\n\n");
    alu_mostrarLote(baseDeDatos);
    pausa("\n\n");
    limpiarConsola();
}

void opEliminarUltimoIngresado(FILE * baseDeDatos, ABB * indiceEnMemoria)
{
    int res;
    res = alu_bajaUltimo(baseDeDatos, indiceEnMemoria);
    imprimirMensaje(res);
    limpiarConsola();
}

void imprimirMensaje(int res)
{
    switch(res)
    {
        case TODO_OK: pausa("Operacion realizada correctamente.");
                break;
        case SIN_MEM: pausa("Error de memoria.");
                break;
        case ERROR_ARCHIVO: pausa("Error en el archivo.");
                break;
        case DUPLICADO: pausa("Registro duplicado.");
                break;
        case NO_EXISTE: pausa("Registro inexistente.");
                break;
        default: pausa("Error desconocido.");
                break;
    }
}