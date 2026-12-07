#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <utils.h>

void limpiarConsola(void)
{
    system("cls || clear");
}

void pausar(const char* mensaje)
{
    printf("%s ", mensaje);
    getchar();
}

char menu(const char opciones[][MENU_LEN], const char* titulo)
{
    short unsigned i;
    char opcionElegida;

    do
    {
        limpiarConsola();
        printf("\n\n========================================\n");
        printf("%s", titulo);
        printf("\n========================================\n\n");

        for ( i = 0 ; opciones[0][i] != '\0' ; i++ )
            printf("%c. %s\n", opciones[0][i], opciones[i+1]);

        printf("\nSeleccione una opcion: ");

        fflush(stdin);
        scanf("%c", &opcionElegida);
        while ( getchar() != '\n' );

    } while( !strchr( opciones[0], opcionElegida ) );

    return opcionElegida;
}