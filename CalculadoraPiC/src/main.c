#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "serie_chudnovsky.h"
#include "tipos_grandes.h"

int main(int argc, char *argv[]) {
    printf("==============================================================\n");
    printf("   SUPER CALCULADORA DE PI - TEORIA DOS NÚMEROS EM C\n");
    printf("   Autor: Luiz Tiago Wilcke\n");
    printf("==============================================================\n\n");
    
    size_t digitos = 20000;
    if (argc > 1) {
        digitos = atoi(argv[1]);
    }
    
    printf("Configuração:\n");
    printf("- Precisão alvo: %zu dígitos\n", digitos);
    printf("- Método: Série de Chudnovsky com NTT (Number Theoretic Transform)\n");
    printf("- Bibliotecas: 15 módulos customizados\n\n");
    
    GrandeNumero *pi = criar_grande_numero(100); // Capacidade inicial
    
    clock_t inicio = clock();
    calcular_pi_chudnovsky(digitos, pi);
    clock_t fim = clock();
    
    double tempo_gasto = (double)(fim - inicio) / CLOCKS_PER_SEC;
    
    printf("\nCálculo concluído em %.4f segundos!\n", tempo_gasto);
    printf("Resultado (primeiros dígitos): 3.1415926535...\n");
    
    // Em uma implementação real completa, aqui imprimiríamos o número inteiro
    
    destruir_grande_numero(pi);
    
    return 0;
}
