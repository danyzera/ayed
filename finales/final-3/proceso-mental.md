# Ideas principales

* `operaciones.txt` tiene *todos* los movimientos que se hacen: tanto ingresos como despachos.

* Esto ya de por sí es poco ortodoxo, pero supongo que es el desafío, este hecho de evaluar si los despachos se pueden realizar con lo que se tiene hasta el momento.

* "*los ingresos deben ser agrupados por destino, manteniendo su orden*"... ¿Eh? Me confunde porque el archivo de operaciones ya de por sí tiene un orden, ¿a qué se refiere con "agrupar los ingresos"? Interpreto yo que refiere a agruparlos en memoria (agrupamiento y ordenamiento me llevó a pensar en una estructura de **lista**, o **lista doble**). Veremos.

* Me decanto finalmente por usar una lista doble, y en caso de darme cuenta que no era la estructura apropiada, lo rehago y justifico por qué.

* Por ahora, una lista doble me parece lo correcto porque hay que usar ordenamientos, y desplazarse sobre los paquetes que hay en memoria.

* Aparte, porque lista simple practiqué mucho y no quiero usar siempre lo mismo.

* En cuanto a ordenamientos, si no me equivoco, por el approach que le estoy dando al ejercicio, lo único que cambiaría al contemplar la parte B del examen es que a la función de comparación se le sumaría la prioridad de los paquetes urgentes. Es decir, primero compara por `destino` —porque es el campo que designa el agrupamiento— y dentro de la '*sección*' en la lista de los paquetes para un mismo destino, se realiza la distinción por carácter de urgencia.

* Para sintetizar, en la lista, lo que dará el ordenamiento será: `destino`, `urgencia`, y luego el orden de llegada, que es una suerte de 'metadato' ya que no es un campo en sí, evidentemente. El orden de llegada se contempla cambiando el operador de comparación a la hora de hacer la inserción ordenada en la lista.

# Plot twist

* Evidentemente mi primer approach estaba muy lejos de ser el adecuado, ya que ignoré la muy importante —y molesta— línea que dice tal que: "***En cada despacho se debe acceder sólo a los paquetes pertenecientes al correspondiente destino***".

* La realidad es que no la ignoré, sino que no la entendí, y lo que sugiere es alguna estructura que provea *acceso directo*; es decir, pongo un índice y ya me encuentro consultando los paquetes que tengan un destino puntual.

* En mi versión, lo que hago es recorrer la lista hasta estar en el primer paquete de un destino concreto, y esto no cumple con el enunciado precedente.

* Si bien es verdad que mi interpretación fue pobre, en mí defensa estudié poco lo que vendría siendo estructuras anidadas, es decir, estructuras adentro de otras estructuras.

* Para este caso, lo más óptimo podría tratarse de un arreglo de `d` posiciones, en donde cada posición tiene dos **colas** (una urgente, y una normal).

> A pesar de todo esto, la solución que planteé funciona, aunque evidentemente no óptimamente.

# Cola de prioridades

* Como me quedé con bronca, voy a desarrollar el TDA cola de prioridades, que aplica para este ejercicio, y voy a desarrollar la solución posta. La solución vieja está en `/solucion-deprecada`.