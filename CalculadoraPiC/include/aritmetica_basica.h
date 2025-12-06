#ifndef ARITMETICA_BASICA_H
#define ARITMETICA_BASICA_H

#include "tipos_grandes.h"

// Adição: res = a + b
void adicionar_grande_numero(const GrandeNumero *a, const GrandeNumero *b, GrandeNumero *res);

// Subtração: res = a - b
void subtrair_grande_numero(const GrandeNumero *a, const GrandeNumero *b, GrandeNumero *res);

// Multiplicação simples (escola) para números pequenos
void multiplicar_simples(const GrandeNumero *a, const GrandeNumero *b, GrandeNumero *res);

// Comparação: 1 se a > b, -1 se a < b, 0 se a == b
int comparar_grande_numero(const GrandeNumero *a, const GrandeNumero *b);

#endif // ARITMETICA_BASICA_H
