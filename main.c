#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "colecao.h"
#include "produto.h"
#include "hash.h"
    
    
int main(){
    Lista *li = NULL;
    int n = -1; 
    int escolha;
    Hash *tabela = hash_cria(101);

    int i = 0;
  
    int codigo;
    void *removido = NULL;
    void *removidoLista = NULL;
    
    void *x = NULL;
    
    if (tabela == NULL) {
    printf("Erro ao criar tabela hash!\n");
    return 1;
}

    li = cria_lista();
    if (li != NULL) {
        printf("Lista criada!\n");
         }
     else{
        printf("Falha ao criar a lista!");
        return 1;
          }

while (n < 0 || n > 100 ){
    printf("Quantos produtos voce deseja cadastrar?: ");
     scanf("%d", &n);
}

    
               

     for (int i= 0; i<n; i++){

         Produto *p1;
                
        p1 = malloc(sizeof(Produto)); 
                    
        if (p1 == NULL) {
             printf("Erro ao alocar produto!\n");
             break;
                }

            printf("Digite o nome do produto: ");
            scanf(" %29[^\n]", p1->nome);


            printf("Digite o codigo do produto: ");
            scanf("%d", &p1->codigo);

            
            printf("Digite o estoque do produto: ");
            scanf("%d", &p1->estoque);

            if (hash_insere(tabela, p1->codigo, p1)) {


               if (insere_lista(li, p1)) {
                 printf("Produto cadastrado com sucesso!\n");
               }
                else {
       
                    void *aux = NULL;
                     hash_remove(tabela, p1->codigo, &aux);
                     free(p1);

                     printf("Erro ao inserir na lista!\n");
    }

}
            else {
   
                 printf("Codigo duplicado ou erro na tabela hash!\n");
                 free(p1);
}

     }
    int f = li->qtd - 1;
    exibe_lista(li);
    ordena_lista(li, i, f, compara_codigo);
    exibe_lista(li);

   


    printf("Digite o codigo do produto ser buscado: ");
    scanf("%d", &codigo);

    if (hash_busca(tabela, codigo, &x)) {

             Produto *p = (Produto *)x;

            printf("Produto: %s\n", p->nome);
             printf("Estoque: %d\n", p->estoque);

}
    else {
    printf("Produto nao encontrado.\n");
}
   printf("Quantidade antes da remocao: %d\n", li->qtd);

printf("Digite o codigo do produto a ser removido: ");
scanf("%d", &codigo);

if (hash_remove(tabela, codigo, &removido)) {

    if (remove_lista(li, &codigo,
                     compara_produto_codigo,
                     &removidoLista)) {

        if (removido == removidoLista) {

            Produto *p = (Produto *)removido;

            printf("Produto removido: %s\n", p->nome);

            libera_produto(p);
            removido = NULL;
            removidoLista = NULL;
        }
    }
    else {
        printf("Erro: produto nao encontrado na lista.\n");

    
        hash_insere(tabela, codigo, removido);
        
    }
}
else {
    printf("Produto nao encontrado.\n");
}

printf("Quantidade depois da remocao: %d\n", li->qtd);
 

    printf("Lista apos tentativa de remocao: \n");
    exibe_lista(li);

    printf("Iniciando remocao de memoria de todos os produtos.\n");
   for (int i = 0; i < li->qtd; i++) {
    libera_produto((Produto *)li->dados[i]);
}
   printf("Memoria de todos os produtos removida.\n");

    hash_libera(&tabela);
     
    printf("Memoria da tabela hash removida.\n");

    libera_lista(&li);
 
    printf("Memoria da lista removida.\n");

    return 0;
}
  