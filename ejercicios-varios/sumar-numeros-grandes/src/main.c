#include <pila.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX(A,B) ((A)>(B)?(A):(B))

// EJERCICIO DE SUMA DE DOS ENTEROS MUY GRANDES

// Se asume que se obtuvo el parseo de un número entero muy grande,
// persistido en un archivo por ejemplo, y se lo convirtió a una cadena
// si se quiere realizar tal implementación, es un ejercicio aparte
// se deja el manejo de memoria del resultado a la aplicación

void sumarNumerosGrandes(char *, const char *, const char *);

int main()
{
    char numeroUno[] = "145926936301593520601537153923596072128159";
    char numeroDos[] = "5819415063189159639149815826019248235936191859235923895432";
    char * resultado;
    size_t maximoTotalDigitos, maximoEntreAmbos;
    
    maximoEntreAmbos = MAX(strlen(numeroUno),strlen(numeroDos));
    maximoTotalDigitos = maximoEntreAmbos + 1;
    resultado = (char*)malloc(maximoTotalDigitos * sizeof(char));
    if (!resultado)
    {
        exit(1);
    }

    printf("Numero 1:\t %s\n\n", numeroUno);
    printf("Numero 2:\t %s\n\n", numeroDos);

    sumarNumerosGrandes(resultado,numeroUno,numeroDos);

    printf("El resultado de la suma es:\t %s\n\n", resultado);

    free(resultado);
    return 0;
}

// Desperdicio máximo de memoria de 1B
// No implica un memory leak, ya que se libera en el main, donde se asignó también
// Solo sirve para suma, es decir, hay que pasarle como parámetros cadenas que sólo
// contengan dígitos numéricos, y devolverá la suma de ambos números en la cadena resultado, que debe estar previamente reservada

void sumarNumerosGrandes(char * resultado,
                            const char * numeroUno, const char * numeroDos)
{
    tPila pilaNumeroUno, pilaNumeroDos, pilaResultadoParcial;
    int digitoTransformado, digitoLeido;
    int resultadoParcial, acarreo, seguirSumando;

    pila_crear(&pilaNumeroUno);
    pila_crear(&pilaNumeroDos);
    pila_crear(&pilaResultadoParcial);

    while (*numeroUno) // O(n), asume que en ambas cadenas solo hay dígitos numéricos, sino se rompe todo
    {
        digitoTransformado = (int)(*numeroUno) - (int)'0';
        pila_push
        (
            &pilaNumeroUno,
            &digitoTransformado,
            sizeof(digitoTransformado)
        );
        numeroUno++;
    }

    while (*numeroDos) // O(m)
    {
        digitoTransformado = (int)(*numeroDos) - (int)'0';
        pila_push
        (
            &pilaNumeroDos,
            &digitoTransformado,
            sizeof(digitoTransformado)
        );
        numeroDos++;
    }

    // En esta altura, quedan dos pilas de números enteros, en donde
    // El tope tiene la cantidad de unidades del número, el siguiente tiene
    // la cantidad de decenas, centenas, y así...

    seguirSumando = 1;
    acarreo = 0;

    while (seguirSumando)
    {
        if (!pila_isEmpty(&pilaNumeroUno) && !pila_isEmpty(&pilaNumeroDos))
        {
            resultadoParcial = 0;
            pila_pop
            (
                &pilaNumeroUno,
                &digitoLeido,
                sizeof(digitoLeido)
            );
            resultadoParcial += digitoLeido;
            
            pila_pop
            (
                &pilaNumeroDos,
                &digitoLeido,
                sizeof(digitoLeido)
            );
            resultadoParcial += digitoLeido;

            if (acarreo)
            {
                resultadoParcial += 1;
                acarreo = 0;
            }

            if (resultadoParcial >= 10)
            {
                acarreo = 1;
                resultadoParcial -= 10;
                pila_push
                (
                    &pilaResultadoParcial,
                    &resultadoParcial,
                    sizeof(resultadoParcial)
                );
            }
            else
            {
                pila_push
                (
                    &pilaResultadoParcial,
                    &resultadoParcial,
                    sizeof(resultadoParcial)
                );
            }
        }
        else if (!pila_isEmpty(&pilaNumeroUno) && pila_isEmpty(&pilaNumeroDos))
        {
            resultadoParcial = 0;
            pila_pop
            (
                &pilaNumeroUno,
                &digitoLeido,
                sizeof(digitoLeido)
            );
            resultadoParcial += digitoLeido;

            if (acarreo)
            {
                resultadoParcial += 1;
                acarreo = 0;
            }

            if (resultadoParcial >= 10)
            {
                acarreo = 1;
                resultadoParcial -= 10;
                pila_push
                (
                    &pilaResultadoParcial,
                    &resultadoParcial,
                    sizeof(resultadoParcial)
                );
            }
            else
            {
                pila_push
                (
                    &pilaResultadoParcial,
                    &resultadoParcial,
                    sizeof(resultadoParcial)
                );
            }
        }
        else if (pila_isEmpty(&pilaNumeroUno) && !pila_isEmpty(&pilaNumeroDos))
        {
            resultadoParcial = 0;
            pila_pop
            (
                &pilaNumeroDos,
                &digitoLeido,
                sizeof(digitoLeido)
            );
            resultadoParcial += digitoLeido;

            if (acarreo)
            {
                resultadoParcial += 1;
                acarreo = 0;
            }

            if (resultadoParcial >= 10)
            {
                acarreo = 1;
                resultadoParcial -= 10;
                pila_push
                (
                    &pilaResultadoParcial,
                    &resultadoParcial,
                    sizeof(resultadoParcial)
                );
            }
            else
            {
                pila_push
                (
                    &pilaResultadoParcial,
                    &resultadoParcial,
                    sizeof(resultadoParcial)
                );
            }
        }
        else seguirSumando = 0;
    }

    if (acarreo)
    {
        resultadoParcial = 1;
        pila_push
        (
            &pilaResultadoParcial,
            &resultadoParcial,
            sizeof(resultadoParcial)
        );
        acarreo = 0;
    }

    while (pila_pop(&pilaResultadoParcial,&digitoLeido,sizeof(digitoLeido)))
    {
        *resultado = (char)(digitoLeido+(int)'0');
        resultado++;
    }
    *resultado = '\0';

    pila_vaciar(&pilaNumeroUno);
    pila_vaciar(&pilaNumeroDos);
    pila_vaciar(&pilaResultadoParcial);
}