#include "aritmetica_basica.h"
#include <string.h>

#define BASE 1000000000 // 10^9, cabe em uint32_t

static int max(int a, int b) { return a > b ? a : b; }

void adicionar_grande_numero(const GrandeNumero *a, const GrandeNumero *b, GrandeNumero *res) {
    size_t max_len = max(a->tamanho, b->tamanho);
    redimensionar_grande_numero(res, max_len + 1);
    
    digito_duplo_t carry = 0;
    for (size_t i = 0; i < max_len || carry; i++) {
        digito_duplo_t soma = carry + (i < a->tamanho ? a->digitos[i] : 0) + (i < b->tamanho ? b->digitos[i] : 0);
        res->digitos[i] = soma % BASE;
        carry = soma / BASE;
        if (i >= res->tamanho) res->tamanho = i + 1;
    }
    res->tamanho = max_len;
    if (res->digitos[max_len] > 0) res->tamanho++;
}

void subtrair_grande_numero(const GrandeNumero *a, const GrandeNumero *b, GrandeNumero *res) {
    // Assume a >= b
    redimensionar_grande_numero(res, a->tamanho);
    
    int64_t borrow = 0;
    for (size_t i = 0; i < a->tamanho; i++) {
        int64_t sub = (int64_t)a->digitos[i] - (i < b->tamanho ? b->digitos[i] : 0) - borrow;
        if (sub < 0) {
            sub += BASE;
            borrow = 1;
        } else {
            borrow = 0;
        }
        res->digitos[i] = (digito_t)sub;
    }
    
    res->tamanho = a->tamanho;
    while (res->tamanho > 1 && res->digitos[res->tamanho - 1] == 0) {
        res->tamanho--;
    }
}

void multiplicar_simples(const GrandeNumero *a, const GrandeNumero *b, GrandeNumero *res) {
    size_t len_res = a->tamanho + b->tamanho;
    redimensionar_grande_numero(res, len_res);
    zerar_grande_numero(res);
    
    for (size_t i = 0; i < a->tamanho; i++) {
        digito_duplo_t carry = 0;
        for (size_t j = 0; j < b->tamanho || carry; j++) {
            digito_duplo_t cur = res->digitos[i + j] + 
                               (digito_duplo_t)a->digitos[i] * (j < b->tamanho ? b->digitos[j] : 0) + 
                               carry;
            res->digitos[i + j] = cur % BASE;
            carry = cur / BASE;
            if (i + j >= res->tamanho) res->tamanho = i + j + 1;
        }
    }
    while (res->tamanho > 1 && res->digitos[res->tamanho - 1] == 0) {
        res->tamanho--;
    }
}

int comparar_grande_numero(const GrandeNumero *a, const GrandeNumero *b) {
    if (a->tamanho != b->tamanho) {
        return a->tamanho > b->tamanho ? 1 : -1;
    }
    for (size_t i = a->tamanho; i > 0; i--) {
        if (a->digitos[i-1] != b->digitos[i-1]) {
            return a->digitos[i-1] > b->digitos[i-1] ? 1 : -1;
        }
    }
    return 0;
}
