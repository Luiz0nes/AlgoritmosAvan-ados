#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_HASH 10

// =====================
// Estrutura da sala
// =====================
typedef struct Sala {
    char nome[50];
    char pista[100];
    struct Sala* esquerda;
    struct Sala* direita;
} Sala;


// =====================
// Estrutura da BST de pistas
// =====================
typedef struct PistaNode {
    char pista[100];
    struct PistaNode* esquerda;
    struct PistaNode* direita;
} PistaNode;


// =====================
// Estrutura da tabela hash
// =====================
typedef struct HashNode {
    char pista[100];
    char suspeito[50];
    struct HashNode* prox;
} HashNode;

HashNode* tabelaHash[TAM_HASH];


// =====================
// Função hash simples
// =====================
int funcaoHash(char* chave) {
    int soma = 0;

    for(int i = 0; chave[i] != '\0'; i++)
        soma += chave[i];

    return soma % TAM_HASH;
}


// =====================
// Inserir pista na tabela hash
// =====================
void inserirNaHash(char pista[], char suspeito[]) {

    int indice = funcaoHash(pista);

    HashNode* novo = (HashNode*) malloc(sizeof(HashNode));

    strcpy(novo->pista, pista);
    strcpy(novo->suspeito, suspeito);

    novo->prox = tabelaHash[indice];
    tabelaHash[indice] = novo;
}


// =====================
// Buscar suspeito de uma pista
// =====================
char* encontrarSuspeito(char pista[]) {

    int indice = funcaoHash(pista);

    HashNode* atual = tabelaHash[indice];

    while(atual != NULL) {

        if(strcmp(atual->pista, pista) == 0)
            return atual->suspeito;

        atual = atual->prox;
    }

    return NULL;
}


// =====================
// Criar sala
// =====================
Sala* criarSala(char nome[], char pista[]) {

    Sala* nova = (Sala*) malloc(sizeof(Sala));

    strcpy(nova->nome, nome);
    strcpy(nova->pista, pista);

    nova->esquerda = NULL;
    nova->direita = NULL;

    return nova;
}


// =====================
// Inserir pista na BST
// =====================
PistaNode* inserirPista(PistaNode* raiz, char pista[]) {

    if(raiz == NULL) {

        PistaNode* nova = (PistaNode*) malloc(sizeof(PistaNode));

        strcpy(nova->pista, pista);
        nova->esquerda = NULL;
        nova->direita = NULL;

        return nova;
    }

    if(strcmp(pista, raiz->pista) < 0)
        raiz->esquerda = inserirPista(raiz->esquerda, pista);

    else if(strcmp(pista, raiz->pista) > 0)
        raiz->direita = inserirPista(raiz->direita, pista);

    return raiz;
}


// =====================
// Mostrar pistas em ordem
// =====================
void exibirPistas(PistaNode* raiz) {

    if(raiz != NULL) {

        exibirPistas(raiz->esquerda);
        printf("- %s\n", raiz->pista);
        exibirPistas(raiz->direita);
    }
}


// =====================
// Contar pistas de suspeito
// =====================
int contarPistasSuspeito(PistaNode* raiz, char suspeito[]) {

    if(raiz == NULL)
        return 0;

    int total = 0;

    char* s = encontrarSuspeito(raiz->pista);

    if(s != NULL && strcmp(s, suspeito) == 0)
        total++;

    total += contarPistasSuspeito(raiz->esquerda, suspeito);
    total += contarPistasSuspeito(raiz->direita, suspeito);

    return total;
}


// =====================
// Explorar mansão
// =====================
void explorarSalas(Sala* atual, PistaNode** pistas) {

    char op;

    while(atual != NULL) {

        printf("\nVocê está em: %s\n", atual->nome);

        if(strlen(atual->pista) > 0) {

            printf("Pista encontrada: %s\n", atual->pista);
            *pistas = inserirPista(*pistas, atual->pista);
        }

        printf("\nEscolha:\n");
        printf("e - esquerda\n");
        printf("d - direita\n");
        printf("s - sair\n");
        printf("Opção: ");
        scanf(" %c", &op);

        if(op == 'e') {

            if(atual->esquerda != NULL)
                atual = atual->esquerda;
            else
                printf("Não há caminho à esquerda.\n");
        }

        else if(op == 'd') {

            if(atual->direita != NULL)
                atual = atual->direita;
            else
                printf("Não há caminho à direita.\n");
        }

        else if(op == 's')
            break;

        else
            printf("Opção inválida!\n");
    }
}


// =====================
// Julgamento final
// =====================
void verificarSuspeitoFinal(PistaNode* pistas) {

    char suspeito[50];

    printf("\nPistas coletadas:\n");
    exibirPistas(pistas);

    printf("\nDigite o nome do suspeito: ");
    scanf(" %[^\n]", suspeito);

    int qtd = contarPistasSuspeito(pistas, suspeito);

    if(qtd >= 2)
        printf("\nAcusação confirmada! %s é o culpado!\n", suspeito);

    else
        printf("\nProvas insuficientes contra %s.\n", suspeito);
}


// =====================
// MAIN
// =====================
int main() {

    PistaNode* pistas = NULL;

    // Inicializa hash
    for(int i=0;i<TAM_HASH;i++)
        tabelaHash[i] = NULL;

    // Associação pista -> suspeito
    inserirNaHash("Pegadas no tapete", "Mordomo");
    inserirNaHash("Faca fora do lugar", "Cozinheiro");
    inserirNaHash("Livro aberto suspeito", "Professor");
    inserirNaHash("Carta rasgada", "Heranca");
    inserirNaHash("Carro ainda quente", "Motorista");


    // Criar salas
    Sala* hall = criarSala("Hall de Entrada","Pegadas no tapete");
    Sala* sala = criarSala("Sala de Estar","Livro aberto suspeito");
    Sala* cozinha = criarSala("Cozinha","Faca fora do lugar");
    Sala* quarto = criarSala("Quarto","Carta rasgada");
    Sala* garagem = criarSala("Garagem","Carro ainda quente");
    Sala* jardim = criarSala("Jardim","");
    Sala* biblioteca = criarSala("Biblioteca","");

    // Montar árvore da mansão
    hall->esquerda = sala;
    hall->direita = cozinha;

    sala->esquerda = biblioteca;
    sala->direita = jardim;

    cozinha->esquerda = quarto;
    cozinha->direita = garagem;

    printf("=== DETECTIVE QUEST ===\n");

    explorarSalas(hall, &pistas);

    verificarSuspeitoFinal(pistas);

    return 0;
}