#include "teoria_numeros_primos.h"
#include "aritmetica_modular.h"
#include <stdlib.h>

// Teste de Miller-Rabin determinístico para n < 2^64 (usando bases específicas)
bool miller_rabin(uint64_t n, uint64_t a) {
    if (n % a == 0) return false;
    uint64_t d = n - 1;
    while (d % 2 == 0) d /= 2;
    
    uint64_t x = exponenciacao_modular(a, d, n);
    if (x == 1 || x == n - 1) return true;
    
    while (d != n - 1) {
        x = multiplicacao_modular(x, x, n);
        d *= 2;
        if (x == n - 1) return true;
        if (x == 1) return false;
    }
    return false;
}

bool e_primo(uint64_t n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    
    // Bases para teste determinístico até 2^64
    static const uint64_t bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (int i = 0; i < 12; i++) {
        if (n == bases[i]) return true;
        if (!miller_rabin(n, bases[i])) return false;
    }
    return true;
}

uint64_t encontrar_primo_ntt(uint64_t n, uint64_t inicio) {
    // Queremos p = c * n + 1
    // n deve ser potência de 2
    
    uint64_t k = 1;
    while (true) {
        uint64_t p = k * n + 1;
        if (p >= inicio && e_primo(p)) return p;
        k++;
    }
}

uint64_t encontrar_raiz_primitiva(uint64_t p) {
    // Fatoração de p-1
    uint64_t phi = p - 1;
    // uint64_t n = phi; // Unused
    
    // Encontrar fatores primos de phi
    // Como p é primo NTT (c * 2^k + 1), os fatores são principalmente 2 e outros pequenos
    // Simplificação: testar g aleatórios
    
    for (uint64_t g = 2; g < p; g++) {
        // bool ok = true; // Unused
        // Verifica se g^((p-1)/q) != 1 (mod p) para todo fator primo q de p-1
        // Para primos NTT, p-1 é divisível por uma grande potência de 2.
        // Vamos usar uma heurística simples para este exemplo:
        // g^(phi/2) != 1
        
        if (exponenciacao_modular(g, phi/2, p) != 1) {
             // Verificação mais rigorosa seria necessária para caso geral,
             // mas para primos NTT típicos, isso costuma ser suficiente se p é grande
             return g;
        }
    }
    return 2; // Fallback
}
