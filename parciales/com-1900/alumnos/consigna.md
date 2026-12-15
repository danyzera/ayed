# Ejercicio 1

Dada la siguiente estructura `t_alumno`:

- dni: entero sin signo
- apellido: cadena de 20 caracteres
- nombres: cadena de 20 caracteres
- cod_carrera: cadena de 3 caracteres (`INF`, `ELE`, `IND`, `MED`, `ABO`)
- materias: `t_materias`

Y la siguiente estructura `t_materias`:

- materias: array de 50 `t_materia`
- cant_materias: entero sin signo

Y la siguiente estructura `t_materia`:

- cod_materia: entero sin signo de 4 dígitos
- cod_cursada: cadena de 6 caracteres (ej.: `20242C`)
- nota_final: entero sin signo del 1 al 10

## Se pide

- Crear una lista simplemente enlazada de alumnos.

- Crear un archivo de texto como lote de pruebas con al menos 20 alumnos sin ningún orden en particular y cargarlos en la lista de la manera más eficiente posible.

- Crear una función que ordene los elementos de la lista con diferentes criterios, y mostrar los resultados por pantalla:

  - DNI
  - Apellido, Nombres y DNI
  - Carrera, Apellido, Nombres y DNI
  - Mejor Promedio
  - Carrera y Mejor Promedio sin contar aplazos

- Crear una función que invierta la lista simplemente enlazada.

  Muestre los resultados por pantalla.

## A considerar

- Este parcial terminó siendo prácticamente idéntico al que me tomaron. Desgraciadamente, no lo había resuelto antes de presentarme al examen.

- Las dos particularidades del parcial fueron que el ordenamiento que se pedía no era cualquiera, sino uno por **inserción** (yo, habiendo leído mal, lo resolví por selección :P).

- Además, invertir la lista se solicitaba hacer de manera recursiva.

- Es por esto que usaré esta misma consigna para resolver el parcial que me tomaron a mí, porque lo demás es idéntico. Seguiré las pautas extra enunciadas arriba (en cuanto a inversión recursiva, y algoritmo de inserción).

- Pasos (que se otorgaban en el parcial, como parte de la consigna) para ordenar una lista siguiendo un algoritmo de inserción:

> * Crear un puntero auxiliar a lista.
> * Ir sacando los nodos de la lista original de a 1 e insertarlos ordenados en la lista auxiliar.
> * El algoritmo finaliza cuando la lista original no tiene mas nodos.
> * Resetear el puntero original de la lista a la nueva lista.

> No debe borrar o recrear nodos.