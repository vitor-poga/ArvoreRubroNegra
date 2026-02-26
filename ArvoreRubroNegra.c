#include <stdio.h>
#include <stdlib.h>

typedef enum { VERMELHO, PRETO } Cor;

typedef struct No {
    int valor;
    Cor cor;
    struct No *esquerda, *direita, *pai;
} No;

typedef struct {
    No *raiz;
    No *NIL;
} ArvoreRubroNegra;


ArvoreRubroNegra* criar_arvore() {
    ArvoreRubroNegra *arvore = (ArvoreRubroNegra*)malloc(sizeof(ArvoreRubroNegra));
    
    arvore->NIL = (No*)malloc(sizeof(No));
    arvore->NIL->valor = 0; 
    arvore->NIL->cor = PRETO; // folha sempre preta
    arvore->NIL->esquerda = arvore->NIL;
    arvore->NIL->direita = arvore->NIL;
    arvore->NIL->pai = NULL;
    
    arvore->raiz = arvore->NIL;
    return arvore;
}

No* criar_no(ArvoreRubroNegra *arvore, int valor) {
    No *novo_no = (No*)malloc(sizeof(No));
    novo_no->valor = valor;
    novo_no->cor = VERMELHO; 
    novo_no->esquerda = arvore->NIL;
    novo_no->direita = arvore->NIL;
    novo_no->pai = NULL;
    return novo_no;
}

void rotacionar_esquerda(ArvoreRubroNegra *arvore, No *x) {
    No *y = x->direita;
    x->direita = y->esquerda;
    
    if (y->esquerda != arvore->NIL) y->esquerda->pai = x;
    
    y->pai = x->pai;
    if (x->pai == NULL) arvore->raiz = y;
    else if (x == x->pai->esquerda) x->pai->esquerda = y;
    else x->pai->direita = y;
    
    y->esquerda = x;
    x->pai = y;
}

void rotacionar_direita(ArvoreRubroNegra *arvore, No *x) {
    No *y = x->esquerda;
    x->esquerda = y->direita;
    
    if (y->direita != arvore->NIL) y->direita->pai = x;
    
    y->pai = x->pai;
    if (x->pai == NULL) arvore->raiz = y;
    else if (x == x->pai->direita) x->pai->direita = y;
    else x->pai->esquerda = y;
    
    y->direita = x;
    x->pai = y;
}

void balancear_insercao(ArvoreRubroNegra *arvore, No *k) {
    while (k != arvore->raiz && k->pai->cor == VERMELHO) {
        if (k->pai == k->pai->pai->esquerda) {
            No *tio = k->pai->pai->direita;

            if (tio->cor == VERMELHO) { // Caso 1: Tio é vermelho
                k->pai->cor = PRETO;
                tio->cor = PRETO;
                k->pai->pai->cor = VERMELHO;
                k = k->pai->pai;
            } else {
                if (k == k->pai->direita) { // Caso 2: Joelho (Rotação dupla necessária)
                    k = k->pai;
                    rotacionar_esquerda(arvore, k);
                }
                // Caso 3: Reta
                k->pai->cor = PRETO;
                k->pai->pai->cor = VERMELHO;
                rotacionar_direita(arvore, k->pai->pai);
            }
        } else { // O lado espelhado
            No *tio = k->pai->pai->esquerda;

            if (tio->cor == VERMELHO) {
                k->pai->cor = PRETO;
                tio->cor = PRETO;
                k->pai->pai->cor = VERMELHO;
                k = k->pai->pai;
            } else {
                if (k == k->pai->esquerda) {
                    k = k->pai;
                    rotacionar_direita(arvore, k);
                }
                k->pai->cor = PRETO;
                k->pai->pai->cor = VERMELHO;
                rotacionar_esquerda(arvore, k->pai->pai);
            }
        }
    }
    arvore->raiz->cor = PRETO; //raiz sempre preta
}

void inserir(ArvoreRubroNegra *arvore, int valor) {
    No *novo_no = criar_no(arvore, valor);
    No *pai = NULL;
    No *atual = arvore->raiz;

    while (atual != arvore->NIL) {
        pai = atual;
        if (valor == atual->valor) {
            printf("Valor %d ja existe\n", valor);
            free(novo_no);
            return;
        }
        if (novo_no->valor < atual->valor) atual = atual->esquerda;
        else atual = atual->direita;
    }

    novo_no->pai = pai;
    if (pai == NULL) arvore->raiz = novo_no;
    else if (novo_no->valor < pai->valor) pai->esquerda = novo_no;
    else pai->direita = novo_no;

    if (novo_no->pai == NULL) { novo_no->cor = PRETO; return; }
    if (novo_no->pai->pai == NULL) return;

    balancear_insercao(arvore, novo_no);
    printf("Valor %d inserido\n", valor);
}

No* buscar(ArvoreRubroNegra *arvore, int valor) {
    No *atual = arvore->raiz;
    while (atual != arvore->NIL && atual->valor != valor) {
        if (valor < atual->valor) atual = atual->esquerda;
        else atual = atual->direita;
    }
    return atual;
}

No* minimo_da_arvore(ArvoreRubroNegra *arvore, No *no) {
    while (no->esquerda != arvore->NIL) no = no->esquerda;
    return no;
}

void transplantar(ArvoreRubroNegra *arvore, No *no_saindo, No *no_substituto) {
    if (no_saindo->pai == NULL) arvore->raiz = no_substituto;
    else if (no_saindo == no_saindo->pai->esquerda) no_saindo->pai->esquerda = no_substituto;
    else no_saindo->pai->direita = no_substituto;
    
    no_substituto->pai = no_saindo->pai; 
}

void balancear_remocao(ArvoreRubroNegra *arvore, No *x) {
    while (x != arvore->raiz && x->cor == PRETO) {
        if (x == x->pai->esquerda) {
            No *irmao = x->pai->direita;
            if (irmao->cor == VERMELHO) { //caso irmao vermelho
                irmao->cor = PRETO;
                x->pai->cor = VERMELHO;
                rotacionar_esquerda(arvore, x->pai);
                irmao = x->pai->direita;
            }
            if (irmao->esquerda->cor == PRETO && irmao->direita->cor == PRETO) { //caso irmao preto e 2 sobrinhos pretos
                irmao->cor = VERMELHO;
                x = x->pai;
            } else {
                if (irmao->direita->cor == PRETO) { //caso irmao preto, sobrinho da esquerda é vermelho e o da direita é preto
                    irmao->esquerda->cor = PRETO;
                    irmao->cor = VERMELHO;
                    rotacionar_direita(arvore, irmao);
                    irmao = x->pai->direita;
                }
                irmao->cor = x->pai->cor; //caso irmao preto, sobrinho da direita é vermelho
                x->pai->cor = PRETO;
                irmao->direita->cor = PRETO;
                rotacionar_esquerda(arvore, x->pai);
                x = arvore->raiz;
            }
        } else { 
            No *irmao = x->pai->esquerda;
            if (irmao->cor == VERMELHO) {
                irmao->cor = PRETO;
                x->pai->cor = VERMELHO;
                rotacionar_direita(arvore, x->pai);
                irmao = x->pai->esquerda;
            }
            if (irmao->direita->cor == PRETO && irmao->esquerda->cor == PRETO) {
                irmao->cor = VERMELHO;
                x = x->pai;
            } else {
                if (irmao->esquerda->cor == PRETO) {
                    irmao->direita->cor = PRETO;
                    irmao->cor = VERMELHO;
                    rotacionar_esquerda(arvore, irmao);
                    irmao = x->pai->esquerda;
                }
                irmao->cor = x->pai->cor;
                x->pai->cor = PRETO;
                irmao->esquerda->cor = PRETO;
                rotacionar_direita(arvore, x->pai);
                x = arvore->raiz;
            }
        }
    }
    x->cor = PRETO;
}

void remover(ArvoreRubroNegra *arvore, int valor) {
    No *alvo = buscar(arvore, valor);
    if (alvo == arvore->NIL) {
        printf("Valor %d nao encontrado\n", valor);
        return;
    }

    No *y = alvo;
    No *x;
    Cor cor_original_de_y = y->cor;

    if (alvo->esquerda == arvore->NIL) {
        x = alvo->direita;
        transplantar(arvore, alvo, alvo->direita);
    } else if (alvo->direita == arvore->NIL) {
        x = alvo->esquerda;
        transplantar(arvore, alvo, alvo->esquerda);
    } else {
        y = minimo_da_arvore(arvore, alvo->direita);
        cor_original_de_y = y->cor;
        x = y->direita;
        
        if (y->pai == alvo) {
            x->pai = y;
        } else {
            transplantar(arvore, y, y->direita);
            y->direita = alvo->direita;
            y->direita->pai = y;
        }
        transplantar(arvore, alvo, y);
        y->esquerda = alvo->esquerda;
        y->esquerda->pai = y;
        y->cor = alvo->cor;
    }

    free(alvo);

    if (cor_original_de_y == PRETO) {
        balancear_remocao(arvore, x);
    }
    printf("Valor %d removido\n", valor);
}

void imprimir_cor(Cor c) {
    printf("%s", c == VERMELHO ? "V" : "P"); 
}

void pre_ordem(ArvoreRubroNegra *arvore, No *no) {
    if (no != arvore->NIL) {
        printf("%d(", no->valor); imprimir_cor(no->cor); printf(") ");
        pre_ordem(arvore, no->esquerda);
        pre_ordem(arvore, no->direita);
    }
}

void em_ordem(ArvoreRubroNegra *arvore, No *no) {
    if (no != arvore->NIL) {
        em_ordem(arvore, no->esquerda);
        printf("%d(", no->valor); imprimir_cor(no->cor); printf(") ");
        em_ordem(arvore, no->direita);
    }
}

void pos_ordem(ArvoreRubroNegra *arvore, No *no) {
    if (no != arvore->NIL) {
        pos_ordem(arvore, no->esquerda);
        pos_ordem(arvore, no->direita);
        printf("%d(", no->valor); imprimir_cor(no->cor); printf(") ");
    }
}


int main() {
    ArvoreRubroNegra *arvore = criar_arvore();
    int opcao, valor;

    do {
        printf("\n=== ARVORE RUBRO NEGRA===\n");
        printf("1. Inserir\n2. Buscar\n3. Remover\n");
        printf("4. Pre-Ordem\n5. Em Ordem\n6. Pos-Ordem\n0. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("Digite o valor para inserir: "); scanf("%d", &valor);
                inserir(arvore, valor); break;
            case 2:
                printf("Digite o valor para buscar: "); scanf("%d", &valor);
                No *res = buscar(arvore, valor);
                if (res != arvore->NIL) printf("Encontrado: %d (%s)\n", res->valor, res->cor == VERMELHO ? "V" : "P");
                else printf("Valor nao encontrado\n");
                break;
            case 3:
                printf("Remover qual valor? "); scanf("%d", &valor);
                remover(arvore, valor); break;
            case 4: printf("Pre-Ordem: "); pre_ordem(arvore, arvore->raiz); printf("\n"); break;
            case 5: printf("Em Ordem: "); em_ordem(arvore, arvore->raiz); printf("\n"); break;
            case 6: printf("Pos-Ordem: "); pos_ordem(arvore, arvore->raiz); printf("\n"); break;
            case 0: printf("Encerrando\n"); break;
            default: printf("Opcao invalida\n");
        }
    } while (opcao != 0);

    return 0;
}