#include <stdio.h>
#include <stdlib.h>
#include "produto.h"
#include "colecao.h"

#include "colecao.h"
#include "produto.h"


void exibe_lista(Lista *li){
        if (li == NULL)
        return;

    if (li->qtd == 0)
        return;
    
       
    
    for(int i=0; i < li->qtd; i++){
       Produto *p = li->dados[i];
       printf("====PRODUTO %d====\n", i+1);
       printf("Nome: %s\n", p->nome);
       printf("Codigo: %d\n", p->codigo);
       printf("Estoque: %d\n", p->estoque);
    }

    
   
}

void libera_produto(Produto *p) {
    free(p);
    
}

int remove_produto(Lista *li, int codigo) {
    void *removido = NULL;

    if (remove_lista(li, &codigo, compara_produto_codigo, &removido)) {
        Produto *p = removido;
        libera_produto(p);
        return 1;
    }

    return 0;
}

int compara_codigo(const void *a, const void *b) {
    const Produto *p1 = a;
    const Produto *p2 = b;

    return (p1->codigo > p2->codigo)
         - (p1->codigo < p2->codigo);
}


int compara_produto_codigo(const void *a, const void *b) {
    const Produto *p1 = a;
    const int *p2 = b;

    return (p1->codigo > *p2)
         - (p1->codigo < *p2);
}

