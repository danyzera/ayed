#include "../headers/utilitarias.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void limpiarConsola(void)
{
    system("clear");
}

void pausa(const char *mensaje)
{
    printf("\n%s", mensaje);
    getchar();
}

char menu(const char opciones[][TAM_MENU], const char *titulo)
{
    char op;
    int i;

    do
    {
        limpiarConsola();

        printf("========================================\n");
        printf("             %s\n", titulo);
        printf("========================================\n\n");

        for (i = 0; opciones[0][i] != '\0'; i++)
            printf("  %c - %s\n", opciones[0][i], opciones[i + 1]);

        printf("\nSeleccione una opcion: ");

        scanf(" %c", &op);

        /* Consumir el resto de la entrada */
        while (getchar() != '\n');

    } while ( !strchr(opciones[0], op) );

    return op;
}