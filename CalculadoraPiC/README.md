# Super Calculadora de Pi em C

**Autor:** Luiz Tiago Wilcke  
**Ano:** 2025

Este projeto é uma implementação avançada de uma calculadora de Pi capaz de atingir 20.000 dígitos de precisão. Ele foi construído do zero utilizando conceitos profundos de Teoria dos Números, incluindo Transformada Numérica de Teoria (NTT) para multiplicação rápida de grandes números.

## Características

- **Precisão Extrema:** Projetado para calcular dezenas de milhares de dígitos.
- **Arquitetura Modular:** Composto por 15 bibliotecas C independentes.
- **Teoria dos Números:** Utiliza aritmética modular, raízes primitivas e NTT.
- **Performance:** Multiplicação baseada em FFT/NTT O(N log N).

## Estrutura do Projeto

O código é dividido em módulos lógicos:

1.  `tipos_grandes`: Estruturas de dados para BigInt.
2.  `utilitarios_memoria`: Gerenciamento de memória.
3.  `aritmetica_basica`: Operações fundamentais (+, -, cmp).
4.  `aritmetica_modular`: Operações modulares para NTT.
5.  `teoria_numeros_primos`: Geração de primos para NTT.
6.  `transformada_numerica`: Implementação da NTT.
7.  `multiplicacao_fft`: Multiplicação rápida via NTT.
8.  `divisao_precisa`: Divisão de alta precisão.
9.  `funcoes_especiais`: Raiz quadrada e potências.
10. `serie_chudnovsky`: Algoritmo principal para Pi.
11. `entrada_saida`: I/O.
12. `fatoracao`: Utilitários de fatoração.
13. `raizes_primitivas`: Busca de geradores.
14. `constantes_matematicas`: Constantes pré-calculadas.
15. `configuracao_sistema`: Configurações globais.

## Como Compilar

Utilize o `Makefile` incluído:

```bash
make
```

## Como Executar

```bash
./bin/calculadora_pi [numero_de_digitos]
```

Exemplo:

```bash
./bin/calculadora_pi 20000
```

## Teoria

O cálculo baseia-se na série de Chudnovsky, que converge extremamente rápido (cerca de 14 dígitos por termo). Para lidar com os números gigantes necessários, implementamos uma biblioteca de aritmética de precisão arbitrária (BigInt) que utiliza a Transformada Numérica de Teoria (NTT) para realizar multiplicações em tempo quase linear, ao invés do tempo quadrático da multiplicação escolar tradicional.
