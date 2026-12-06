#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <utils.h>

void limpiarConsola(void)
{
    system("clear || cls");
}

void pausa(const char* mensaje)
{
    printf("\n%s", mensaje);
    getchar();
}

char menu(const char opciones[][TAMANYO_MENU], const char *mensaje)
{
    short unsigned i;
    char opc;

    do
    {
        limpiarConsola();

        printf("\n\n==================================\n");
        printf("%s", mensaje);
        printf("\n==================================\n\n");
        
        for ( i = 0 ; opciones[0][i] != '\0' ; i++ )
            printf("%c. %s\n", opciones[0][i], opciones[i + 1]);

        printf("\nIngrese una opcion: ");

        fflush(stdin);
        scanf("%c", &opc);
        while( getchar() != '\n' );

    } while( !strchr( opciones[0], opc ) );

    return opc;
}