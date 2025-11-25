/*
	-------------------------------------------
	- Diogo da Silva Oliveira  	-> 202408142897
	-------------------------------------------
	- Heverton Santos 			-> 202408182864
	-------------------------------------------
	- João Pedro Dias Ribeiro 	-> 202408238266
	-------------------------------------------
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_COMPONENTES 50

// Estrutura principal
typedef struct {
    char nome[50];
    char tipo[30];
    int prioridade;
    int quantidade;
} Componente;

// Vetor global de componentes
Componente componentes[MAX_COMPONENTES];
int total = 0;

// Controle para saber se está ordenado por nome
bool ordenadoPorNome = false;


// Cadastra um novo componente no vetor global
void cadastrarComponente() {

    if (total >= MAX_COMPONENTES) {
        printf("\nMochila cheia!\n");
        return;
    }

    printf("\nNome do produto: "); // PEDE O NOME DO ITEM
    scanf(" %s", componentes[total].nome);

    printf("Tipo: "); // PEDE O TIPO DO ITEM
    scanf(" %s", componentes[total].tipo);

    printf("Prioridade (1-5): "); // PEDE A PRIORIDADE DO ITEM
    scanf("%d", &componentes[total].prioridade);

    printf("Quantidade: "); // PEDE A QUANTIDADE DO ITEM
    scanf("%d", &componentes[total].quantidade);

    total++;
}


// Mostra todos os componentes cadastrados
void mostrarComponentes() {
	//Forma avançada de apresentar os itens
    printf("\n=========================================== LISTA DE PRODUTOS ===========================================\n");
    printf("| %-2s | %-50s | %-30s | %-10s | %-10s |\n",
           "ID", "Nome", "Tipo", "Prioridade", "Qtd");
    printf("-----------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < total; i++) {
        printf("| %-2d | %-50s | %-30s | %-10d | %-10d |\n",
               i + 1,
               componentes[i].nome,
               componentes[i].tipo,
               componentes[i].prioridade,
               componentes[i].quantidade);
    }

    printf("-----------------------------------------------------------------------------------------------------------\n\n");
}

// Bubble Sort por nome
void bubbleSortNome(Componente v[], int n) {

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (strcmp(v[j].nome, v[j + 1].nome) > 0) {
                Componente temp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = temp;
            }
        }
    }

    ordenadoPorNome = true;
    printf("Ordenado por nome.\n");
}


// Insertion Sort por tipo
void insertionSortTipo(Componente v[], int n) {

    for (int i = 1; i < n; i++) {

        Componente chave = v[i];
        int j = i - 1;

        while (j >= 0 && strcmp(v[j].tipo, chave.tipo) > 0) {
            v[j + 1] = v[j];
            j--;
        }

        v[j + 1] = chave;
    }

    ordenadoPorNome = false;
    printf("Ordenado por tipo.\n");
}


// Selection Sort por prioridade crescente
void selectionSortPrioridade(Componente v[], int n) {

    for (int i = 0; i < n - 1; i++) {
        int min = i;

        for (int j = i + 1; j < n; j++) {
            if (v[j].prioridade < v[min].prioridade) {
                min = j;
            }
        }

        if (min != i) {
            Componente temp = v[i];
            v[i] = v[min];
            v[min] = temp;
        }
    }

    ordenadoPorNome = false;
    printf("Ordenado por prioridade.\n");
}


// Mede tempo de execução
void medirTempo(void (*func)(Componente[], int), Componente v[], int n) {

    clock_t inicio = clock();
    func(v, n);
    clock_t fim = clock();

    double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;

    printf("Tempo de execução: %.6f segundos\n", tempo);
}

// Busca binária por nome
int buscaBinariaPorNome(Componente v[], int n, char nome[]) {

    if (!ordenadoPorNome) {
        printf("ERRO: A lista não está ordenada por nome!\n");
        return -2;
    }

    int esq = 0, dir = n - 1;

    while (esq <= dir) {

        int meio = (esq + dir) / 2;
        int cmp = strcmp(v[meio].nome, nome);

        if (cmp == 0) return meio;
        else if (cmp < 0) esq = meio + 1;
        else dir = meio - 1;
    }

    return -1;
}


// Monta a torre de fuga
void montarTorre() {

    if (total == 0) {
        printf("Nenhum componente cadastrado.\n");
        return;
    }

    Componente copia[MAX_COMPONENTES];

    for (int i = 0; i < total; i++)
        copia[i] = componentes[i];

    for (int i = 0; i < total - 1; i++) {
        int best = i;

        for (int j = i + 1; j < total; j++) {
            if (copia[j].prioridade > copia[best].prioridade)
                best = j;
        }

        if (best != i) {
            Componente temp = copia[i];
            copia[i] = copia[best];
            copia[best] = temp;
        }
    }

    printf("\n--- MONTAGEM DA TORRE DE FUGA ---\n");
    printf("%-3s | %-20s | %-10s | %-10s\n", "P", "NOME", "TIPO", "QTD");
    printf("-----------------------------------------------\n");

    for (int i = 0; i < total; i++) {
        printf("%-3d | %-20s | %-10s | %-10d\n",
               copia[i].prioridade,
               copia[i].nome,
               copia[i].tipo,
               copia[i].quantidade);
    }

    printf("\nTorre montada!\n");
}
void menuPrincipal() {
    int opc;

    do {
        printf("\n====================================\n");
        printf("        TORRE DE FUGA - MENU\n");
        printf("====================================\n");
        printf("1 - Cadastrar componente\n");
        printf("2 - Mostrar componentes\n");
        printf("3 - Ordenar por nome\n");
        printf("4 - Ordenar por tipo\n");
        printf("5 - Ordenar por prioridade\n");
        printf("6 - Buscar por nome\n");
        printf("7 - Montar torre\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opc);

        switch (opc) {
            case 1: cadastrarComponente(); break;
            case 2: mostrarComponentes(); break;
            case 3: medirTempo(bubbleSortNome, componentes, total); break;
            case 4: medirTempo(insertionSortTipo, componentes, total); break;
            case 5: medirTempo(selectionSortPrioridade, componentes, total); break;

            case 6: {
                char nome[50];
                printf("Nome para buscar: ");
                scanf("%s", nome);
                int pos = buscaBinariaPorNome(componentes, total, nome);

                if (pos >= 0)
                    printf("Componente encontrado no ID %d!\n", pos + 1);
                else if (pos == -1)
                    printf("Não encontrado.\n");
                break;
            }

            case 7:
                montarTorre();
                break;
        }

    } while (opc != 0);
}

int main() {
    menuPrincipal();
    return 0;
}