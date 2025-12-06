#ifndef ARITMETICA_MODULAR_H
#define ARITMETICA_MODULAR_H

#include <stdint.h>
#include "tipos_grandes.h"

// Funções para aritmética modular com inteiros de 64 bits (para NTT)
uint64_t soma_modular(uint64_t a, uint64_t b, uint64_t mod);
uint64_t subtracao_modular(uint64_t a, uint64_t b, uint64_t mod);
uint64_t multiplicacao_modular(uint64_t a, uint64_t b, uint64_t mod);
uint64_t exponenciacao_modular(uint64_t base, uint64_t expoente, uint64_t mod);
uint64_t inverso_modular(uint64_t n, uint64_t mod);

#endif // ARITMETICA_MODULAR_H
