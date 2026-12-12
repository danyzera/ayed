# Ejercicio

Considere la estructura producto con los siguientes atributos:

- `cod`: Código de producto de 8 caracteres (por ejemplo MART0001)
- `descripcion`: 30 caracteres (ej: Martillo rojo n5 generico)
- `stock`: cantidad de unidades, entero sin signo.
- `precio`: precio unitario, flotante.
- `f_ult_actualizacion`: Fecha de última actualización del registro, t_fecha(dd/mm/aaaa).

# Se pide

- Crear una lista doblemente enlazada de productos.

- Crear un archivo de texto como lote de pruebas con al menos 20 productos sin ningún orden en particular y cargarlos en la lista de la misma manera que vienen dados. La lista de productos debe contener códigos duplicados. Debe encontrar la manera de no recorrer la lista varias veces para esta operación.

- Crear una primitiva de lista que elimine los duplicados de la lista dejando únicamente un registro para cada clave. Utilicela para dejar un único código de producto por producto condensando la información con el siguiente criterio:

- Stock: se suman.
- Fecha de última actualización: queda la fecha más actual.
- Precio y descripción: quedan los que coincidan con la fecha de última actualización más actual.

- Crear la primitiva “reduce” y luego utilicela para:
- Calcular los “Ingresos brutos potenciales” que es el importe que se obtendría al vender todo el el stock.
- Obtener una lista aparte con los productos que superen un importe ingresado por teclado.

- Mostrar el resultado por pantalla.

> Tener en cuenta que las primitivas de lista deben ser completamente genéricas. Debe entregar un archivo de texto “pruebas.txt” donde detalle los casos de prueba testeados Debe indicar que es lo que pretende probar con el caso en cuestión. El archivo debe indicar el caso que desea probar, las entradas y su respectiva salida esperada. Se espera que contemple los casos frontera.