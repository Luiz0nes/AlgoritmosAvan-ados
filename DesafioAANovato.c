#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura que representa cada sala da mansão
typedef struct Sala {
    char nome[50];
    struct Sala* esquerda;
    struct Sala* direita;
} Sala;

// Função que cria uma nova sala dinamicamente
Sala* criarSala(char nome[]) {
    Sala* novaSala = (Sala*) malloc(sizeof(Sala));

    strcpy(novaSala->nome, nome);
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;

    return novaSala;
}

// Função que permite explorar as salas da mansão
void explorarSalas(Sala* atual) {

    char escolha;

    while (atual != NULL) {

        printf("\nVocê está em: %s\n", atual->nome);

        // Verifica se chegou em uma sala final (folha)
        if (atual->esquerda == NULL && atual->direita == NULL) {
            printf("Não há mais caminhos. Fim da exploração.\n");
            break;
        }

        printf("Escolha o caminho:\n");
        printf("e - esquerda\n");
        printf("d - direita\n");
        printf("s - sair\n");
        printf("Opção: ");
        scanf(" %c", &escolha);

        if (escolha == 'e') {
            if (atual->esquerda != NULL) {
                atual = atual->esquerda;
            } else {
                printf("Não há caminho à esquerda.\n");
            }
        }
        else if (escolha == 'd') {
            if (atual->direita != NULL) {
                atual = atual->direita;
            } else {
                printf("Não há caminho à direita.\n");
            }
        }
        else if (escolha == 's') {
            printf("Exploração encerrada.\n");
            break;
        }
        else {
            printf("Opção inválida.\n");
        }
    }
}

// Função principal que monta o mapa da mansão
int main() {

    // Criando as salas
    Sala* hall = criarSala("Hall de Entrada");
    Sala* salaEstar = criarSala("Sala de Estar");
    Sala* cozinha = criarSala("Cozinha");
    Sala* biblioteca = criarSala("Biblioteca");
    Sala* jardim = criarSala("Jardim");
    Sala* quarto = criarSala("Quarto Secreto");
    Sala* garagem = criarSala("Garagem");

    // Montando a árvore binária
    hall->esquerda = salaEstar;
    hall->direita = cozinha;

    salaEstar->esquerda = biblioteca;
    salaEstar->direita = jardim;

    cozinha->esquerda = quarto;
    cozinha->direita = garagem;

    // Inicia a exploração
    explorarSalas(hall);

    return 0;
}