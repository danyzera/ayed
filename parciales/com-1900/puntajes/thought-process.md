# Idea central

* La lista que tiene la estructura `TablaPuntaje` no puede tener más de `tamanyoTabla` nodos en cualquier instante. De la consigna:

> Recuerde que la lista no puede tener más de N nodos al finalizar cada operación de inserción en la primitiva de lista.

* Sin embargo, hay que insertar nodos en la lista, que serán los distintos registros leídos de puntaje, caso contrario la tabla no serviría de nada.

* Además de esto, otro factor importantísimo, es que la tabla deberá estar ordenada en todo momento; del puntaje más alto al puntaje más chico.

* Esto va a facilitar luego la impresión por pantalla, porque se va sacando el primero de la lista varias veces, para darle el formato correspondiente, arrancando desde el puntaje más alto que será el que se imprima más arriba —o antes, secuencialmente hablando.

# Lo que pensé

## Nota al pie

* El proceso mental que viene a continuación se debe a mi insistencia en no modificar la estructura de Lista que venimos practicando, de la forma:

```c
typedef struct nodo Nodo;
typedef struct nodo
{
    void    *dato;
    size_t  tamanyoDato;
    Nodo    *siguiente;
} Nodo;
typedef Nodo *Lista;
```

* Porque en caso de poder modificarla, se daría pie a soluciones sencillas y más importante aún, sin perder en optimización; véase la siguiente estructura:

```c
typedef struct nodo Nodo;
typedef struct nodo
{
    void    *dato;
    size_t  tamanyoDato;
    Nodo    *siguiente;
} Nodo;
typedef struct
{
    Nodo    *primero;
    Nodo    *ultimo;
    size_t  cantidadNodosInsertados;
} Lista;
```

* Aún así, esto lo pensé tratando de obtener una complejidad O(1) para eliminar el último nodo, pero por la naturaleza de una lista simplemente enlazada, aún con el campo `ultimo`, la complejidad seguiría siendo de O(n) —para ir hasta el anteúltimo.

## Resolución, en sí, o los primeros bocetos

* En base a todo esto, se me ocurrió la primitiva:

```c
int lista_insertarLimitadoOrdenado(Lista *pl, const void *insertado, size_t tamanyoInsertado, unsigned maximoNodos, Comparador cmp);
```

* Esta intenta justamente mantener la lista constantemente en un máximo de `maximoNodos` nodos, y al mismo tiempo la inserción es ordenada.

* La gracia es que a esta primitiva la llamaría alguna otra primitiva pero de `TablaPuntaje`, pasándole `tamanyoTabla` como `maximoNodos`, y alguna función de comparación que genere la inserción decreciente en cuanto a puntajes.

* Otro planteo que se me había ocurrido es que pasa con los duplicados; es decir, ¿qué pasa si el mismo usuario termina dos veces en la tabla?

* La realidad es que la consigna no clarifica que sucedería en este caso (cómo se trataría el merge), así que de tratarse de un escenario de parcial fingiría demencia, pero como acá estoy tratando de hacerlo bien, primeramente lo voy a resolver de la forma que lo haría en el examen, y luego de forma completa.

# ¿En qué consiste la forma completa de la resolución?

* Si un usuario, léase LJG tiene un registro en el archivo de puntajes que indica:

```
LJG 500
```

* Y luego, en un registro más adelante del mismo archivo, viene el mismo LJG y hace 600 puntos:

```
LJG 600
```

* El único puntaje que debiera sobrevivir en la tabla, será el 600.

* Para la resolución completa pensé en algo como:

```c
int lista_insertarOrdenadoLimitadoMerge(Lista *pl, const void *insertado, size_t tamanyoInsertado, unsigned maximoNodos, Comparador cmp, Merger mrg);
```

* Y sería llamada por la primitiva de `TablaPuntajes`, otorgándole un comparador 

* Sin embargo, esta solución es esencialmente **conflictiva**.

* El comparador se le envía para ordenar en base al puntaje, y el merger debiera actuar sobre los registros duplicados.

* *Justamente ahí se encuentra el problema*, porque cuando hablamos de duplicados en el merge, hablamos de duplicados en cuanto a las iniciales. Básicamente estamos tratando con dos claves distintas para la misma lista, y encima de todo, en la misma primitiva.

* Según entiendo, este approach es impracticable, y se me ocurre simplemente separar las funcionalidades.

```c
int lista_insertarOrdenado(Lista *pl, const void *insertado, size_t tamanyoInsertado, Comparador cmp);
int lista_truncar(Lista *pl, unsigned maximoNodos);
int lista_mergeDuplicados(Lista *pl, Comparador cmp, Merger mrg);
```

* De forma tal que la primitiva del TDA `TablaPuntaje` podría, secuencialmente, hacer algo como:

```
algoritmo agregarATabla(Tabla t, Puntaje p):
    lista_insertarOrdenado(t, p)
    lista_mergeDuplicados(t)
    lista_truncar(t)
```

* La gracia de que se mergeen los duplicados antes de truncar la tabla es que no se pierda un top que no es necesario que se pierda, porque quizás la tabla está llena antes de insertar, y se inserta uno que es duplicado. Es decir: se inserta, y se sobrecarga la tabla. Al mergear los duplicados, se sale del estado de sobrecarga, y no es importante que se trunque porque no se truncará nada.

* Este approach funcionaría para lo que es

```
-> [ agregarATabla ] ->
```

* Viendo a tal primitiva como una caja negra. Pero nosotros, que tenemos la doble gorra de desarrollar ambos TDAs, sabemos que internamente el TDA estaría violando el requerimiento explícito en la consigna:

> Recuerde que la lista no puede tener más de N nodos al finalizar cada operación de inserción en la primitiva de lista.

* Esto invalida la propuesta. Otra propuesta válida para la resolución en forma completa es:

```
algoritmo agregarATabla(Tabla t, Puntaje p):
    existente = lista_buscarNodo(t, p, comparadorIniciales)
    si existente != NULL:
        si existente.puntaje >= p.puntaje:
            return
        lista_eliminar(t, p, comparadorIniciales)
    lista_insertarLimitadoOrdenado(t, p, comparadorPuntajes)
```

* En esencia, y si no me equivoco, esta versión provocaría que la variante completa y la variante parcial únicamente difieran en estos condicionales, y las primitivas de buscar y eliminar un elemento de la lista.

* Dicho esto, me bajo de codear ambas versiones, y voy a codear únicamente la completa, por este hecho de que varían en muy poco.