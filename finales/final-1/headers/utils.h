#ifndef UTILS_H_INCLUDED
#define UTILS_H_INCLUDED

#define TAMANYO_MENU 256

void limpiarConsola(void);
void pausa(const char* mensaje);
char menu(const char opciones[][TAMANYO_MENU], const char* mensaje);

#endif