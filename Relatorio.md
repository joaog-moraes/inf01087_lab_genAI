# inf01087_lab_genAI
## Laboratório: Assistentes de IA - Introdução à Ciência da Computação

## Parte 1:
**Nome:** *Claude*\
**Data:** *01/12/2026*\
**Versão:** *Paga (Claude Pro)*\
**Link para a conversa:** https://claude.ai/share/0905e6a7-2841-4455-8e28-cb317f5f63f0

# Parte 2:
**Problema escolhido: P vs NP**

**Prompt simples:**\
*Explique brevemente o conceito de P vs NP*

**Prompt elaborado:**\
*Contexto: Uma turma de calouros da ciência da computação no final do primeiro semestre.  A turma já teve uma introdução aos conceitos de pensamento computacional, como problemas computaveis e complexidade de algoritmos. Publico-alvo: esta turma. Tema: uma introdução ao problema P vs NP. Formato: um texto breve que deve caber em no máximo uma página A4, com pelo menos 1 titulo principal e 1 desenvolvimento e uma conclusao, que deve sintetizar o conteudo de maneira clara.*

**Comparação:**\
As respostas diferem principalmente na personalização e no direcionamento do conteúdo. A primeira é genérica e não é voltada a nenhum público específico. A segunda tem um alto grau de personalização para o público que defini, embora por isso não sirva para todas as pessoas.

# Parte 3:
**Prompt:**\
*Gere um código que recebe 5 numeros inteiros e imprime qual é o maior deles. Caso possua números iguais, imprima a quantidade de numeros iguais*\
**Código:**\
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
**Explicação:**\
O código lê os 5 números num laço. Em cada leitura, ele confere se o `scanf` conseguiu ler um número inteiro; se não, descarta o que foi digitado e pede de novo. Depois há um laço que verifica qual deles é o maior. Após isso, para cada valor, um laço verifica se ele já apareceu antes, e depois o código conta quantas vezes ele aparece no vetor. No final, imprime quantas vezes cada número repetido aparece e a quantidade total de números iguais, ou avisa que não há números iguais.

**Análise:**\
O código é completo e possui verificações que eu não pedi explicitamente no prompt. A lógica é simples e usa só coisas que eu já conheço. Porém, a verificação não é perfeita: se eu digitar "12abc", ele aceita como 12.

**Prompt alterado:**\
*Linguagem de programação:* C\
*Nível de expertise:* Sênior (o código pode ser avançado)\
*Comentários:* Comente em cada parte do código que seja complicada, para que até um júnior entenda\
*Entrada:* 5 números inteiros\
*Saída:* o maior deles e a quantidade de números que se repetem\
*Verificações:* o programa deve verificar se todas as entradas são números inteiros, se não, faça um laço que só termina quando todas as entradas são números inteiros.

**Código:**
```
/*
 * maior_repetidos.c
 *
 * Lê 5 números inteiros, informa o maior deles e quantos valores distintos
 * aparecem mais de uma vez.
 *
 * Compilar: gcc -Wall -Wextra -Wpedantic -std=c11 maior_repetidos.c -o maior_repetidos
 */

#include <errno.h>    /* errno, ERANGE: detecta números fora do intervalo de int  */
#include <limits.h>   /* INT_MIN, INT_MAX                                          */
#include <stdbool.h>  /* bool, true, false                                         */
#include <stdio.h>
#include <stdlib.h>   /* strtol, qsort, EXIT_SUCCESS, EXIT_FAILURE                 */
#include <string.h>   /* memcpy, strchr                                            */
#include <ctype.h>    /* isspace                                                   */

#define QTD_NUMEROS 5
#define TAM_LINHA   128   /* tamanho máximo de uma linha digitada */

/*
 * Tenta converter o texto em um int.
 * Retorna true só se o texto inteiro for um número inteiro válido.
 *
 * Por que não usar scanf("%d")? Porque o scanf aceita "12abc" (lê o 12 e deixa
 * o "abc" para a próxima leitura) e não avisa quando o número é grande demais
 * para caber em um int. O strtol nos dá controle sobre esses dois casos.
 */
static bool converter_inteiro(const char *texto, int *resultado)
{
    char *fim;          /* o strtol aponta 'fim' para o primeiro caractere que NÃO foi convertido */
    long valor;

    errno = 0;          /* zeramos antes, porque o strtol só altera errno quando há erro */
    valor = strtol(texto, &fim, 10);

    /* Se 'fim' não andou, nenhum dígito foi lido (ex.: "abc" ou linha vazia). */
    if (fim == texto) {
        return false;
    }

    /* O número não cabe em um long. */
    if (errno == ERANGE) {
        return false;
    }

    /* Em alguns sistemas long é maior que int, então conferimos o intervalo de int. */
    if (valor < INT_MIN || valor > INT_MAX) {
        return false;
    }

    /* Depois do número só pode haver espaços ou o '\n' do Enter.
     * Qualquer outra coisa (ex.: "12abc", "3.5") torna a entrada inválida. */
    while (*fim != '\0') {
        if (!isspace((unsigned char)*fim)) {   /* o cast evita comportamento indefinido com chars negativos */
            return false;
        }
        fim++;
    }

    *resultado = (int)valor;
    return true;
}

/*
 * Lê um inteiro do teclado, repetindo o pedido até que a entrada seja válida.
 * Retorna false apenas se a entrada terminar (EOF, ex.: Ctrl+D), pois aí não
 * há mais o que ler e o laço nunca terminaria.
 */
static bool ler_inteiro(int posicao, int *resultado)
{
    char linha[TAM_LINHA];

    for (;;) {   /* laço infinito: só saímos dele com um 'return' */
        printf("Digite o numero %d: ", posicao);
        fflush(stdout);   /* garante que a mensagem aparece antes de esperar a digitação */

        /* fgets lê a linha inteira (até TAM_LINHA - 1 caracteres), com o '\n'. */
        if (fgets(linha, sizeof linha, stdin) == NULL) {
            return false;
        }

        /* Se não há '\n' na linha, o usuário digitou mais do que cabe no buffer.
         * Descartamos o resto da linha para ele não "vazar" para a próxima leitura. */
        if (strchr(linha, '\n') == NULL) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
                /* apenas descarta */
            }
            printf("Entrada muito longa. Tente novamente.\n");
            continue;
        }

        if (converter_inteiro(linha, resultado)) {
            return true;
        }

        printf("Entrada invalida: digite apenas um numero inteiro.\n");
    }
}

/* Retorna o maior valor do vetor. Pré-condição: qtd >= 1. */
static int encontrar_maior(const int numeros[], size_t qtd)
{
    int maior = numeros[0];
    for (size_t i = 1; i < qtd; i++) {
        if (numeros[i] > maior) {
            maior = numeros[i];
        }
    }
    return maior;
}

/*
 * Função de comparação usada pelo qsort.
 * O qsort é genérico e trabalha com ponteiros 'void *', por isso convertemos
 * para 'const int *' antes de comparar.
 *
 * Retornamos (x > y) - (x < y) em vez de x - y, porque x - y pode estourar
 * o limite de int (ex.: INT_MAX - (-1)) e dar o sinal errado.
 */
static int comparar_inteiros(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);   /* 1 se x > y, -1 se x < y, 0 se iguais */
}

/*
 * Conta quantos valores DISTINTOS aparecem mais de uma vez.
 * Ex.: {3, 3, 3, 7, 7} -> 2 (o 3 e o 7 se repetem).
 *
 * Estratégia: ordenamos uma cópia do vetor; assim, valores iguais ficam lado a
 * lado e basta percorrer os "blocos" de valores iguais.
 */
static size_t contar_repetidos(const int numeros[], size_t qtd)
{
    int copia[QTD_NUMEROS];
    size_t repetidos = 0;

    /* Copiamos para não alterar a ordem original do vetor de quem chamou. */
    memcpy(copia, numeros, qtd * sizeof copia[0]);
    qsort(copia, qtd, sizeof copia[0], comparar_inteiros);

    size_t i = 0;
    while (i < qtd) {
        /* Avança 'j' até o fim do bloco de valores iguais a copia[i]. */
        size_t j = i + 1;
        while (j < qtd && copia[j] == copia[i]) {
            j++;
        }

        /* O bloco tem (j - i) elementos; mais de 1 significa que o valor se repete. */
        if (j - i > 1) {
            repetidos++;
        }

        i = j;   /* pula direto para o próximo valor diferente */
    }

    return repetidos;
}

int main(void)
{
    int numeros[QTD_NUMEROS];

    for (size_t i = 0; i < QTD_NUMEROS; i++) {
        if (!ler_inteiro((int)i + 1, &numeros[i])) {
            fprintf(stderr, "\nErro: a entrada terminou antes de 5 numeros validos.\n");
            return EXIT_FAILURE;
        }
    }

    printf("\nMaior numero: %d\n", encontrar_maior(numeros, QTD_NUMEROS));
    printf("Quantidade de numeros que se repetem: %zu\n",
           contar_repetidos(numeros, QTD_NUMEROS));

    return EXIT_SUCCESS;
}
```
**1:**\
As respostas diferem principalmente na complexidade do código. O segundo é bem maior, dividido em funções e usa bibliotecas que o primeiro não usa. Além disso, eles contam os números iguais de jeitos diferentes: com a entrada 3 3 7 7 1, o primeiro diz 4 e o segundo diz 2.

**2:**\
Em parte. Ele fez o que pedi na linguagem, nos comentários e nas verificações. Mas meu prompt não deixava claro o que era "quantidade de números que se repetem", então ele escolheu uma interpretação diferente da do primeiro código.

**3:**\
Não compreendi completamente, ele inclui diversas bibliotecas que eu não conheço e conceitos em C que eu ainda não aprendi.

**4:**\
O primeiro eu verifiquei olhando o código, já que eu conheço o conteúdo. Depois compilei os dois e testei com algumas entradas, e foi assim que vi a diferença na contagem. Também testei digitando "12abc": o primeiro aceitou como 12 e o segundo pediu de novo. Mesmo assim, não tenho certeza que o segundo está certo em todos os casos, já que não entendi tudo.



