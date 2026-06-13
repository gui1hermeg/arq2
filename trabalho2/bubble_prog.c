#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAMANHO 10000 // Tamanho considerável exigido [cite: 33]

// Função para gerar os elementos aleatórios [cite: 34, 40]
void gerar_elementos(int vetor[]) {
    // Inicializa a semente do gerador com o tempo atual para ser aleatório
    srand(time(NULL)); 
    for (int i = 0; i < TAMANHO; i++) {
        vetor[i] = rand() % 100000; // Gera números entre 0 e 99999
    }
}

// Implementação do Bubble Sort [cite: 41]
void bubble_sort(int vetor[]) {
    int i, j, aux;
    for (i = 0; i < TAMANHO - 1; i++) {
        for (j = 0; j < TAMANHO - i - 1; j++) {
            if (vetor[j] > vetor[j + 1]) {
                aux = vetor[j];
                vetor[j] = vetor[j + 1];
                vetor[j + 1] = aux;
            }
        }
    }
}

// Função para salvar o vetor em arquivo de texto [cite: 44]
void salvar_arquivo(const char *nome_arquivo, int vetor[]) {
    FILE *arquivo = fopen(nome_arquivo, "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para escrita!\n");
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

    printf("Ordenando com Bubble Sort (isso pode demorar um pouco)...\n");
    bubble_sort(vetor);

    printf("Aplicando operações aritméticas...\n");
    // Para cada vetor[i], fazer: vetor[i] = vetor[i]/2 + 1
    for (int i = 0; i < TAMANHO; i++) {
        vetor[i] = (vetor[i] / 2) + 1;
    }

    printf("Salvando o arquivo final...\n");
    salvar_arquivo("vetor_ordenado_bubble.txt", vetor);

    printf("Processo concluído com sucesso!\n");
    
    free(vetor);
    return 0;
}