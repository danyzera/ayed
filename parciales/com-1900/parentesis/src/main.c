#include <stdio.h>
#include "../headers/parentesis.h"

int main()
{
    int i;

    char *lote[] = {
        "((a+b)*c)",
        "((a+b)*c))",
        "((a+b)*c",
        "}])([{",
        "{[(}])",
        "{[()]}",
        "a+b*c",
        "",
        "()",
        "[]{}()",
        "({[]})",
        "({[()]})",
        "((a+b)+(c*d))",
        "([)]",
        "(((())))",
        "((())",
        "())(",
        "{[(a+b)*(c-d)]/e}"
    };

    printf("\n==============================\n");
    printf("\n============REGULAR===========\n");
    printf("\n==============================\n\n");

    for ( i = 0 ; (size_t) i < sizeof(lote)/sizeof(lote[0]) ; i++ )
    {
        printf ("Expresion: %s, evaluacion balance: %s\n", lote[i], parentesis_evaluarBalance(lote[i]) ? "True" : "False");
    }

    printf("\n==============================\n");
    printf("\n==========ALTERNATIVA=========\n");
    printf("\n==============================\n\n");
    
    for ( i = 0 ; (size_t) i < sizeof(lote)/sizeof(lote[0]) ; i++ )
    {
        printf ("Expresion: %s, evaluacion balance: %s\n", lote[i], parentesis_evaluarBalanceAlternativo(lote[i]) ? "True" : "False");
    }

    return 0;
}