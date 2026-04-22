#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STRMAX 50

typedef struct ARV {
    int mat;
    char nome[STRMAX + 1];
    char endereco[STRMAX * 10];
    char cpf[20];
    int bal;
    struct ARV *e;
    struct ARV *d;
} AVL;

int imp(AVL *no)
{
    if (no == NULL)
        return (0);
    printf("Matricula: %-10d Nome: %-20s End: %-20s Cpf: %s FB:%d\n",
           no->mat, no->nome, no->endereco, no->cpf, no->bal);
}

int limpa(char *s)
{
    while (*s++) {
        if (*s == '\n')
            *s = 0;
    }
}


int altura(AVL *no) {
    if (no == NULL) return -1;

    int he = altura(no->e);
    int hd = altura(no->d);

    return (he > hd ? he : hd) + 1;
}

int calculaFB(AVL *no) {
    if (no == NULL) return 0;
    return altura(no->e) - altura(no->d);
}

void atualizaFB(AVL *no) {
    if (no != NULL) {
        no->bal = calculaFB(no);
        atualizaFB(no->e);
        atualizaFB(no->d);
    }
}


AVL* inserir(AVL *raiz, AVL *novo) {
    if (raiz == NULL)
        return novo;

    if (strcmp(novo->nome, raiz->nome) < 0)
        raiz->e = inserir(raiz->e, novo);
    else
        raiz->d = inserir(raiz->d, novo);

    return raiz;
}


AVL* buscaNome(AVL *raiz, char *nome) {
    if (raiz == NULL) return NULL;

    int cmp = strcmp(nome, raiz->nome);

    if (cmp == 0) return raiz;
    if (cmp < 0) return buscaNome(raiz->e, nome);
    return buscaNome(raiz->d, nome);
}

AVL* buscaMatricula(AVL *raiz, int mat) {
    if (raiz == NULL) return NULL;

    if (raiz->mat == mat) return raiz;

    AVL *res = buscaMatricula(raiz->e, mat);
    if (res) return res;

    return buscaMatricula(raiz->d, mat);
}


void emOrdem(AVL *raiz) {
    if (raiz) {
        emOrdem(raiz->e);
        imp(raiz);
        emOrdem(raiz->d);
    }
}

void preOrdem(AVL *raiz) {
    if (raiz) {
        imp(raiz);
        preOrdem(raiz->e);
        preOrdem(raiz->d);
    }
}

void posOrdem(AVL *raiz) {
    if (raiz) {
        posOrdem(raiz->e);
        posOrdem(raiz->d);
        imp(raiz);
    }
}


void removerTudo(AVL *raiz) {
    if (raiz) {
        removerTudo(raiz->e);
        removerTudo(raiz->d);
        free(raiz);
    }
}


int main(int argc, char *argv[])
{
    FILE *arq = NULL;
    AVL *novo;
    AVL *raiz = NULL;
    char buf[1000];

    if (argc > 1) {
        arq = fopen(argv[1], "r");
        if (!arq)
            return (1);

        while (!feof(arq)) {
            fgets(buf, 1000, arq);
            if (feof(arq))
                break;

            novo = malloc(sizeof(AVL));
            if (!novo)
                return (2);

            novo->mat = atoi(buf);
            fgets(novo->nome, STRMAX, arq);
            limpa(novo->nome);
            fgets(novo->endereco, STRMAX * 10, arq);
            limpa(novo->endereco);
            fgets(novo->cpf, 20, arq);
            limpa(novo->cpf);

            novo->e = NULL;
            novo->d = NULL;
            novo->bal = 0;
            raiz = inserir(raiz, novo);
        }

        fclose(arq);
    }

    atualizaFB(raiz);

    printf("\n--- EM ORDEM ---\n");
    emOrdem(raiz);

    printf("\n--- PRE ORDEM ---\n");
    preOrdem(raiz);

    printf("\n--- POS ORDEM ---\n");
    posOrdem(raiz);

    printf("\n--- BUSCA POR NOME ---\n");
    AVL *b1 = buscaNome(raiz, "Beltrano da silava");
    if (b1) imp(b1);
    else printf("Nao encontrado\n");

    printf("\n--- BUSCA POR MATRICULA ---\n");
    AVL *b2 = buscaMatricula(raiz, 2345);
    if (b2) imp(b2);
    else printf("Nao encontrado\n");

    removerTudo(raiz);

    return 0;
}