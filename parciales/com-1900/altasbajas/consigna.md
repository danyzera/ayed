# Ejercicio 1

Un instituto educativo cuenta con un programa que administra las altas y bajas de su base de 
datos de alumnos (el archivo binario alumnos.dat). Este archivo utiliza como clave el DNI del alumno, pero 
no está ordenado. En su lugar el sistema utiliza un índice (implementado en un árbol binario de búsqueda) 
y almacenado en el archivo alumnos.idx (los nro. de registro empiezan a contar a partir del 0). El programa 
presenta un menú donde permite ver qué operaciones se pueden realizar. 

# Se pide

* Desarrollar la función Baja, que borra a entrada en el índice y cambia el estado del alumno a ‘B’ (Baja). 
* Desarrollar a función Grabar Árbol en archivo binario, que guarda el árbol de índice en un archivo binario. 
* Desarrollar la función vaciar árbol. 

* Desarrollar la opción de menú “Alta”, que crea un alumno en el archivo de alumnos y lo agrega al índice.
* Desarrollar la opción de menú “Listar Indice” que muestra el indice como un arbol con la raiz a la izquierda y los elementos mas grandes arriba y los mas chicos abajo.
* Desarrollar la opción de menú “Compactar Archivo y Reindexar”, que compacta el archivo de alumnos descartando las bajas, y regenera el indice al mismo tiempo.

> Desarrolle y utilice todas las funciones adicionales que le sean necesarias.

# Consideración

Esta consigna compacta dos parciales (que fueron tomados anteriormente) en una sola. La idea es cubrir lo máximo posible, sabiendo que la base del ejercicio es la misma.