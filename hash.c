#include <stdlib.h>
#include "hash.h"

typedef struct HashNo {
    int chave;
    void *dado;
    struct HashNo *proximo;
} HashNo;

struct Hash {
    size_t capacidade;
    size_t quantidade;
    HashNo **baldes;
};

static size_t calcula_indice(const Hash *tabela, int chave)
{
    long long resto = (long long)chave % (long long)tabela->capacidade;
    if (resto < 0)
        resto += (long long)tabela->capacidade;
    return (size_t)resto;
}

Hash *hash_cria(size_t capacidade)
{
    Hash *tabela;

    if (capacidade == 0)
        return NULL;

    tabela = malloc(sizeof(Hash));
    if (tabela == NULL)
        return NULL;

    tabela->baldes = calloc(capacidade, sizeof(HashNo *));
    if (tabela->baldes == NULL) {
        free(tabela);
        return NULL;
    }

    tabela->capacidade = capacidade;
    tabela->quantidade = 0;
    return tabela;
}

int hash_insere(Hash *tabela, int chave, void *dado)
{
    size_t indice;
    HashNo *atual;
    HashNo *novo;

    if (tabela == NULL || dado == NULL)
        return 0;

    indice = calcula_indice(tabela, chave);

    /* Nao permite chaves duplicadas. */
    for (atual = tabela->baldes[indice]; atual != NULL; atual = atual->proximo) {
        if (atual->chave == chave)
            return 0;
    }

    novo = malloc(sizeof(HashNo));
    if (novo == NULL)
        return 0;

    novo->chave = chave;
    novo->dado = dado;
    novo->proximo = tabela->baldes[indice];
    tabela->baldes[indice] = novo;
    tabela->quantidade++;
    return 1;
}

int hash_busca(const Hash *tabela, int chave, void **dado)
{
    size_t indice;
    HashNo *atual;

    if (tabela == NULL || dado == NULL)
        return 0;

    indice = calcula_indice(tabela, chave);
    for (atual = tabela->baldes[indice]; atual != NULL; atual = atual->proximo) {
        if (atual->chave == chave) {
            *dado = atual->dado;
            return 1;
        }
    }
    return 0;
}

int hash_remove(Hash *tabela, int chave, void **dado)
{
    size_t indice;
    HashNo *atual;
    HashNo *anterior = NULL;

    if (tabela == NULL || dado == NULL)
        return 0;

    indice = calcula_indice(tabela, chave);
    atual = tabela->baldes[indice];

    while (atual != NULL) {
        if (atual->chave == chave) {
            if (anterior == NULL)
                tabela->baldes[indice] = atual->proximo;
            else
                anterior->proximo = atual->proximo;

            *dado = atual->dado;
            free(atual);
            tabela->quantidade--;
            return 1;
        }
        anterior = atual;
        atual = atual->proximo;
    }
    return 0;
}

void hash_libera(Hash **tabela)
{
    size_t i;

    if (tabela == NULL || *tabela == NULL)
        return;

    for (i = 0; i < (*tabela)->capacidade; i++) {
        HashNo *atual = (*tabela)->baldes[i];
        while (atual != NULL) {
            HashNo *proximo = atual->proximo;
            free(atual);
            atual = proximo;
        }
    }

    free((*tabela)->baldes);
    free(*tabela);
    *tabela = NULL;
}

size_t hash_tamanho(const Hash *tabela)
{
    return tabela == NULL ? 0 : tabela->quantidade;
}
