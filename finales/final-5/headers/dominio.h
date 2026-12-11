#ifndef DOMINIO_H_INCLUDED
#define DOMINIO_H_INCLUDED

/**
* Particularidades de la aplicación, que conoce la aplicación. Bien podría haber ido en main.c, pero no quise que se agrande demasiado el archivo.
* Justifico esto porque inicialmente iba a hacer un solucion.c que abstraiga al main de las primitivas de arbol, pero no me parece que eso sea justificado, y el main puede interactuar directo con abb.h
*/

#define CLAVE_LEN           5
#define RUTA_DATOS          "file/txt/datos.txt"
#define MAX_LINEA           256
#define SEPARADOR_CAMPOS    "-"

typedef struct sRegistro
{
    char clave[CLAVE_LEN + 1];
    int dato;
} Registro;

void trozarRegistro(void* destino, char* fuente);
int compararRegistro(const void* n, const void* m);
void mostrarRegistro(const void* x);

#endif