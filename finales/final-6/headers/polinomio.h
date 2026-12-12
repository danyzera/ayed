#ifndef POLINOMIO_H_INCLUDED
#define POLINOMIO_H_INCLUDED

#define POL_EXITO           0
#define POL_ERR_ARGS        1
#define POL_ERR_LISTA       2
#define POL_ERR_ARCH        3

typedef struct
{
    char variable;
    int potencia,
        coeficiente;
} Termino;

void pol_manejarError(int codigo);
int pol_calcularYEscribirSalida(const char* rutaSalida, const char* rutaP1, const char* rutaP2);

#endif