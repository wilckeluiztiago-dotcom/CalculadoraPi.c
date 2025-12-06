#ifndef TEORIA_NUMEROS_PRIMOS_H
#define TEORIA_NUMEROS_PRIMOS_H

#include <stdint.h>
#include <stdbool.h>

// Verifica se um número é primo (Miller-Rabin)
bool e_primo(uint64_t n);

// Encontra o próximo primo que satisfaz a condição para NTT: p = c * 2^k + 1
// Onde 2^k >= n (tamanho da transformação)
uint64_t encontrar_primo_ntt(uint64_t n, uint64_t inicio);

// Encontra uma raiz primitiva para o primo p
uint64_t encontrar_raiz_primitiva(uint64_t p);

#endif // TEORIA_NUMEROS_PRIMOS_H
