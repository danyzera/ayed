#include <abb.h>
#include <dominio.h> /* Propio del problema en sí, pero adaptado para las implementaciones genéricas de árbol */
#include <stdio.h>
#include <string.h>
#include <utils.h> /* Menu, pausa, limpiar consola */

int main()
{
    ABB arbol;
    char    opcionElegida,
            opcionFinPrograma;
    const char opciones[][MENU_LEN] =   {
                                        "ANCX",
                                        "Cargar arbol desde datos.",
                                        "Cantidad de nodos en nivel n (ingresado por teclado).",
                                        "El nivel n (ingresado por teclado) esta completo?",
                                        "Salir."
                                        };
    size_t  nivelElegido,
            nodosFaltantes;

    abb_inicializar(&arbol);

    opcionFinPrograma = opciones[0][strcspn(opciones[0], "\0") - 1];
    nodosFaltantes = 0;

    do
    {
        opcionElegida = menu(opciones, "APLICACION DE ARBOL");
        switch ( opcionElegida )
        {
            case 'A':
                abb_cargarDesdeTextoPreorden(&arbol, compararRegistro, trozarRegistro, sizeof(Registro), RUTA_DATOS, MAX_LINEA);
                abb_visualizar(&arbol, mostrarRegistro);
                pausar("Ingrese cualquier caracter para continuar ");
                break;
            case 'N':
                printf("De que nivel desea conocer la cantidad de nodos? ");
                fflush(stdin);
                scanf("%lu", &nivelElegido);
                while ( getchar() != '\n' );
                printf("En el nivel %lu hay %lu nodos.\n\n", nivelElegido, abb_nodosNivelN(&arbol, nivelElegido));
                abb_visualizar(&arbol, mostrarRegistro);
                pausar("\n\nIngrese cualquier caracter para continuar ");
                break;
            case 'C':
                printf("Que nivel desea conocer si es completo? ");
                fflush(stdin);
                scanf("%lu", &nivelElegido);
                while ( getchar() != '\n' );
                if ( abb_esCompletoNivelN(&arbol, &nodosFaltantes, nivelElegido) )
                {
                    printf("Nivel %lu completo.\n\n", nivelElegido);
                }
                else
                {
                    printf("Nivel %lu no completo. Faltan %lu nodos para completarlo.\n\n",
                            nivelElegido, nodosFaltantes);
                }
                abb_visualizar(&arbol, mostrarRegistro);
                pausar("\n\nIngrese cualquier caracter para continuar ");
                break;
            default:
                limpiar();
                printf("\n\nSaliendo del programa...\n\n");
                break;
        }
    } while ( opcionElegida != opcionFinPrograma );

    abb_liberar(&arbol);

    return 0;
}