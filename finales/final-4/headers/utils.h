#ifndef UTILS_H_INCLUDED
#define UTILS_H_INCLUDED

#define MENU_LEN        256

void pausar(const char* mensaje);
void limpiarConsola(void);
char menu(const char opciones[][MENU_LEN], const char* titulo);

#endif // UTILS_H_INCLUDED
