# inf01087_lab_genAI
## Laboratório: Assistentes de IA - Introdução à Ciência da Computação

## Parte 1:
**Nome:** *Claude*
**Data:** *01/12/2026*
**Versão:** *Paga (Claude Pro)*
**Link para a conversa:** *https://claude.ai/share/0905e6a7-2841-4455-8e28-cb317f5f63f0*

# Parte 2:
**Problema escolhido: P vs NP**
Primeiro eu pedi uma explicação breve sobre o problema, depois contextualizei o prompt, com contexto, publico alvo, tema e formato.\
As respostas se diferem principalmente no âmbito da personalização e no direcionamento do conteúdo. Ou seja, o primeiro é muito genérico e não atende nenhum público específico, já o segundo possui um alto grau de personalização, embora não sirva para todas as pessoas.

# Parte 3:
**Prompt:**
*Gere um código que recebe 5 numeros inteiros e imprime qual é o maior deles. Caso possua números iguais, imprima a quantidade de numeros iguais*
**Código:**
```
#include <stdio.h>

#define TAM 5

int main(void) {
    int numeros[TAM];
    int i, j;

    /* Leitura dos 5 números */
    for (i = 0; i < TAM; i++) {
        printf("Digite o numero %d: ", i + 1);
        while (scanf("%d", &numeros[i]) != 1) {
            printf("Entrada invalida. Digite um numero inteiro: ");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);   /* descarta a entrada invalida */
        }
    }

    /* Encontra o maior */
    int maior = numeros[0];
    for (i = 1; i < TAM; i++) {
        if (numeros[i] > maior) {
            maior = numeros[i];
        }
    }
    printf("\nMaior numero: %d\n", maior);

    /* Conta os números repetidos */
    int total_iguais = 0;
    for (i = 0; i < TAM; i++) {
        /* verifica se esse valor ja apareceu antes (para nao contar duas vezes) */
        int ja_contado = 0;
        for (j = 0; j < i; j++) {
            if (numeros[j] == numeros[i]) {
                ja_contado = 1;
            }
        }
        if (ja_contado) {
            continue;
        }

        /* conta quantas vezes o valor aparece no vetor */
        int vezes = 0;
        for (j = 0; j < TAM; j++) {
            if (numeros[j] == numeros[i]) {
                vezes++;
            }
        }

        if (vezes > 1) {
            printf("O numero %d aparece %d vezes.\n", numeros[i], vezes);
            total_iguais += vezes;
        }
    }

    if (total_iguais == 0) {
        printf("Nao ha numeros iguais.\n");
    } else {
        printf("Total de numeros iguais: %d\n", total_iguais);
    }

    return 0;
}
```
**Explicação:**
O código lê os 5 números num laço. Esse laço possui verificações que verificam se o caractere foi válido. Depois há um laço que verifica qual deles é o maior. Após isso, um laço verifica se o valor já apareceu antes. Depois o código conta quantas vezes o valor aparece no vetor. No final, imprime quantas vezes o numero aparece e imprime se há números iguais, se sim, indica a quantiade de numeros iguais.
**Analise:**
O código é completo e possui verificações que eu não pedi explicitamente no prompt. Pode-se concluir que o Claude gerou um código superior ao que pedi no prompt.

**Prompt alterado:**
Linguagem de programação: C
Nível de expertise: Senior
Comentários: comente em cada parte do código que seja complicada, para que até um júnior entenda
Entrada e saída: 5 números inteiros, o maior deles e a quantidade de números que se repetem
Tarefa: 
