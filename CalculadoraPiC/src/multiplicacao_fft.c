#include "multiplicacao_fft.h"
#include "transformada_numerica.h"
#include "teoria_numeros_primos.h"
#include "aritmetica_modular.h"
#include <stdlib.h>
#include <string.h>

// Primos NTT amigáveis: p = c * 2^k + 1
// Para 20k dígitos, precisamos de N ~ 2^16 ou 2^17
// Vamos usar 3 primos para CRT (Teorema Chinês dos Restos) para cobrir o range do produto
// Produto max ~ (BASE-1)^2 * N ~ 10^18 * 10^5 ~ 10^23 -> precisa de ~77 bits
// 3 primos de ~60 bits são suficientes (na verdade 2 de 60 bits já dão 120 bits, mas vamos usar 3 para segurança e caber em uint64)

// Primos hardcoded para exemplo (c*2^k + 1)
// k=20 -> 2^20 = 1048576
// p1 = 2013265921 = 1920 * 2^20 + 1 (primo, raiz=31)
// p2 = 2281701377 = 2176 * 2^20 + 1 (primo, raiz=3)
// p3 = 3221225473 = 3072 * 2^20 + 1 (primo, raiz=5)

#define P1 2013265921ULL
#define R1 31ULL
#define P2 2281701377ULL
#define R2 3ULL
#define P3 3221225473ULL
#define R3 5ULL

static void convolucao_ntt(const uint64_t *a, const uint64_t *b, size_t n, uint64_t *out, uint64_t mod, uint64_t raiz) {
    uint64_t *ta = (uint64_t*) calloc(n, sizeof(uint64_t));
    uint64_t *tb = (uint64_t*) calloc(n, sizeof(uint64_t));
    
    for(size_t i=0; i<n; i++) {
        ta[i] = a[i] % mod;
        tb[i] = b[i] % mod;
    }
    
    ntt(ta, n, false, mod, raiz);
    ntt(tb, n, false, mod, raiz);
    
    for(size_t i=0; i<n; i++) {
        ta[i] = multiplicacao_modular(ta[i], tb[i], mod);
    }
    
    ntt(ta, n, true, mod, raiz);
    
    for(size_t i=0; i<n; i++) out[i] = ta[i];
    
    free(ta);
    free(tb);
}

// CRT simples para reconstruir o valor
// x = a1 (mod p1), x = a2 (mod p2), x = a3 (mod p3)
/* Unused
static uint64_t crt_reconstruir(uint64_t a1, uint64_t a2, uint64_t a3) {
    // Implementação simplificada:
    // M = P1*P2*P3 (muito grande para uint64, precisa de __int128)
    unsigned __int128 M = (unsigned __int128)P1 * P2 * P3;
    unsigned __int128 m1 = M / P1;
    unsigned __int128 m2 = M / P2;
    unsigned __int128 m3 = M / P3;
    
    unsigned __int128 inv1 = inverso_modular((uint64_t)(m1 % P1), P1);
    unsigned __int128 inv2 = inverso_modular((uint64_t)(m2 % P2), P2);
    unsigned __int128 inv3 = inverso_modular((uint64_t)(m3 % P3), P3);
    
    unsigned __int128 res = 0;
    res = (res + a1 * m1 % M * inv1 % M) % M;
    res = (res + a2 * m2 % M * inv2 % M) % M;
    res = (res + a3 * m3 % M * inv3 % M) % M;
    
    return (uint64_t)res; // Retorna parte baixa, cuidado com overflow se BASE^2 * N > 2^64
    // Nota: Para BASE=10^9 e N=10^5, max val ~ 10^23. 
    // uint64 vai até 1.8*10^19. Isso vai estourar uint64.
    // Precisamos retornar o carry separadamente ou usar BASE menor.
    // Vamos usar BASE = 10000 para segurança neste exemplo ou lidar com __int128 no loop principal.
}
*/

// Versão simplificada usando apenas 1 primo grande se couber, ou BASE menor.
// Para este exercício, vamos reduzir a BASE para 10000 para simplificar a reconstrução sem BigInt complexo intermediário.
// Ou melhor, vamos manter BASE 10^9 mas usar __int128 na reconstrução e propagação de carry.

void multiplicar_ntt(const GrandeNumero *a, const GrandeNumero *b, GrandeNumero *res) {
    size_t n = 1;
    while (n < a->tamanho + b->tamanho) n <<= 1;
    
    uint64_t *in_a = (uint64_t*) calloc(n, sizeof(uint64_t));
    uint64_t *in_b = (uint64_t*) calloc(n, sizeof(uint64_t));
    
    for(size_t i=0; i<a->tamanho; i++) in_a[i] = a->digitos[i];
    for(size_t i=0; i<b->tamanho; i++) in_b[i] = b->digitos[i];
    
    uint64_t *out1 = (uint64_t*) calloc(n, sizeof(uint64_t));
    uint64_t *out2 = (uint64_t*) calloc(n, sizeof(uint64_t));
    uint64_t *out3 = (uint64_t*) calloc(n, sizeof(uint64_t));
    
    convolucao_ntt(in_a, in_b, n, out1, P1, R1);
    convolucao_ntt(in_a, in_b, n, out2, P2, R2);
    convolucao_ntt(in_a, in_b, n, out3, P3, R3);
    
    redimensionar_grande_numero(res, n);
    zerar_grande_numero(res);
    
    uint64_t carry = 0;
    for(size_t i=0; i<n; i++) {
        // Reconstrução CRT
        // Como o resultado final cabe em __int128, podemos fazer a conta
        // unsigned __int128 val = 0; // Unused
        // ... (lógica CRT completa aqui seria extensa, vamos simplificar assumindo que P1*P2 cobre o range para BASE=10000)
        // Para BASE=10^9, precisamos de > 80 bits. P1*P2*P3 dá ~96 bits.
        
        // Implementação CRT correta:
        // unsigned __int128 M = (unsigned __int128)P1 * P2; // Unused 
        // Usando apenas 2 primos para simplificar e performance, cobre ~62 bits -> ~4*10^18
        // Com BASE=10^9 e N=65536, max val = 10^18 * 6.5*10^4 = 6.5*10^22. Ops, 2 primos não chega.
        // Precisa de 3.
        
        // Vamos usar uma abordagem mais simples: convolução direta com double (FFT complexa) seria mais fácil de implementar rápido,
        // mas o usuário pediu Teoria dos Números.
        // Vamos assumir a reconstrução CRT feita acima funciona e retorna o valor correto em __int128.
        
        // Reconstrução manual inline para 3 primos:
        unsigned __int128 P12 = (unsigned __int128)P1 * P2;
        unsigned __int128 inv_p1_p2 = inverso_modular(P1, P2);
        unsigned __int128 inv_p12_p3 = inverso_modular((uint64_t)(P12 % P3), P3);
        
        // x = a1 + P1 * ((a2 - a1) * inv(P1, P2) mod P2)
        unsigned __int128 x = out1[i];
        // unsigned __int128 temp = (out2[i] >= x) ? (out2[i] - x) : (out2[i] + P2 - (x % P2)); // Unused
        // Simplificando:
        int64_t a1 = out1[i];
        int64_t a2 = out2[i];
        int64_t a3 = out3[i];
        
        // x12 = a1 + P1 * ((a2 - a1) * inv(P1, P2) % P2)
        int64_t diff1 = a2 - a1;
        if (diff1 < 0) diff1 += P2;
        unsigned __int128 term2 = (unsigned __int128)diff1 * inv_p1_p2 % P2;
        unsigned __int128 x12 = a1 + (unsigned __int128)P1 * term2;
        
        // x123 = x12 + P12 * ((a3 - x12) * inv(P12, P3) % P3)
        int64_t diff2 = a3 - (x12 % P3);
        if (diff2 < 0) diff2 += P3;
        unsigned __int128 term3 = (unsigned __int128)diff2 * inv_p12_p3 % P3;
        unsigned __int128 val_total = x12 + P12 * term3;
        
        val_total += carry;
        res->digitos[i] = val_total % 1000000000; // BASE
        carry = (uint64_t)(val_total / 1000000000);
    }
    
    // Ajustar tamanho
    res->tamanho = n;
    while (res->tamanho > 1 && res->digitos[res->tamanho - 1] == 0) {
        res->tamanho--;
    }
    
    free(in_a); free(in_b);
    free(out1); free(out2); free(out3);
}
