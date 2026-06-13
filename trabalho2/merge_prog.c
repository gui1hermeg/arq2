#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAMANHO 10000 // [cite: 33]

void gerar_elementos(int vetor[]) {
    srand(time(NULL));
    for (int i = 0; i < TAMANHO; i++) {
        vetor[i] = rand() % 100000;
    }
}

// Função auxiliar do Merge Sort para mesclar duas subpartes
void merge(int vetor[], int esquerda, int meio, int direita) {
    int i, j, k;
    int n1 = meio - esquerda + 1;
    int n2 = direita - meio;

    // Vetores temporários
    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++) L[i] = vetor[esquerda + i];
    for (j = 0; j < n2; j++) R[j] = vetor[meio + 1 + j];

    i = 0; j = 0; k = esquerda;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            vetor[k] = L[i];
            i++;
        } else {
            vetor[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        vetor[k] = L[i];
        i++; k++;
    }
    while (j < n2) {
        vetor[k] = R[j];
        j++; k++;
    }
    free(L); free(R);
}

// Função principal do Merge Sort (recursiva)
void merge_sort_recursivo(int vetor[], int esquerda, int direita) {
    if (esquerda < direita) {
        int meio = esquerda + (direita - esquerda) / 2;

        merge_sort_recursivo(vetor, esquerda, meio);
        merge_sort_recursivo(vetor, meio + 1, direita);

        merge(vetor, esquerda, meio, direita);
    }
}

// Função para envelopar a chamada do Merge Sort [cite: 48]
void merge_sort(int vetor[]) {
    merge_sort_recursivo(vetor, 0, TAMANHO - 1);
}

void salvar_arquivo(const char *nome_arquivo, int vetor[]) {
    FILE *arquivo = fopen(nome_arquivo, "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }
    for (int i = 0; i < TAMANHO; i++) {
        fprintf(arquivo, "%d\n", vetor[i]);
    }
    fclose(arquivo);
}

int main() {
    // Declare vetor [10000] inteiros
    int *vetor = malloc(TAMANHO * sizeof(int));
    
    printf("Gerando elementos aleatórios...\n");
    gerar_elementos(vetor);

    printf("Ordenando com Merge Sort...\n");
    merge_sort(vetor);

    printf("Aplicando operações aritméticas...\n");
    // Para cada vetor[i], fazer: vetor[i] = vetor[i]/2 + 1
    for (int i = 0; i < TAMANHO; i++) {
        vetor[i] = (vetor[i] / 2) + 1;
    }

    printf("Salvando o arquivo final...\n");
    salvar_arquivo("vetor_ordenado_merge.txt", vetor);

    printf("Processo concluído com sucesso!\n");
    
    free(vetor);
    return 0;
}