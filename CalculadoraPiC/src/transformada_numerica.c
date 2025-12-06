#include "transformada_numerica.h"
#include "aritmetica_modular.h"
#include <stdlib.h>

// Reverte os bits de um índice
static size_t reverter_bits(size_t i, size_t log_n) {
    size_t rev = 0;
    for (size_t j = 0; j < log_n; j++) {
        if ((i >> j) & 1) {
            rev |= (1 << (log_n - 1 - j));
        }
    }
    return rev;
}

void ntt(uint64_t *a, size_t n, bool inversa, uint64_t mod, uint64_t raiz) {
    size_t log_n = 0;
    while (((size_t)1 << log_n) < n) log_n++;
    
    // Bit-reversal permutation
    for (size_t i = 0; i < n; i++) {
        size_t rev = reverter_bits(i, log_n);
        if (i < rev) {
            uint64_t temp = a[i];
            a[i] = a[rev];
            a[rev] = temp;
        }
    }
    
    // Butterfly operations
    for (size_t len = 2; len <= n; len <<= 1) {
        // uint64_t wlen = raiz; // Unused
        // Ajustar raiz para o comprimento atual: wlen = raiz^(n/len)
        // Assumindo que 'raiz' passada é a raiz primitiva de ordem n
        // Se inversa, wlen = wlen^-1
        
        // Nota: A raiz passada deve ser de ordem 'n'.
        // Para sub-blocos, precisamos de raiz de ordem 'len'.
        // w_len = g ^ ((mod-1)/len)
        // Mas aqui recebemos 'raiz' que já é g^((mod-1)/n).
        // Então w_len para este estágio é raiz ^ (n/len).
        
        uint64_t w_base = raiz;
        if (inversa) {
            w_base = inverso_modular(raiz, mod);
        }
        
        // wlen = w_base ^ (n/len)
        uint64_t w_passo = exponenciacao_modular(w_base, n / len, mod);
        
        for (size_t i = 0; i < n; i += len) {
            uint64_t w = 1;
            for (size_t j = 0; j < len / 2; j++) {
                uint64_t u = a[i + j];
                uint64_t v = multiplicacao_modular(a[i + j + len / 2], w, mod);
                
                a[i + j] = soma_modular(u, v, mod);
                a[i + j + len / 2] = subtracao_modular(u, v, mod);
                
                w = multiplicacao_modular(w, w_passo, mod);
            }
        }
    }
    
    if (inversa) {
        uint64_t n_inv = inverso_modular(n, mod);
        for (size_t i = 0; i < n; i++) {
            a[i] = multiplicacao_modular(a[i], n_inv, mod);
        }
    }
}
