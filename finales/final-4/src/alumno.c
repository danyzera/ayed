#include <abb.h>
#include <alumno.h>
#include <stdio.h>

static void mostrarDni(const void* x)
{
    const Alumno* mostrado;

    mostrado = (const Alumno*) x;

    printf("%u", mostrado->dni);
}

static void mostrarAlumnoCompleto(const void* x)
{
    const Alumno* mostrado = (const Alumno*) x;

    printf("%-8u|%-20s|%-20s|%-3hu|%-5.2f",
           mostrado->dni,
           mostrado->apellido,
           mostrado->nombre,
           mostrado->carrera,
           mostrado->promedio);
}

int alumnos_utils_generarLotePrueba(const char* ruta)
{
    FILE*       destino;
    Alumno lote[] = {
                        { 40123456, "Acosta",    "Lucia",     101, 8.50f },
                        { 38987654, "Acosta",    "Martin",    205, 6.75f },
                        { 42111222, "Aguirre",   "Sofia",     310, 9.25f },
                        { 39555111, "Alvarez",   "Bruno",     101, 7.00f },
                        { 41222333, "Alvarez",   "Camila",    422, 8.10f },
                        { 37888999, "Benitez",   "Diego",     550, 5.40f },
                        { 43010203, "Blanco",    "Valentina", 205, 9.80f },
                        { 40456789, "Cabrera",   "Nicolas",   678, 4.35f },
                        { 36777888, "Castro",    "Julieta",   101, 7.65f },
                        { 39001002, "Diaz",      "Agustin",   310, 6.20f },
                        { 41999000, "Diaz",      "Agustin",   422, 8.90f },
                        { 38123123, "Diaz",      "Paula",     550, 7.30f },
                        { 42321654, "Dominguez", "Tomas",     799, 3.80f },
                        { 40654321, "Fernandez", "Ana",       101, 10.00f },
                        { 37456123, "Fernandez", "Joaquin",   205, 5.95f },
                        { 43222111, "Flores",    "Micaela",   845, 8.25f },
                        { 39888777, "Garcia",    "Carlos",    310, 6.60f },
                        { 41555666, "Garcia",    "Florencia", 422, 9.10f },
                        { 38222444, "Gimenez",   "Ezequiel",  999, 4.90f },
                        { 36111000, "Gomez",     "Laura",     101, 7.85f },
                        { 40888111, "Gomez",     "Mateo",     205, 8.45f },
                        { 35999888, "Gonzalez",  "Maria",     550, 9.50f },
                        { 39123789, "Gonzalez",  "Maria",     678, 6.15f },
                        { 44012345, "Gonzalez",  "Maria",     101, 7.20f },
                        { 42777333, "Gutierrez", "Franco",    310, 2.75f },
                        { 37654987, "Herrera",   "Carolina",  799, 8.00f },
                        { 41333222, "Ledesma",   "Ignacio",   845, 5.50f },
                        { 38765432, "Lopez",     "Daniela",   101, 9.00f },
                        { 43555888, "Lopez",     "Pablo",     205, 6.85f },
                        { 40222999, "Luna",      "Abril",     422, 7.75f },
                        { 39444555, "Martinez",  "Federico",  550, 4.00f },
                        { 42888444, "Martinez",  "Rocio",     310, 8.65f },
                        { 36543210, "Medina",    "Santiago",  678, 5.25f },
                        { 41111999, "Molina",    "Antonella", 101, 9.35f },
                        { 38999111, "Morales",   "Lautaro",   999, 6.40f },
                        { 40777555, "Moreno",    "Milagros",  205, 7.95f },
                        { 37222666, "Navarro",   "Gonzalo",   310, 3.50f },
                        { 43888222, "Ojeda",     "Brenda",    422, 8.30f },
                        { 39666333, "Ortiz",     "Emiliano",  550, 6.00f },
                        { 42555777, "Paz",       "Candela",   799, 9.65f },
                        { 36888222, "Peralta",   "Hernan",    845, 5.70f },
                        { 41777000, "Pereyra",   "Luciana",   101, 7.40f },
                        { 38333777, "Perez",     "Juan",      205, 8.75f },
                        { 40999666, "Perez",     "Juan",      310, 4.60f },
                        { 39222888, "Quiroga",   "Maximo",    678, 6.95f },
                        { 43111555, "Ramirez",   "Victoria",  422, 9.90f },
                        { 37999444, "Rios",      "Sebastian", 550, 5.05f },
                        { 41666111, "Rodriguez", "Elena",     101, 8.15f },
                        { 35777222, "Rojas",     "Damian",    999, 2.30f },
                        { 42222000, "Romero",    "Guadalupe", 205, 7.10f },
                        { 39777999, "Ruiz",      "Alejandro", 310, 6.50f },
                        { 40333444, "Sanchez",   "Noelia",    845, 9.15f },
                        { 38555000, "Silva",     "Ramiro",    799, 4.45f },
                        { 43999777, "Sosa",      "Martina",   101, 8.55f },
                        { 36222555, "Suarez",    "Leandro",   422, 7.55f }
                    };

    if ( !ruta )
    {
        return ALU_ERR_ARGS;
    }

    destino = fopen(ruta, "wb");
    if ( !destino )
    {
        return ALU_ERR_ARCH;
    }

    if ( fwrite(lote, 1, sizeof(lote), destino) < sizeof(lote) )
    {
        fclose(destino);
        return ALU_ERR_ARCH;
    }

    fclose(destino);

    return ALU_EXITO;
}

void alumnos_manejarError(int codigo)
{
    fprintf(stderr, "Error: ");
    switch ( codigo )
    {
        case ALU_ERR_ARCH: fprintf(stderr, "Apertura, lectura, o formato de archivos.\n"); break;
        case ALU_ERR_ARGS: fprintf(stderr, "Argumentos de las funciones.\n"); break;
        case ALU_ERR_ABB: fprintf(stderr, "Arbol binario de busqueda.\n"); break;
        case ALU_ERR_VAL: fprintf(stderr, "Rango de valores cargados (verificar fuente de datos).\n"); break;
    }
}

void alumnos_inicializar(Alumnos* alumnos)
{
    if ( !alumnos )
    {
        return;
    }

    abb_inicializar(alumnos);
}

static int alumnos_cargaBinariaRecursiva(Alumnos* alumnos, FILE* fuente, ALU_CMP orden, long long inf, long long sup)
{
    Alumno      archivado;
    long long   med;
    int         respuesta;

    if ( inf > sup )
    {
        return ALU_EXITO;
    }

    med = inf + ( sup - inf ) / 2;
    fseek(fuente, med * sizeof(Alumno), SEEK_SET);
    if ( fread(&archivado, 1, sizeof(archivado), fuente) < sizeof(archivado) )
    {
        return ALU_ERR_ARCH;
    }

    if ( archivado.dni > ALU_DNI_MAX
        || archivado.carrera > 999 || archivado.carrera < 100
        || archivado.promedio < 0 || archivado.promedio > 10 )
    {
        return ALU_ERR_VAL;
    }

    if ( abb_insertar(alumnos, &archivado, sizeof(archivado), orden) != ABB_EXITO )
    {
        return ALU_ERR_ABB;
    }

    if ( ( respuesta = alumnos_cargaBinariaRecursiva(alumnos, fuente, orden, inf, med - 1) ) != ALU_EXITO )
    {
        return respuesta;
    }

    if ( ( respuesta = alumnos_cargaBinariaRecursiva(alumnos, fuente, orden, med + 1, sup) ) != ALU_EXITO )
    {
        return respuesta;
    }

    return ALU_EXITO;
}

/**
* La mecánica es que abre el archivo y llama a la función recursiva, que es una 'inserción binaria'.
* Una precondición que se toma como verdad absoluta es que el archivo está sí o sí ordenado de la manera que indica 'orden'.
* Caso contrario, fallará.
* La idea de incluir 'orden' como parámetro es que si en algún futuro la base de datos de alumnos adopta otro orden, se pueda especificar,
* como un argumento, y así seguir utilizando la misma primitiva.
*/

int alumnos_cargarDesdeArchivoBinarioOrdenado(Alumnos* alumnos, const char* ruta, ALU_CMP orden)
{
    FILE*       fuente;
    size_t      bytesTotales;
    long long   inf,
                sup; /* El signo debe mantenerse en estos, porque van a sufrir muchos cambios y comparaciones, y es indeseable overflow. */
    int         respuesta;

    /* Si se intenta cargar un árbol no vacío con esta función, es un error, pero retorno éxito porque se asume que en ese caso el árbol ya está cargado (tiene algo que mostrar, por lo menos) */
    if ( !abb_esVacio(alumnos) )
    {
        return ALU_EXITO;
    }

    if ( !alumnos || !ruta || !orden )
    {
        return ALU_ERR_ARGS;
    }

    fuente = fopen(ruta, "rb");
    if ( !fuente )
    {
        return ALU_ERR_ARCH;
    }

    inf = 0;
    fseek(fuente, 0, SEEK_END);
    /* Algo interesante es que también podemos hacer una pre-validación de que el archivo esté en efecto formateado de la forma en la que se va a operar. */
    bytesTotales = ftell(fuente);
    if ( !bytesTotales || bytesTotales % sizeof(Alumno) != 0 )
    {
        fclose(fuente);
        return ALU_ERR_ARCH;
    }
    sup = ( bytesTotales / sizeof(Alumno) ) - 1;

    respuesta = alumnos_cargaBinariaRecursiva(alumnos, fuente, orden, inf, sup);

    fclose(fuente);

    return respuesta;
}

void alumnos_mostrar(const Alumnos* alumnos)
{
    if ( !alumnos )
    {
        return;
    }

    printf("Arbol actual (reducido a DNI para mejor visibilidad):\n\n");
    abb_mostrar(alumnos, mostrarDni);
    printf("\n");
}

int alumnos_buscarSegunAtributo(const Alumnos* alumnos, Alumno* buscado, ALU_CMP cmpAtributo)
{
    if ( !alumnos || !buscado || !cmpAtributo )
    {
        return ALU_ERR_ARGS;
    }

    if ( abb_buscarNoClaveYMostrarSubarbol(alumnos, buscado, sizeof(Alumno), cmpAtributo, mostrarDni) == ABB_EXITO )
    {
        printf("Alumno encontrado: ");
        mostrarAlumnoCompleto(buscado);
        printf("\n\n");
    }
    else
    {
        printf("(no encontrado).\n");
    }

    return ALU_EXITO;
}

void alumnos_finalizar(Alumnos* alumnos)
{
    if ( !alumnos )
    {
        return;
    }

    abb_destruir(alumnos);
}
