# Ítem A

Implemente una **primitiva genérica recursiva para mostrar una lista simplemente enlazada en orden inverso**, sólo debe mostrar los nodos que cumplan una condición (por ej., que su clave sea par, que algún dato de la estructura supere un tope, los menores a una cantidad, etc). No utilice bucles. **(INDISPENSABLE QUE ESTA FUNCIÓN ESTÉ CORRECTA PARA APROBAR)**

Desarrolle un main y demuestre el correcto funcionamiento de la primitiva desarrollada.

# Ítem B

Dado un archivo binario **"productos.dat"**. Este archivo no tiene ningún tipo de orden. Cada registro contiene:

- **cod:** código de producto (5 caracteres)
- **tipo:** un carácter que indica el tipo de producto
- **cant:** cantidad en stock (número entero)

**Se pide:**

1. Crear el lote de prueba.
2. Crear el archivo **"prodTC.idx"**, el mismo es un índice para el archivo **"productos.dat"**. La clave del índice debe ser por tipo y cod. **(INDISPENSABLE QUE ESTA FUNCIÓN ESTÉ CORRECTA PARA APROBAR)**
3. Desarrollar la función **"mostrarArbolGrafico"** para comprobar visualmente que el árbol generado por el índice está balanceado.
4. Liberar toda la memoria que se haya utilizado.