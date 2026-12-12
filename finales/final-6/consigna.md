# Ejercicio

Se reciben dos archivos de texto "`p1.txt`" y "`p2.txt`", que contienen cada uno la información de un polinomio. Estos archivos no guardan ningún orden, e incluso pueden contener varios términos de igual potencia. Cada término del polinomio aparece en una línea del archivo de texto, de la siguiente forma:

```text
X(potencia nro entero)(coeficiente nro entero)
```

> La equis (o variable), y los paréntesis, **aparecen de forma literal en el archivo.**

- En caso de que la potencia o el coeficiente no tenga signo explícito, se asume positivo.

# Se pide

Leer una única vez el archivo, y generar un **polinomio que sea la suma de ambos polinomios**.

```
pResultado = p1 + p2
```

> *El polinomio resultado debe contener un único término por potencia, con coeficiente distinto de cero. Debe quedar ordenado en orden descendente por potencia. El polinomio resultado debe ser almacenado en un archivo "`pResultado.txt`" con el mismo formato que el archivo original. Mostrar el archivo generado al finalizar.*

# Comentarios

* Hubieron 45~60min para resolverlo.

* Usar char, y no string, para variables (?).