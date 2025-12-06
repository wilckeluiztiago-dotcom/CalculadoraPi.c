#ifndef TIPOS_GRANDES_H
#define TIPOS_GRANDES_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

// Definição do tipo base para os dígitos (usando uint64_t para evitar overflow na multiplicação)
// No entanto, para NTT, geralmente usamos um módulo primo.
// Vamos usar uint32_t para os "dígitos" (que serão coeficientes do polinômio)
// para facilitar a multiplicação modular em uint64_t.
typedef uint32_t digito_t;
typedef uint64_t digito_duplo_t;

// Estrutura para representar um número grande
typedef struct {
    digito_t *digitos;  // Array de dígitos
    size_t tamanho;     // Número de dígitos usados
    size_t capacidade;  // Tamanho alocado do array
    int sinal;          // 1 para positivo, -1 para negativo, 0 para zero
} GrandeNumero;

// Funções de criação e destruição
GrandeNumero* criar_grande_numero(size_t capacidade_inicial);
void destruir_grande_numero(GrandeNumero *gn);
void redimensionar_grande_numero(GrandeNumero *gn, size_t nova_capacidade);
GrandeNumero* copiar_grande_numero(const GrandeNumero *origem);
void zerar_grande_numero(GrandeNumero *gn);

#endif // TIPOS_GRANDES_H
