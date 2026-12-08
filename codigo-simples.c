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
