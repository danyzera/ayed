# (3640) ALGORITMOS Y ESTRUCTURAS DE DATOS

**FINAL - MESA B**  
**14 / 12 / 2026**

La guardia de un hospital registra a los pacientes que llegan y a los que son atendidos. De cada paciente se conoce su DNI (entero de hasta 8 dígitos) y su apellido (hasta 30 caracteres).

Los archivos de texto no contienen espacios en blanco y todos sus registros son válidos.

## Parte A

Al llegar, cada paciente recibe una prioridad según su urgencia: **R** (rojo, emergencia), **A** (amarillo, urgencia) o **V** (verde, no urgente).

Cada vez que un médico se libera, atiende al siguiente paciente según estas **reglas**:

- Primero se atienden los rojos; si no hay rojos esperando, los amarillos; si no hay rojos ni amarillos, los verdes.
- Entre pacientes de la misma prioridad, se atiende primero al que llegó antes.

El archivo de texto **`eventos.txt`** contiene, en el orden en que ocurrieron, registros de dos tipos:

- `L;dni;apellido;prioridad`: llega un paciente.
- `A`: un médico se libera y atiende al siguiente paciente.

Un paciente que está esperando no vuelve a registrarse como llegada hasta que es atendido. Si vuelve después, es una llegada nueva y puede tener otra prioridad.

Se debe generar el archivo de texto **`atenciones.txt`**, que contiene:

- Por cada registro `A`, el paciente atendido con el formato `dni;apellido;prioridad`. Si no hay nadie esperando, se escribe `SIN PACIENTES`.
- Al terminar de procesar `eventos.txt`, un registro `EN ESPERA;dni;apellido;prioridad` por cada paciente que quedó sin atender, en el orden en que habría sido atendido.

Desarrollar un programa que muestre `eventos.txt`, genere `atenciones.txt` y muestre `atenciones.txt`.

Fundamente brevemente, en un comentario en el código, la elección de la estructura de datos utilizada.

### Ejemplo

**Entrada (`eventos.txt`):**

```text
L;30111222;Gomez;V
L;40123456;Ruiz;R
A
A
A
L;28999888;Paz;A
```

**Salida (`atenciones.txt`):**

```text
40123456;Ruiz;R
30111222;Gomez;V
SIN PACIENTES
EN ESPERA;28999888;Paz;A
```

> **NOTA:** No utilice ni suponga variables globales.

## Parte B

Se mantienen las prioridades, las reglas de atención y los formatos de `eventos.txt` y `atenciones.txt` de la Parte A. Además, `eventos.txt` puede contener dos registros nuevos:

- `R;dni`: el paciente con ese DNI se retira de la guardia sin ser atendido. En `atenciones.txt` se escribe `RETIRADO;dni;apellido;prioridad`.
- `C;dni;prioridad`: el estado del paciente cambia y pasa a la nueva prioridad. Queda último entre los pacientes que esperan con esa prioridad.

En los registros `R` y `C`, el paciente siempre está esperando.

Un paciente que está esperando no vuelve a registrarse como llegada hasta que es atendido o se retira.

Desarrollar un programa que muestre `eventos.txt`, genere `atenciones.txt` y muestre `atenciones.txt`.

Fundamente brevemente, en un comentario en el código, la elección de la estructura de datos utilizada.

### Ejemplo

**Entrada (`eventos.txt`):**

```text
L;30111222;Gomez;V
L;40123456;Ruiz;V
C;40123456;R
L;28999888;Paz;A
R;28999888
A
A
```

**Salida (`atenciones.txt`):**

```text
RETIRADO;28999888;Paz;A
40123456;Ruiz;R
30111222;Gomez;V
```

> **NOTA:** No utilice ni suponga variables globales.

## Evaluación

Se pide además:

- Correcta elección y **justificación de la estructura de datos utilizada**.
- Leer cada archivo una sola vez.
- No utilizar memoria innecesaria, así como liberar la memoria al finalizar la ejecución.
- Crear al menos 3 lotes de prueba.
- Uso de nombres descriptivos, separación de funciones y prolijidad general.
- Entregar el proyecto con 0 errores y 0 warnings.
- Desarrollar lo solicitado en ANSI C estándar. Declarar las variables al inicio del bloque.
- La correcta ejecución del ejercicio.

## Nota general

- **Para aprobar con nota de 4 a 6, resuelva la Parte A. Para aprobar con nota de 7 o más, resuelva las Partes A y B.**
- **La hora límite de entrega será indicada en el aula.**
- La entrega es por MIEL. Enviar a todos los tutores.
- **Incluya en el encabezado de cada archivo `// DNI_apellido_nombre`.**
- Recuerde antes de comprimir, eliminar las carpetas `bin` y `obj`.
- **Entregue todo, compactado en un único archivo zip. El nombre del archivo debe tener el siguiente formato `DNI_apellido_nombre.zip`.**
- ¡La evaluación es individual!

¡El mayor de los éxitos!

**EVALUACIÓN TOMADA EN LABORATORIO**

> **NOTA:** No utilice ni suponga variables globales.
