# Ejercicio

Dado un ABB (árbol binario de búsqueda) con datos de alumnos. Cada nodo guarda:

* `DNI`: nro entero (99.999.999)
* `apellido`: cadena de 20 caracteres
* `nombre`: cadena de 20 caracteres
* `carrera`: las carreras están codificadas con los nros del 100 al 999
* `promedio`: valor de 0 a 10 con dos decimales ( por ej.: 9,75)

> **La clave está dada por “apellido + nombre + DNI”**

Se pide:

* Crear un TDA que permita implementar de forma sólida lo solicitado a continuación.
* Crear una aplicación que implemente un menú, con las siguientes opciones:
* Cargar el árbol obteniendo la información de un lote de pruebas que se encuentra en archivo binario, ordenado por los mismos campos que la clave del árbol. El árbol debe quedar balanceado.
* Buscar algún dato de la estructura que no sea la clave, según lo que desee el usuario del TDA, por ejemplo DNI, carrera, promedio, etc.
* informar los datos del nodo encontrado (no debe volver a recorrer el árbol)
* mostrar todo el subárbol a partir del nodo encontrado (no debe volver a recorrer el árbol)
* salir

> Tener en cuenta de respetar la abstracción del TDA, lo que implica que las primitivas no deben devolver ninguna referencia al árbol que no sea su raíz.

> *Restricción: Si existen varios nodos que cumplen la condición, se debe tener en cuenta el primero encontrado.*