#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <utils.h>

void pausar(const char* mensaje)
{
    printf("%s", mensaje);
    getchar();
}

void limpiarConsola(void)
{
    system("cls || clear");
}

char menu(const char opciones[][MENU_LEN], const char* titulo)
{
    unsigned    i;
    char        opcionElegida;

    do
    {
        limpiarConsola();

        printf("==========================================\n");
        printf("%s\n", titulo);
        printf("==========================================\n\n");

        for ( i = 0 ; opciones[0][i] != '\0' ; i++ )
        {
            printf("%c. %s\n", opciones[0][i], opciones[i + 1]);
        }

        printf("Seleccione una opcion: ");
        fflush(stdin);
        scanf("%c", &opcionElegida);
        while( getchar() != '\n' );

    } while( !strchr(opciones[0], opcionElegida) );

    return opcionElegida;
}
