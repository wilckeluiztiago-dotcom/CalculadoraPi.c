#ifndef TRANSFORMADA_NUMERICA_H
#define TRANSFORMADA_NUMERICA_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

// Realiza a Transformada Numérica de Teoria (NTT)
// a: array de entrada/saída
// n: tamanho da transformada (deve ser potência de 2)
// inversa: true para inversa, false para direta
// mod: módulo primo
// raiz: raiz primitiva da unidade de ordem n
void ntt(uint64_t *a, size_t n, bool inversa, uint64_t mod, uint64_t raiz);

#endif // TRANSFORMADA_NUMERICA_H
