#ifndef ARCHIVOS_H_INCLUDED
#define ARCHIVOS_H_INCLUDED

#include <stdarg.h>
#include <stdio.h>

#define ARCHIVOS_EXITO          0
#define ARCHIVOS_ERR            1

int archivos_abrir(FILE** pf, const char* ruta, const char* modo);
void archivos_cerrar(int cantidad, ...);
void archivos_error(const char* mensaje);

#endif