#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura das salas da mansão (árvore binária)
typedef struct Sala {
    char nome[50];
    char pista[100];
    struct Sala* esquerda;
    struct Sala* direita;
} Sala;

// Estrutura da árvore de pistas (BST)
typedef struct PistaNode {
    char pista[100];
    struct PistaNode* esquerda;
    struct PistaNode* direita;
} PistaNode;


// Cria uma nova sala dinamicamente
Sala* criarSala(char nome[], char pista[]) {
    Sala* nova = (Sala*) malloc(sizeof(Sala));

    strcpy(nova->nome, nome);
    strcpy(nova->pista, pista);

    nova->esquerda = NULL;
    nova->direita = NULL;

    return nova;
}


// Insere pista na árvore BST
PistaNode* inserirPista(PistaNode* raiz, char pista[]) {

    if (raiz == NULL) {
        PistaNode* nova = (PistaNode*) malloc(sizeof(PistaNode));
        strcpy(nova->pista, pista);
        nova->esquerda = NULL;
        nova->direita = NULL;
        return nova;
    }

    if (strcmp(pista, raiz->pista) < 0)
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    else if (strcmp(pista, raiz->pista) > 0)
        raiz->direita = inserirPista(raiz->direita, pista);

    return raiz;
}


// Exibe pistas em ordem alfabética (percurso em ordem)
void exibirPistas(PistaNode* raiz) {

    if (raiz != NULL) {
        exibirPistas(raiz->esquerda);
        printf("- %s\n", raiz->pista);
        exibirPistas(raiz->direita);
    }

}


// Exploração das salas e coleta de pistas
void explorarSalasComPistas(Sala* atual, PistaNode** pistasRaiz) {

    char escolha;

    while (atual != NULL) {

        printf("\nVocê está em: %s\n", atual->nome);

        // verifica se há pista na sala
        if (strlen(atual->pista) > 0) {
            printf("Pista encontrada: %s\n", atual->pista);
            *pistasRaiz = inserirPista(*pistasRaiz, atual->pista);
        }

        printf("\nEscolha o caminho:\n");
        printf("e - esquerda\n");
        printf("d - direita\n");
        printf("s - sair\n");
        printf("Opção: ");
        scanf(" %c", &escolha);

        if (escolha == 'e') {
            if (atual->esquerda != NULL)
                atual = atual->esquerda;
            else
                printf("Não há caminho à esquerda.\n");
        }

        else if (escolha == 'd') {
            if (atual->direita != NULL)
                atual = atual->direita;
            else
                printf("Não há caminho à direita.\n");
        }

        else if (escolha == 's') {
            break;
        }

        else {
            printf("Opção inválida!\n");
        }

    }

}


// Função principal
int main() {

    PistaNode* pistas = NULL;

    // Criação das salas
    Sala* hall = criarSala("Hall de Entrada", "Pegadas no tapete");
    Sala* salaEstar = criarSala("Sala de Estar", "Copo quebrado");
    Sala* cozinha = criarSala("Cozinha", "Faca fora do lugar");
    Sala* biblioteca = criarSala("Biblioteca", "Livro aberto suspeito");
    Sala* jardim = criarSala("Jardim", "Pegadas na terra");
    Sala* quarto = criarSala("Quarto", "Carta rasgada");
    Sala* garagem = criarSala("Garagem", "Carro ainda quente");

    // Montagem da árvore da mansão
    hall->esquerda = salaEstar;
    hall->direita = cozinha;

    salaEstar->esquerda = biblioteca;
    salaEstar->direita = jardim;

    cozinha->esquerda = quarto;
    cozinha->direita = garagem;

    printf("=== Detective Quest ===\n");

    explorarSalasComPistas(hall, &pistas);

    printf("\nPistas coletadas (ordem alfabética):\n");
    exibirPistas(pistas);

    return 0;
}