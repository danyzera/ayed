#ifndef PRODUCTO_H_INCLUDED
#define PRODUCTO_H_INCLUDED

#define PROD_MAX_CODIGO         5

typedef enum
{
    PROD_EXITO = 0,
    PROD_ERR_ARGS,
    PROD_ERR_ARCH,
    PROD_ERR_ABB
} PROD_SALIDA;

typedef struct
{
    char codigo[PROD_MAX_CODIGO + 1];
    char tipo;
    unsigned cant; /* Entero sin signo cuenta como entero */
} Producto;

typedef struct
{
    char        tipo;
    char        codigo[PROD_MAX_CODIGO + 1];
    unsigned    registro; /* Tomo la convencion de que empiezan desde el cero */
} EntradaIdx;

/* Recibe la ruta donde estara el lote, lo abre en modo escritura binaria e inserta un vector de productos arbitrario, y desordenado */
int producto_generarLote(const char* ruta);

/* Solo para verificar que los numeros de registro cargados en el indice son correctos */
void producto_mostrarLoteGenerado(const char* ruta);

/* Recibe la ruta del lote y la ruta donde estara el indice. Abre el primero en modo lectura, y el segundo en modo escritura. */
/* Utiliza un arbol de busqueda binario para manejar facilmente el orden */
int producto_generarIndice(const char* rutaLote, const char* rutaIndice);

/* Solo sirve para validar la salida, que el indice en efecto este ordenado segun la clave */
void producto_mostrarIndiceGenerado(const char* rutaIndice);

/* Inicialmente me confundí y creí que el árbol a mostrar era el auxiliar que se usaba para la construccion del indice */
/* El problema es que ese arbol muy rara vez va a quedar balanceado, y en la consigna se menciona que se vea balanceado */
/* La parte del enunciado de la que se infiere la implementacion de la funcion a continuacion es: */
/* - "...Comprobar visualmente que el arbol GENERADO POR EL INDICE esta balanceado... */
void producto_mostrarArbolIndice(const char* rutaIndice);

#endif // PRODUCTO_H_INCLUDED
