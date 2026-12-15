#include "../headers/alumno.h"
#include "../headers/arbol.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int __alu_cmpEntradaIdx(const void *a, const void *b)
{
    const EntradaIdx *e1 = a;
    const EntradaIdx *e2 = b;

    if (e1->dni < e2->dni) return -1;
    if (e1->dni > e2->dni) return 1;

    return 0;
}

void __alu_grabarEntradaIdx(void *info, size_t tamInfo, size_t nivel, void *params)
{
    FILE *idx = params;
    (void)nivel;
    fwrite(info, tamInfo, 1, idx); // La accion generica sobre el dato es escribirlo en el archivo (stream abierto) indice
}

void __alu_crearLote(FILE *lote)
{
    Alumno      generado;
    unsigned    cantidadAleatoriaRegistros,
                limiteInferior,
                limiteSuperior,
                i;

    srand(time(NULL));
    limiteInferior = 100;
    limiteSuperior = 1000;
    cantidadAleatoriaRegistros = limiteInferior + rand() % ( limiteSuperior - limiteInferior + 1 );

    for ( i = 0 ; i < cantidadAleatoriaRegistros ; i++ )
    {
        limiteInferior  = 40000000;
        limiteSuperior  = 50000000;
        generado.dni = limiteInferior + (((unsigned) (rand() & 0x7FFF) << 15) | (unsigned) (rand() & 0x7FFF)) % ( limiteSuperior - limiteInferior + 1 );
        limiteInferior = 1;
        limiteSuperior = 63;
        generado.materias = limiteInferior + rand() % ( limiteSuperior - limiteInferior + 1 );
        limiteInferior = 1;
        limiteSuperior = 10;
        generado.promedio = (float)(
            limiteInferior * 100 +
            ( rand() % ( ( limiteSuperior - limiteInferior ) * 100 + 1 ) )
        ) / 100;
        strcpy( generado.nombre, "Placeholder" );
        strcpy( generado.apellido, "Rodriguez" );
        generado.estado = rand() < RAND_MAX * 0.75 ? 'A' : 'B';
        if ( !fwrite( &generado, sizeof(generado), 1, lote ) ) break;
    }
}

void alu_mostrarLote(FILE *lote)
{
    Alumno  mostrado;

    rewind( lote );

    printf("\n\n==========================================\n");
    printf("============LISTADO DE ALUMNOS============\n");
    printf("==========================================\n\n");
    
    printf("%-10s %-30s %-30s %-15s %-15s %-10s\n", "DNI", "Nombre", "Apellido", "Materias", "Promedio", "Estado");
    while ( fread( &mostrado, sizeof(mostrado), 1, lote ) )
        printf("%-10u %-30s %-30s %-15u %-15.2f %-10c\n", mostrado.dni, mostrado.nombre, mostrado.apellido, mostrado.materias, mostrado.promedio, mostrado.estado);

    printf("\n\n==========================================\n");
    printf("==========FIN LISTADO DE ALUMNOS==========\n");
    printf("==========================================\n\n");
}

void __alu_mostrarIdx(FILE *idx)
{
    EntradaIdx fila;

    rewind( idx );

    printf("\n\n==========================================\n");
    printf("==================INDICE==================\n");
    printf("==========================================\n\n");
    
    printf("%-10s %-30s\n", "DNI", "Registro");
    while ( fread( &fila, sizeof(fila), 1, idx ) )
        printf("%-10u %-10u\n", fila.dni, fila.registro);

    printf("\n\n==========================================\n");
    printf("===============FIN INDICE=================\n");
    printf("==========================================\n\n");
}

int __alu_crearArchIndiceDesdeAlumnos(FILE *alumnos, FILE *idx)
{
    ABB         indiceEnMemoria;
    Alumno      alumno;
    EntradaIdx  entrada;
    unsigned    registro;

    abb_crear( &indiceEnMemoria );

    rewind( alumnos );
    rewind( idx );
    registro = 0;

    while ( fread( &alumno, sizeof(alumno), 1, alumnos ) == 1 )
    {
        entrada.dni = alumno.dni;
        entrada.registro = registro;

        if ( !abb_insertar( &indiceEnMemoria, &entrada, sizeof(entrada), __alu_cmpEntradaIdx) )
        {
            abb_vaciar( &indiceEnMemoria );
            return 0;
        }

        registro++;
    }

    if ( ferror( alumnos ) )
    {
        abb_vaciar( &indiceEnMemoria );
        return 0;
    }

    abb_recorrerEnOrden( &indiceEnMemoria, idx, __alu_grabarEntradaIdx );

    abb_vaciar( &indiceEnMemoria );

    return 1;
}

/* Se encarga de la apertura de los archivos y le envia como parametro el stream a las demas funciones */
/* Crea un archivo nuevo al azar de alumnos.dat, para usar de referencia y luego crear el archivo idx ordenado */
void alu_restaurarPrueba(const char * rutaAlumnos, const char * rutaIndice)
{
    FILE *alumnos, *idx;

    if ( !rutaAlumnos || !rutaIndice ) return;

    alumnos = fopen( rutaAlumnos, "w+b" );
    if ( !alumnos ) return;
    idx = fopen( rutaIndice, "w+b" );
    if ( !idx ) { fclose( alumnos ); return; }
    
    __alu_crearLote( alumnos );

    if ( !__alu_crearArchIndiceDesdeAlumnos( alumnos, idx ) ) { fclose( alumnos ); fclose( idx ); return; }

    printf("\n\n==========PRUEBA RESTAURADA==========\n");
    printf("==============RESULTADO:=============\n\n");
    alu_mostrarLote( alumnos );
    __alu_mostrarIdx( idx );

    fclose( alumnos );
    fclose( idx );
}

void alu_ingresar(Alumno *paraRellenar)
{
    if (!paraRellenar) return;

    printf("Ingrese el DNI del alumno: ");
    scanf("%u", &paraRellenar->dni);
    while (getchar() != '\n');

    printf("Ingrese el nombre del alumno: ");
    fgets(paraRellenar->nombre, sizeof(paraRellenar->nombre), stdin);
    paraRellenar->nombre[strcspn(paraRellenar->nombre, "\n")] = '\0'; // Eliminar el salto de línea al final

    printf("Ingrese el apellido del alumno: ");
    fgets(paraRellenar->apellido, sizeof(paraRellenar->apellido), stdin);
    paraRellenar->apellido[strcspn(paraRellenar->apellido, "\n")] = '\0'; // Eliminar el salto de línea al final

    printf("Ingrese la cantidad de materias aprobadas: ");
    scanf("%u", &paraRellenar->materias);
    while (getchar() != '\n');

    printf("Ingrese el promedio del alumno: ");
    scanf("%f", &paraRellenar->promedio);
    while (getchar() != '\n');

    paraRellenar->estado = 'A';
}

int alu_alta(const Alumno *insertado, FILE *baseDeDatos, ABB *indiceEnMemoria)
{
    EntradaIdx entrada;
    unsigned registro;

    if (!insertado || !baseDeDatos || !indiceEnMemoria) return ERROR_ARCHIVO;

    fseek(baseDeDatos, 0, SEEK_END);
    registro = ftell(baseDeDatos) / sizeof(Alumno);
    if (!fwrite(insertado, sizeof(Alumno), 1, baseDeDatos)) return ERROR_ARCHIVO;

    entrada.dni = insertado->dni;
    entrada.registro = registro;
    if ( !abb_insertar(indiceEnMemoria, &entrada, sizeof(entrada), __alu_cmpEntradaIdx) ) return ERROR_ARCHIVO;

    return TODO_OK;
}

void alu_ingresarPorDni(Alumno *alu)
{
    if (!alu) return;

    printf("Ingrese el DNI del alumno: ");
    scanf("%u", &alu->dni);
    while (getchar() != '\n');
}

int alu_baja(const Alumno *darDeBaja, FILE *baseDeDatos, ABB *indiceEnMemoria)
{
    Alumno evaluado;
    EntradaIdx consultada;

    if (!darDeBaja || !baseDeDatos || !indiceEnMemoria) return ERROR_ARCHIVO;

    consultada.dni = darDeBaja->dni;
    if ( !abb_buscar( indiceEnMemoria, &consultada, sizeof(consultada), __alu_cmpEntradaIdx ) ) return NO_EXISTE;

    fseek(baseDeDatos, consultada.registro * sizeof(Alumno), SEEK_SET);
    if ( fread(&evaluado, sizeof(Alumno), 1, baseDeDatos) != 1 ) return ERROR_ARCHIVO;
    if ( evaluado.estado == 'B' ) return NO_EXISTE;

    evaluado.estado = 'B';
    fseek(baseDeDatos, consultada.registro * sizeof(Alumno), SEEK_SET);
    if ( fwrite(&evaluado, sizeof(Alumno), 1, baseDeDatos) != 1 ) return ERROR_ARCHIVO;
    abb_eliminar(indiceEnMemoria, &consultada, __alu_cmpEntradaIdx);

    return TODO_OK;
}

int alu_agregarMateria(const Alumno *alu, FILE *baseDeDatos, ABB *indiceEnMemoria)
{
    Alumno evaluado;
    EntradaIdx consultada;
    float nuevaNota;

    if (!alu || !baseDeDatos || !indiceEnMemoria) return ERROR_ARCHIVO;

    consultada.dni = alu->dni;
    if ( !abb_buscar( indiceEnMemoria, &consultada, sizeof(consultada), __alu_cmpEntradaIdx ) ) return NO_EXISTE;

    fseek(baseDeDatos, consultada.registro * sizeof(Alumno), SEEK_SET);
    if ( fread(&evaluado, sizeof(Alumno), 1, baseDeDatos) != 1 ) return ERROR_ARCHIVO;
    if ( evaluado.estado == 'B' ) return NO_EXISTE;

    printf("Ingrese la nota de la nueva materia: ");
    scanf("%f", &nuevaNota);
    while (getchar() != '\n');
    evaluado.promedio = evaluado.promedio + (nuevaNota - evaluado.promedio) / (evaluado.materias + 1);
    evaluado.materias++;

    fseek(baseDeDatos, consultada.registro * sizeof(Alumno), SEEK_SET);
    if ( fwrite(&evaluado, sizeof(Alumno), 1, baseDeDatos) != 1 ) return ERROR_ARCHIVO;

    return TODO_OK;
}

int alu_bajaUltimo(FILE *baseDeDatos, ABB *indiceEnMemoria)
{
    Alumno ultimo;
    EntradaIdx consultada;

    if (!baseDeDatos || !indiceEnMemoria) return ERROR_ARCHIVO;

    fseek(baseDeDatos, -sizeof(Alumno), SEEK_END);
    if ( fread(&ultimo, sizeof(Alumno), 1, baseDeDatos) != 1 ) return ERROR_ARCHIVO;
    if ( ultimo.estado == 'B' ) return NO_EXISTE;

    consultada.dni = ultimo.dni;
    if ( !abb_buscar( indiceEnMemoria, &consultada, sizeof(consultada), __alu_cmpEntradaIdx ) ) return NO_EXISTE;

    ultimo.estado = 'B';
    fseek(baseDeDatos, consultada.registro * sizeof(Alumno), SEEK_SET);
    if ( fwrite(&ultimo, sizeof(Alumno), 1, baseDeDatos) != 1 ) return ERROR_ARCHIVO;
    abb_eliminar(indiceEnMemoria, &consultada, __alu_cmpEntradaIdx);

    return TODO_OK;
}