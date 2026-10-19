#ifndef COLECAO_H
#define COLECAO_H

struct Lista{
    int qtd;
    void *dados [100];
};
typedef struct Lista Lista;

typedef int (*Comparador)(const void *, const void *);
Lista * cria_lista();
void libera_lista(Lista **li);
int insere_lista(Lista *li, void *dado);
int busca_lista_pos(Lista *li, int pos, void **dado);
int busca_lista(Lista *li, const void *chave, Comparador compara, void **dado);
void ordena_lista(Lista *li,int inicio, int fim, Comparador compara);
int remove_lista(Lista *li,const void *chave, Comparador compara, void **dado);

#endif