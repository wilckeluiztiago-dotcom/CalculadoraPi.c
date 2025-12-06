#ifndef DIVISAO_PRECISA_H
#define DIVISAO_PRECISA_H

#include "tipos_grandes.h"

// Divisão de alta precisão: res = a / b
// Precisão define quantos dígitos decimais queremos no resultado
void dividir_grande_numero(const GrandeNumero *a, const GrandeNumero *b, GrandeNumero *res, size_t precisao);

#endif // DIVISAO_PRECISA_H
