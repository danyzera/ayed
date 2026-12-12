# Ejercicio

Los archivos XML constituyen uno de los métodos más conocidos y eficientes para almacenar y transferir datos en internet.

Los archivos XML (**Extensible Markup Language**) son archivos de texto plano o sin formato y su extensión es “`.xml`”. Se usan para guardar y organizar datos de forma estructurada. Son como "cajas" que contienen información, con etiquetas que describen qué es cada dato. No hace nada por sí solo, solo organiza información para que otros programas la lean o procesen fácilmente.

Sus principales características son:
* *Estructura de árbol*: Los datos se organizan en niveles, como una jerarquía.
* *Etiquetas personalizadas*: Puedes crear tus propias etiquetas para describir los datos.
* *Legible*: Es un archivo de texto, así que lo puedes abrir y entender fácilmente. Usa etiquetas similares a HTML, pero personalizables.
* *Universal*: Funciona en cualquier sistema o programa.
* *Extensible*: No tiene etiquetas predefinidas; tú decides qué etiquetas usar.
* *Autodescriptivo*: Las etiquetas explican el contenido. Por ejemplo:

```xml
<nombre>Juan</nombre>
```

Estos archivos sirven para:

* Guardar datos de forma organizada.
* Intercambiar información entre sistemas.
* Usarse en configuraciones de programas.

> Se pide hacer una programa “validador_básico” para verificar archivos “.xml”. A continuación se describen los puntos que debe validar.

# Puntos

* Debe comenzar con la declaración:

```xml
<?xml version="xx.zz" >
```

Define la versión en la cual fue creado el archivo. `xx.zz` es el nro. de versión utilizado.

* Etiquetas: las etiquetas siempre vienen en pares: una etiqueta de apertura y una etiqueta de cierre. La etiqueta de cierre siempre comienza con una barra inclinada (`/`). Toda etiqueta debe cerrarse explícitamente.

```xml
<etiqueta>contenido</etiqueta>
```

* Sensibilidad a mayúsculas y minúsculas: XML distingue entre mayúsculas y minúsculas.

```txt
INCORRECTO: <Libro>El principito</libro>
CORRECTO: <libro>El principito</libro>
```

* Las etiquetas No pueden estar cruzadas o desordenadas:

○ INCORRECTO:

```xml
<libro>
<titulo>El principito
</libro>
</titulo>
```

○ CORRECTO:

```xml
<libro>
<titulo>El principito</titulo>
</libro>
```

* No debe validar la correcta indentación del código,

> Justificar la elección de la estructura de datos utilizada.