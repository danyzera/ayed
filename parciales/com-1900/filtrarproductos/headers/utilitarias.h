#ifndef UTILITARIAS_H_INCLUDED
#define UTILITARIAS_H_INCLUDED

#define TAM_MENU 50

void limpiarConsola(void);
void pausa(const char *mensaje);
char menu(const char opciones[][TAM_MENU], const char *titulo);

#endif