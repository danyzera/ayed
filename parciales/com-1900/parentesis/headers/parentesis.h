#ifndef PARENTESIS_H
#define PARENTESIS_H

#define ES_BALANCEABLE(c) ((c) == '(' || (c) == ')' || (c) == '{' || (c) == '}' || (c) == '[' || (c) == ']')
#define ES_APERTURA(c) ((c) == '(' || (c) == '{' || (c) == '[')
#define ES_CIERRE_CORRESPONDIENTE(c1, c2) (((c1) == '(' && (c2) == ')') || ((c1) == '{' && (c2) == '}') || ((c1) == '[' && (c2) == ']'))

enum
{
    LLAVE,
    CORCHETE,
    PARENTESIS
};

int parentesis_evaluarBalance(const char *expresion);
int parentesis_evaluarBalanceAlternativo(const char *expresion);

#endif