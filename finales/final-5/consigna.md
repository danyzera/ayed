# Ejercicio

Dado un archivo “`datos.txt`" el mismo contiene la información de un árbol binario de búsqueda.

* El archivo ha sido guardado en pre-orden, es decir, **guarda un árbol con una forma determinada**.

Cada nodo guarda “clave-dato”. La clave es una cadena de caracteres de longitud máxima de 5 caracteres (se asegura que estos caracteres no incluyen el “-” ni el blanco “ “) y el dato es un valor numérico entero.

Se pide crear un menú:

* cargar árbol: carga el árbol a partir del archivo “datos.txt”.
* cantidad de nodos un nivel “n”: indica la cantidad de nodos de un nivel “n” indicado por el usuario. Si el nivel
no existe retorna 0 (CERO), caso contrario indica la cantidad de nodos de dicho nivel.
* ¿el nivel “n” es completo?: dado un nivel indicado por el usuario, indica si dicho nivel está completo, en caso
de no estar completo indica la cantidad de nodos que faltan para que dicho nivel esté completo.
* salir.

> Trabajar de forma óptima. Hacer genérico todo lo que pueda ser genérico.