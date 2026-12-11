#include <dominio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* El trozador no valida nada, se delega esa responsabilidad a quien lo use. */
/* Lo unico que valida es que el destino y la fuente no sean nulos. */
void trozarRegistro(void* destino, char* fuente)
{
    Registro* interpretado;
    char* campo;

    if ( !destino || !fuente )
    {
        return;
    }

    interpretado = (Registro*) destino;

    campo = strtok(fuente, SEPARADOR_CAMPOS);
    if ( !campo )
    {
        return;
    }

    if ( strlen(campo) >= sizeof(interpretado->clave) )
    {
        return;
    }

    strcpy(interpretado->clave, campo);

    campo = strtok(NULL, SEPARADOR_CAMPOS);
    if ( !campo )
    {
        return;
    }

    interpretado->dato = atoi(campo);
}

int compararRegistro(const void* n, const void* m)
{
    const Registro  *pri,
                    *seg;

    pri = (const Registro*) n;
    seg = (const Registro*) m;

    return strcmp(pri->clave, seg->clave);
}

void mostrarRegistro(const void* x)
{
    const Registro* mostrado;

    mostrado = (const Registro*) x;

    printf("%-5s|%d",
            mostrado->clave,
            mostrado->dato);
}