#ifndef HASH_H
#define HASH_H

#include <stddef.h>

typedef struct Hash Hash;

Hash *hash_cria(size_t capacidade);
int hash_insere(Hash *tabela, int chave, void *dado);
int hash_busca(const Hash *tabela, int chave, void **dado);
int hash_remove(Hash *tabela, int chave, void **dado);
void hash_libera(Hash **tabela);
size_t hash_tamanho(const Hash *tabela);

#endif
