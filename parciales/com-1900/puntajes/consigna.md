# Ejercicio

* Una compañía de videojuegos está desarrollando un TDA “tabla de puntos” donde mantiene los puntajes de los videojuegos al estilo de la década del 80’, guardando 3 iniciales y un puntaje y solo manteniendo el top N de puntajes. 

* El mismo utiliza internamente una lista simplemente enlazada genérica y tiene el .h detallado más abajo.

* Desarrolle las primitivas de lista correspondientes necesarias para completar la funcionalidad anteriormente solicitada, recuerde que la lista no puede tener más de N nodos al finalizar cada operación de inserción en la primitiva de lista.

* Desarrolle al menos 3 lotes de prueba en archivos de texto donde simula insertar una cantidad M de puntajes en la tabla de puntos utilizando un archivo de texto, donde se especifica en la primera línea el tamaño de la tabla y en las líneas siguientes los puntajes para cada inicial. Intente encontrar distintos casos de uso para cada uno de los lotes de prueba.

# puntaje.h

```
#ifndef PUNTAJE_H_INCLUDED
#define PUNTAJE_H_INCLUDED

#include <lista.h>

typedef struct
{
    char iniciales[MAX_INICIALES+1];
    unsigned puntaje;
} Puntaje;

typedef struct
{
    Lista tabla;
    unsigned tamanyoTabla;
} TablaPuntaje;

void tpuntaje_crear(TablaPuntaje *pt, unsigned tamanyo);
int tpuntaje_agregar(TablaPuntaje *pt, const Puntaje *dato);
void tpuntaje_imprimir(TablaPuntaje *pt);
void tpuntaje_vaciar(TablaPuntaje *pt);

#endif // PUNTAJE_H_INCLUDED
```

# Lote de pruebas

```
5
AAA 500
BBB 700
DDD 540
EEE 320
FFF 630
GGG 520
HHH 710
III 620
```

# Salida

```
1. HHH ...... 710
2. BBB ...... 700
3. FFF ...... 630
4. III ...... 620
5. DDD ...... 540
```