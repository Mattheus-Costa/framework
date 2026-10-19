#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "colecao.h"
#include "produto.h"
    
    
int main(){
    Lista *li = NULL;
    int n = -1; 
    int escolha;
        
    int i = 0;
  
    int codigo;
    void *removido = NULL;
    
    void *x = NULL;
 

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

            if (!insere_lista(li, p1)) {
                 printf("Erro ao inserir produto!\n");
                free(p1);
        }

     }
    int f = li->qtd - 1;
    exibe_lista(li);
    ordena_lista(li, i, f, compara_codigo);
    exibe_lista(li);

   


    printf("Digite o codigo do produto ser buscado: ");
    scanf("%d", &codigo);

    if (busca_lista(li, &codigo, compara_produto_codigo, &x)){
         Produto *p = (Produto *)x;
        printf("Produto: %s\nEstoque: %d\n", p->nome, p->estoque);
    }

    else{
        printf("Produto nao encontrado.\n");
    }
    
    printf("Quantidade antes da remocao: %d\n", li->qtd);
    printf("Digite o codigo do produto ser removido: ");
    scanf("%d", &codigo);

    if (remove_lista(li, &codigo, compara_produto_codigo, &removido)){
        Produto *p = (Produto *)removido;
        printf("Produto: %s\nEstoque: %d\n", p->nome, p->estoque);
        
    
         printf("Quantidade depois da remocao: %d\n ", li->qtd);
    }

    else{
        printf("Produto nao encontrado.\n");
    }

    libera_produto((Produto *)&removido);
    printf("Memoria do produto removida.\n");

    printf("Lista apos tentativa de remocao: \n");
    exibe_lista(li);

    printf("Iniciando remocao de memoria de todos os produtos.\n");
    for(int i = 0; i < li->qtd; i++){
       libera_produto((Produto *)li->dados[i]);

        
    }
    printf("Memoria de todos os produtos removida.\n");
    libera_lista(&li);
    printf("Memoria da lista removida.\n");

    return 0;
}
  