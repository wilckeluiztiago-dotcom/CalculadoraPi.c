#ifndef MULTIPLICACAO_FFT_H
#define MULTIPLICACAO_FFT_H

#include "tipos_grandes.h"

// Multiplicação usando NTT
void multiplicar_ntt(const GrandeNumero *a, const GrandeNumero *b, GrandeNumero *res);

#endif // MULTIPLICACAO_FFT_H
