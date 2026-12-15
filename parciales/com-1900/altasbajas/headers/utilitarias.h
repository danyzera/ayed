#ifndef UTILITARIAS_H
#define UTILITARIAS_H

#define TAM_MENU 50

void limpiarConsola(void);
void pausa(const char *mensaje);
char menu(const char opciones[][TAM_MENU], const char *titulo);

#endif