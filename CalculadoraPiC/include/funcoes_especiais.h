#ifndef FUNCOES_ESPECIAIS_H
#define FUNCOES_ESPECIAIS_H

#include "tipos_grandes.h"

// Raiz quadrada inteira de alta precisão
// Retorna floor(sqrt(n * 10^precisao))
void raiz_quadrada_grande(const GrandeNumero *n, GrandeNumero *res, size_t precisao);

#endif // FUNCOES_ESPECIAIS_H
