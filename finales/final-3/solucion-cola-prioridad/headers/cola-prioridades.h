#ifndef COLAPRIORIDADES_H_INCLUDED
#define COLAPRIORIDADES_H_INCLUDED

/**
* Una cola de prioridades la interpreto como una cola multinivel.
* Será, entonces, un arreglo de colas en donde arreglo[0] es la cola de más alta prioridad.
* Esto nos libra, también, de tener que pasar comparaciones, etc.
*/

#include <cola.h> /* Cola dinámica; evidentemente, por lo dicho antes, se puede reutilizar. */

#define COLAP_EXITO             0
#define COLAP_LLENA             1
#define COLAP_VACIA             2
#define COLAP_ARGS              3
#define COLAP_ERR_COLA          4

typedef struct colaPrioridades
{
    Cola*           colas;                  /* Un puntero al primer byte del arreglo de colas. */
    unsigned char   cantidadPrioridades;    /* Autodescriptivo. Define la cantidad de colas que van a haber. */
} ColaPrioridades;

int colaPrioridades_inicializar(ColaPrioridades* cola, unsigned char numeroPrioridades);

/**
* Pensé en hacer 'encolarNivel', 'desencolarNivel', y después 'encolar' y 'desencolar'.
* Sin embargo, creo que son estas últimas primitivas las que más sentido tienen (o por lo menos para resolver este final).
* Se desencola al de mayor prioridad: el frente de la primer cola que, barriendo desde las más prioritarias, tenga algún elemento.
*/

int colaPrioridades_encolar(ColaPrioridades* cola, const void* encolado, size_t tamanyoEncolado, unsigned char prioridad);
int colaPrioridades_desencolar(ColaPrioridades* cola, void* desencolado, size_t tamanyoDesencolado);

int colaPrioridades_peek(const ColaPrioridades* cola, void* desencolado, size_t tamanyoDesencolado);

void colaPrioridades_destruir(ColaPrioridades* cola);

#endif