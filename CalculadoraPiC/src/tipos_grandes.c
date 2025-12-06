#include "tipos_grandes.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

GrandeNumero* criar_grande_numero(size_t capacidade_inicial) {
    GrandeNumero *gn = (GrandeNumero*) malloc(sizeof(GrandeNumero));
    if (gn == NULL) {
        fprintf(stderr, "Erro: Falha ao alocar memória para GrandeNumero\n");
        exit(EXIT_FAILURE);
    }
    
    if (capacidade_inicial == 0) capacidade_inicial = 1;
    
    gn->digitos = (digito_t*) calloc(capacidade_inicial, sizeof(digito_t));
    if (gn->digitos == NULL) {
        free(gn);
        fprintf(stderr, "Erro: Falha ao alocar dígitos para GrandeNumero\n");
        exit(EXIT_FAILURE);
    }
    
    gn->tamanho = 1; // Começa com 0 (tamanho 1)
    gn->capacidade = capacidade_inicial;
    gn->sinal = 0; // Zero neutro
    
    return gn;
}

void destruir_grande_numero(GrandeNumero *gn) {
    if (gn != NULL) {
        if (gn->digitos != NULL) {
            free(gn->digitos);
        }
        free(gn);
    }
}

void redimensionar_grande_numero(GrandeNumero *gn, size_t nova_capacidade) {
    if (gn == NULL) return;
    if (nova_capacidade < gn->tamanho) nova_capacidade = gn->tamanho;
    if (nova_capacidade == 0) nova_capacidade = 1;
    
    digito_t *novos_digitos = (digito_t*) realloc(gn->digitos, nova_capacidade * sizeof(digito_t));
    if (novos_digitos == NULL) {
        fprintf(stderr, "Erro: Falha ao redimensionar GrandeNumero\n");
        exit(EXIT_FAILURE);
    }
    
    // Se aumentou, zerar a nova parte
    if (nova_capacidade > gn->capacidade) {
        memset(novos_digitos + gn->capacidade, 0, (nova_capacidade - gn->capacidade) * sizeof(digito_t));
    }
    
    gn->digitos = novos_digitos;
    gn->capacidade = nova_capacidade;
}

GrandeNumero* copiar_grande_numero(const GrandeNumero *origem) {
    if (origem == NULL) return NULL;
    
    GrandeNumero *copia = criar_grande_numero(origem->capacidade);
    memcpy(copia->digitos, origem->digitos, origem->capacidade * sizeof(digito_t));
    copia->tamanho = origem->tamanho;
    copia->sinal = origem->sinal;
    
    return copia;
}

void zerar_grande_numero(GrandeNumero *gn) {
    if (gn == NULL) return;
    memset(gn->digitos, 0, gn->capacidade * sizeof(digito_t));
    gn->tamanho = 1;
    gn->sinal = 0;
}
