#include <stdio.h>
#include <stdlib.h>
#include "colecao.h"


typedef int (*Comparador)(const void *, const void *);

Lista* cria_lista(){ 
    Lista *li;
    li = malloc(sizeof(Lista));
    if (li != NULL)
        li->qtd = 0;
    return li;

}

void libera_lista(Lista **li){
   if (li == NULL)
        return;



    free(*li);
    *li = NULL;
}

int insere_lista(Lista *li, void *dado){
    if (li == NULL)
        return 0;

    if (li->qtd == 100)
        return 0;
    
    li->dados[li->qtd] = dado;
    li->qtd++;
    return 1;
}

int busca_lista(Lista *li, const void *chave,
                Comparador compara, void **dado) {
    if (li == NULL || chave == NULL ||
        compara == NULL || dado == NULL) {
        return 0;
    }

    for (int i = 0; i < li->qtd; i++) {
        if (compara(li->dados[i], chave) == 0) {
            *dado = li->dados[i];
            return 1;
        }
    }

    return 0;
}

int busca_lista_pos (Lista *li, int pos, void **dado){
     if (li == NULL || pos <= 0 || pos > li->qtd)
        return 0;

    *dado = li->dados[pos-1];
    return 1;
}



int remove_lista(Lista *li,const void *chave, Comparador compara, void **dado)
{

    if (li == NULL || chave == NULL ||
    compara == NULL || dado == NULL)
         return 0;

    int i = 0;
    
    for (int i = 0; i < li->qtd; i++) {
        if (compara(li->dados[i], chave) == 0) {
            *dado = li->dados[i];
             
            for (int j = i; j < li->qtd - 1; j++) {
                li->dados[j] = li->dados[j + 1];
            }

            li->qtd--;
            li->dados[li->qtd] = NULL;
            return 1;
        }

   

}
     return 0;
}


void ordena_lista(Lista *li, int inicio, int fim, Comparador compara){

    if (li == NULL || li->qtd < 2)
        return;

if (inicio < 0 || fim >= li->qtd || inicio >= fim){
    return;
}
    int i = inicio;
    int j = fim;
    void *pivo = li->dados[inicio + (fim - inicio) / 2];
    void*temp;

    while (i <= j) {
        while (compara(li->dados[i], pivo) < 0) {
            i++;
        }

        while (compara(li->dados[j], pivo) > 0) {
            j--;
        }

        if (i <= j) {
            temp = li->dados[i];
            li->dados[i] = li->dados[j];
            li->dados[j] = temp;

            i++; 
            j--;
        }
    }

    if (inicio < j) {
        ordena_lista(li, inicio, j,  compara);
    }

    if (i < fim) {
        ordena_lista(li, i, fim, compara);
    }
}