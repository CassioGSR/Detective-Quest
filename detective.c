#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 10  // Tamanho da tabela hash
#define MAX_PISTA 100
#define MAX_SUSPEITO 50

// ----------------------------
// Struct da sala da mansão
// ----------------------------
typedef struct Sala {
    char nome[50];           // Nome do cômodo
    char pista[MAX_PISTA];    // Pista associada ao cômodo
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

// ----------------------------
// Nó da árvore BST de pistas
// ----------------------------
typedef struct PistaNode {
    char pista[MAX_PISTA];
    struct PistaNode *esquerda;
    struct PistaNode *direita;
} PistaNode;

// ----------------------------
// Tabela hash para pistas → suspeitos
// ----------------------------
typedef struct HashNode {
    char pista[MAX_PISTA];
    char suspeito[MAX_SUSPEITO];
    struct HashNode* proximo;
} HashNode;

// ----------------------------
// Função de hash simples (soma de caracteres mod HASH_SIZE)
// ----------------------------
int hash(char *pista) {
    int soma = 0;
    for(int i=0; pista[i]; i++)
        soma += pista[i];
    return soma % HASH_SIZE;
}

// ----------------------------
// Função que cria uma sala
// ----------------------------
Sala* criarSala(const char* nome, const char* pista) {
    Sala* nova = (Sala*) malloc(sizeof(Sala));
    strcpy(nova->nome, nome);
    strcpy(nova->pista, pista);
    nova->esquerda = nova->direita = NULL;
    return nova;
}

// ----------------------------
// Insere pista na BST
// ----------------------------
PistaNode* inserirPista(PistaNode* raiz, const char* pista) {
    if(raiz == NULL) {
        PistaNode* novo = (PistaNode*) malloc(sizeof(PistaNode));
        strcpy(novo->pista, pista);
        novo->esquerda = novo->direita = NULL;
        return novo;
    }

    if(strcmp(pista, raiz->pista) < 0)
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    else if(strcmp(pista, raiz->pista) > 0)
        raiz->direita = inserirPista(raiz->direita, pista);

    return raiz;
}

// ----------------------------
// Exibe BST de pistas em ordem
// ----------------------------
void exibirPistas(PistaNode* raiz) {
    if(raiz == NULL) return;
    exibirPistas(raiz->esquerda);
    printf("- %s\n", raiz->pista);
    exibirPistas(raiz->direita);
}

// ----------------------------
// Insere associação pista → suspeito na hash
// ----------------------------
void inserirNaHash(HashNode* tabela[], const char* pista, const char* suspeito) {
    int indice = hash((char*)pista);
    HashNode* novo = (HashNode*) malloc(sizeof(HashNode));
    strcpy(novo->pista, pista);
    strcpy(novo->suspeito, suspeito);
    novo->proximo = tabela[indice];
    tabela[indice] = novo;
}

// ----------------------------
// Consulta suspeito pela pista
// ----------------------------
char* encontrarSuspeito(HashNode* tabela[], const char* pista) {
    int indice = hash((char*)pista);
    HashNode* atual = tabela[indice];
    while(atual != NULL) {
        if(strcmp(atual->pista, pista) == 0)
            return atual->suspeito;
        atual = atual->proximo;
    }
    return NULL;
}

// ----------------------------
// Exploração interativa das salas
// ----------------------------
void explorarSalas(Sala* sala, PistaNode** arvorePistas, HashNode* tabela[]) {
    if(sala == NULL) return;

    printf("\nVocê está na sala: %s\n", sala->nome);

    if(strlen(sala->pista) > 0) {
        printf("Você encontrou uma pista: %s\n", sala->pista);
        *arvorePistas = inserirPista(*arvorePistas, sala->pista);
    }

    char escolha;
    do {
        printf("Escolha o caminho: (e) Esquerda, (d) Direita, (s) Sair: ");
        scanf(" %c", &escolha);

        if(escolha == 'e') {
            if(sala->esquerda != NULL)
                explorarSalas(sala->esquerda, arvorePistas, tabela);
            else
                printf("Não há sala à esquerda!\n");
            break;
        } else if(escolha == 'd') {
            if(sala->direita != NULL)
                explorarSalas(sala->direita, arvorePistas, tabela);
            else
                printf("Não há sala à direita!\n");
            break;
        } else if(escolha == 's') {
            printf("Saindo da exploração.\n");
            break;
        } else {
            printf("Opção inválida! Tente novamente.\n");
        }
    } while(1);
}

// ----------------------------
// Contar quantas pistas apontam para um suspeito
// ----------------------------
int contarPistasPorSuspeito(PistaNode* raiz, HashNode* tabela[], const char* suspeito) {
    if(raiz == NULL) return 0;

    int cont = 0;
    if(strcmp(encontrarSuspeito(tabela, raiz->pista), suspeito) == 0)
        cont = 1;

    return cont + contarPistasPorSuspeito(raiz->esquerda, tabela, suspeito)
                + contarPistasPorSuspeito(raiz->direita, tabela, suspeito);
}

// ----------------------------
// Função de julgamento final
// ----------------------------
void verificarSuspeitoFinal(PistaNode* arvorePistas, HashNode* tabela[]) {
    char suspeito[MAX_SUSPEITO];
    printf("\nDigite o nome do suspeito que deseja acusar: ");
    scanf(" %49[^\n]", suspeito);

    int contagem = contarPistasPorSuspeito(arvorePistas, tabela, suspeito);

    if(contagem >= 2) {
        printf("Você possui %d pistas que comprovam a culpa de %s!\n", contagem, suspeito);
        printf("Parabéns! Você solucionou o caso!\n");
    } else {
        printf("Apenas %d pistas apontam para %s. Investigue mais!\n", contagem, suspeito);
    }
}

// ----------------------------
// Função principal
// ----------------------------
int main() {
    // Criação do mapa da mansão
    Sala* hall = criarSala("Hall de Entrada", "Pegada suspeita perto da porta");
    Sala* salaEstar = criarSala("Sala de Estar", "Vidro quebrado no canto");
    Sala* cozinha = criarSala("Cozinha", "Faca faltando na gaveta");
    Sala* biblioteca = criarSala("Biblioteca", "Livro fora do lugar");
    Sala* jardim = criarSala("Jardim", "Pegada molhada");
    Sala* quarto = criarSala("Quarto", "Cartão de acesso encontrado");
    Sala* adega = criarSala("Adega", "Cheiro de vinho derramado");

    // Montagem da árvore de salas
    hall->esquerda = salaEstar;
    hall->direita = cozinha;
    salaEstar->esquerda = biblioteca;
    salaEstar->direita = jardim;
    cozinha->esquerda = quarto;
    cozinha->direita = adega;

    // Inicializa árvore de pistas e tabela hash
    PistaNode* arvorePistas = NULL;
    HashNode* tabela[HASH_SIZE] = {NULL};

    // Associa pistas a suspeitos
    inserirNaHash(tabela, "Pegada suspeita perto da porta", "Alice");
    inserirNaHash(tabela, "Vidro quebrado no canto", "Bob");
    inserirNaHash(tabela, "Faca faltando na gaveta", "Charlie");
    inserirNaHash(tabela, "Livro fora do lugar", "Alice");
    inserirNaHash(tabela, "Pegada molhada", "Bob");
    inserirNaHash(tabela, "Cartão de acesso encontrado", "Charlie");
    inserirNaHash(tabela, "Cheiro de vinho derramado", "Alice");

    // Início do jogo
    printf("Bem-vindo ao Detective Quest - Versão Master!\n");
    printf("Explore a mansão, colete pistas e descubra o culpado.\n");

    explorarSalas(hall, &arvorePistas, tabela);

    printf("\n--- Pistas coletadas ---\n");
    exibirPistas(arvorePistas);

    // Julgamento final
    verificarSuspeitoFinal(arvorePistas, tabela);

    // Libera memória das salas
    free(hall); free(salaEstar); free(cozinha);
    free(biblioteca); free(jardim); free(quarto); free(adega);

    printf("\nFim do jogo.\n");
    return 0;
}
