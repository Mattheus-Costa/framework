#ifndef PRODUTO_H
#define PRODUTO_H

#include "colecao.h"

typedef struct{
    int codigo;
    char nome [30];
    int  estoque;   
}Produto;

void exibe_lista(Lista *li);
void libera_produto(Produto *p);
int remove_produto(Lista *li, int codigo);
int compara_codigo(const void *a, const void *b);
int compara_produto_codigo(const void *a, const void *b);


#endif