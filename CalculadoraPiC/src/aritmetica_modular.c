#include "aritmetica_modular.h"

uint64_t soma_modular(uint64_t a, uint64_t b, uint64_t mod) {
    uint64_t res = a + b;
    if (res >= mod) res -= mod;
    return res;
}

uint64_t subtracao_modular(uint64_t a, uint64_t b, uint64_t mod) {
    if (a >= b) return a - b;
    return mod - (b - a);
}

// Multiplicação modular segura para evitar overflow de 64 bits
// Usa __int128 se disponível (GCC/Clang suportam)
uint64_t multiplicacao_modular(uint64_t a, uint64_t b, uint64_t mod) {
    unsigned __int128 res = (unsigned __int128)a * b;
    return (uint64_t)(res % mod);
}

uint64_t exponenciacao_modular(uint64_t base, uint64_t expoente, uint64_t mod) {
    uint64_t resultado = 1;
    base %= mod;
    
    while (expoente > 0) {
        if (expoente % 2 == 1) {
            resultado = multiplicacao_modular(resultado, base, mod);
        }
        base = multiplicacao_modular(base, base, mod);
        expoente /= 2;
    }
    return resultado;
}

// Algoritmo Euclides Estendido para inverso modular
uint64_t inverso_modular(uint64_t n, uint64_t mod) {
    return exponenciacao_modular(n, mod - 2, mod);
}
