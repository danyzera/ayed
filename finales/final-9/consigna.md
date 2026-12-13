# Ejercicio 1

Una compañía de videojuegos está desarrollando un TDA “`tabla de puntos`” donde mantiene los puntajes de los videojuegos al estilo de la década del 80’, guardando 3 iniciales y un puntaje y solo manteniendo el top `N` de puntajes. El mismo utiliza internamente una lista simplemente enlazada genérica y tiene el .h detallado más abajo. Desarrolle las primitivas de lista correspondientes necesarias para completar la funcionalidad anteriormente solicitada, recuerde que la lista no puede tener más de N nodos al finalizar cada operación de inserción. Desarrolle al menos 3 lotes de prueba donde simula insertar una cantidad `M` de puntajes en la tabla de puntos utilizando un archivo de texto, donde se especifica en la primera línea el tamaño de la tabla y en las líneas siguientes los puntajes para cada inicial.

## Tabla puntaje header

```c

#ifndef PUNTAJE_H_INCLUDED
#define PUNTAJE_H_INCLUDED
#include <lista.h>

typedef struct
{
    char iniciales[4];
    unsigned puntaje;
} Puntaje;

typedef struct
{
    Lista puestos;
    unsigned tamanyo;
} Tabla;

void tabla_puntaje_crear(Tabla* tabla, unsigned tamanyo);
int tabla_agregar(Tabla* tabla, const Puntaje* dato);
void tabla_imprimir(const Tabla* tabla);
void tabla_puntaje_vaciar(Tabla* tabla);

#endif
```

## Lote de pruebas

```txt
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

## Salida

```txt
1. HHH ...... 710
2. BBB ...... 700
3. FFF ...... 630
4. III ...... 620
5. DDD ...... 540
```

# Ejercicio 2

> Nota: este ejercicio cubre también la resolución de otro final:

## Consigna del otro final

Realizar una función primitiva de lista simplemente enlazada "``insertarMejoresNLista``", que inserte **un** elemento en una lista simplemente enlazada teniendo en cuenta que la lista solo debe mantener las **n** mejores posiciones. Considerando que si hay empates los elementos deben entrar a la lista, pero ocupan un lugar para la siguiente posicion.

> El ejercicio del otro final era con tiempos de personas que corren una maratón, pero es más de lo mismo. Lo que sí, para practicar archivos de texto de longitud fija, 

## Consigna de este final

Una institución que se dedica a organizar competencias a nivel mundial, está creando un TDA “`Podio`” para incluir en sus programas de gestión de competencias donde se almacenan un listado de competidores en formato de podio de `N` posiciones.

> Tenga en cuenta que los podios admiten empates y solo en caso de empate puede suceder que el podio contenga más de `N` participantes en la misma posición e incluso en todo el listado.

El mismo utiliza internamente una lista simplemente enlazada genérica y tiene el `.h` detallado más abajo. Desarrolle las primitivas de lista correspondientes necesarias para completar la funcionalidad anteriormente solicitada, recuerde que la lista no puede tener más de ***la cantidad necesaria (!!!)*** de nodos al finalizar cada operación de inserción.

Desarrolle al menos 3 lotes de prueba donde simula insertar una cantidad `M` de participantes en el podio utilizando un archivo de texto, donde se especifica en la primera línea la cantidad de participantes y en las líneas siguientes los puntajes para cada uno de ellos sin ningún orden en particular.

## Podio header

```c

#ifndef PODIO_H_INCLUDED
#define PODIO_H_INCLUDED

typedef struct
{
    char descripcion[51];
    unsigned puntos;
} Participante;

typedef struct
{
    Lista puestos;
    unsigned tamanyo;
} Podio;

void podio_crear(Podio* podio, unsigned tamanyo);
int podio_agregar(Podio* podio, const Participante* participante);
void podio_imprimir(Podio* podio);
void podio_vaciar(Podio* podio);

#endif
```

## Lotes de prueba

### Primero

```txt
AAA 500
BBB 700
DDD 540
EEE 320
FFF 630
GGG 520
HHH 710
III 620

```

* Salida:

```txt
1. HHH ...... 710
2. BBB ...... 700
3. FFF ...... 630
```

### Segundo

```txt
Jugador 20 de Argentina 500
Jugador  700
DDD 540
EEE 320
FFF 630
GGG 700
HHH 710
III 700

```

* Salida:

```txt
1. HHH ...... 710
2. BBB ...... 700
2. GGG ...... 700
2. III ...... 700
```