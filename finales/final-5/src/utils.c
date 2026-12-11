#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <utils.h>

void limpiar(void)
{
    system("clear || cls");
}

void pausar(const char* mensaje)
{
    printf("%s ", mensaje);
    getchar();
}

char menu(const char opciones[][MENU_LEN], const char* titulo)
{
    char opcion;
    int i;

    do
    {
        limpiar();

        printf("============== %s ==============\n\n", titulo);

        for ( i = 0 ; opciones[0][i] != '\0' ; i++ )
        {
            printf("%c. %s\n", opciones[0][i], opciones[i + 1]);
        }

        printf("Seleccione una opcion: ");
        fflush(stdin);
        scanf("%c", &opcion);
        while ( getchar() != '\n' );

    } while ( !strchr(opciones[0], opcion) );

    return opcion;
}