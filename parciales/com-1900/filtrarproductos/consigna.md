# Ejercicio 1

Dada la siguiente estructura t_producto:

* cod: cadena de 8 caracteres (ej MART1825)
* desc: cadena de 20 caracteres
* stock: entero
* f_ult_actualizacion: t_fecha. Contiene la fecha en la que se actualizo por última vez el registro
* precio: flotante

# Se pide

* Crear una lista simplemente enlazada de Productos.

* Crear un archivo de texto como lote de pruebas con al menos 20 productos sin ningún orden en particular y cargarlos en la lista de manera ordenada. La lista de productos debe contener códigos duplicados.

* Crear una primitiva de lista que elimine los duplicados de la lista dejando únicamente un registro para cada código de producto condensándolo con el siguiente criterio:

> * Stock: se suman
> * Fecha de última actualización: queda la fecha más actual.
> * Precio y descripción: quedan los que coincidan con la fecha de última actualización más actual.

* Crear una primitiva “filter” y luego utilícela para filtrar la lista y mostrar todos los productos cuyo precio sea mayor a un determinado monto ingresado por el usuario y la fecha de ultima actualización sea menor que una fecha ingresada por el usuario.

* Mostrar el resultado por pantalla e imprimirlo en un archivo de texto. Tener en cuenta que las primitivas de lista deben ser completamente genéricas.