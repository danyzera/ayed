#ifndef UTILS_H_INCLUDED
#define UTILS_H_INCLUDED

#define MENU_LEN    256

void limpiarConsola(void);
void pausar(const char* mensaje);
char menu(const char opciones[][MENU_LEN], const char* titulo);

#endif