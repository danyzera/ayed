#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../headers/parentesis.h"

#define PATH_LOTE_PARENTESIS "file/txt/lote_parentesis.txt"
#define PATH_RESULTADOS "file/txt/resultados.txt"
#define BUF_LEN 256

void lote_procesar(FILE *expresionesParaEvaluar, FILE *resultado);

int main()
{
    FILE *expresionesParaEvaluar, *resultado;
    
    expresionesParaEvaluar = fopen(PATH_LOTE_PARENTESIS, "r");
    if ( !expresionesParaEvaluar ) exit(1);
    resultado = fopen(PATH_RESULTADOS, "w");
    if ( !resultado ) { fclose(expresionesParaEvaluar); exit(1); }

    lote_procesar(expresionesParaEvaluar, resultado);

    fclose( expresionesParaEvaluar );
    fclose( resultado );

    return 0;
}

void lote_procesar(FILE *expresionesParaEvaluar, FILE *resultado)
{
    char registro[BUF_LEN];
    int evaluacionCadena;
    unsigned registros, exitos;
    size_t posicionSaltoDeLinea;

    rewind(expresionesParaEvaluar);
    rewind(resultado);

    registros = 0;
    exitos = 0;

    while ( fgets(registro, BUF_LEN, expresionesParaEvaluar) )
    {
        posicionSaltoDeLinea = strcspn(registro, "\r\n");
        *( registro + posicionSaltoDeLinea ) = '\0';

        evaluacionCadena = parentesis_evaluarBalance(registro);
        fprintf (resultado, "Expresion: %s, evaluacion balance: %s\n", registro, evaluacionCadena ? "True" : "False");
        registros++;
        if ( evaluacionCadena ) exitos++;
    }

    fprintf(resultado, "\n\n");

    if ( registros > 0 )
    {
        fprintf(resultado, "Porcentaje de exito en la evaluacion: %.2f%%\n", ((float)exitos/registros) * 100.0 );
    }
    else
    {
        fprintf(resultado, "No se procesaron registros.\n");
    }
}