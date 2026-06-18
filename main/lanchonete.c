#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int codigo;
    char nome[50];
    float preco;
    int estoque;
} Produto;

int main() {

    Produto *produtos = NULL;
    Produto temp;

    int qtdProdutos = 0;
    int opcao;
    int totalVendas = 0;
    float faturamento = 0;
    int i;

    FILE *arq = fopen("produtos.dat", "rb");

    if(arq != NULL){

        while(fread(&temp, sizeof(Produto), 1, arq) == 1){

            produtos = realloc(
                produtos,
                (qtdProdutos + 1) * sizeof(Produto)
            );

            produtos[qtdProdutos] = temp;
            qtdProdutos++;
        }

        fclose(arq);
    }

    do {

        printf("\n=== LANCHONETE DO CINEMA ===\n");
        printf("1 - Cadastrar produto\n");
        printf("2 - Listar produtos\n");
        printf("3 - Realizar venda\n");
        printf("4 - Relatorio\n");
        printf("5 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch(opcao){

            case 1:

                produtos = realloc(
                    produtos,
                    (qtdProdutos + 1) * sizeof(Produto)
                );

                printf("Codigo: ");
                scanf("%d",
                      &produtos[qtdProdutos].codigo);

                printf("Nome: ");
                scanf(" %[^\n]",
                      produtos[qtdProdutos].nome);

                printf("Preco: ");
                scanf("%f",
                      &produtos[qtdProdutos].preco);

                printf("Estoque: ");
                scanf("%d",
                      &produtos[qtdProdutos].estoque);

                qtdProdutos++;

                arq = fopen("produtos.dat", "wb");

                fwrite(
                    produtos,
                    sizeof(Produto),
                    qtdProdutos,
                    arq
                );

                fclose(arq);

                break;

            case 2:

                for(i = 0; i < qtdProdutos; i++){

                    printf("\nCodigo: %d",
                           produtos[i].codigo);

                    printf("\nNome: %s",
                           produtos[i].nome);

                    printf("\nPreco: R$ %.2f",
                           produtos[i].preco);

                    printf("\nEstoque: %d\n",
                           produtos[i].estoque);
                }

                break;

            case 3: {

                int codigo;
                int quantidade;
                int encontrou = 0;

                printf("Codigo do produto: ");
                scanf("%d", &codigo);

                for(i = 0; i < qtdProdutos; i++){

                    if(produtos[i].codigo == codigo){

                        encontrou = 1;

                        printf("Quantidade: ");
                        scanf("%d", &quantidade);

                        if(quantidade <=
                           produtos[i].estoque){

                            float total =
                                quantidade *
                                produtos[i].preco;

                            produtos[i].estoque -=
                                quantidade;

                            faturamento += total;
                            totalVendas++;

                            printf(
                                "Total da compra: R$ %.2f\n",
                                total
                            );

                            arq = fopen(
                                "produtos.dat",
                                "wb"
                            );

                            fwrite(
                                produtos,
                                sizeof(Produto),
                                qtdProdutos,
                                arq
                            );

                            fclose(arq);
                        }
                        else{
                            printf(
                                "Estoque insuficiente!\n"
                            );
                        }

                        break;
                    }
                }

                if(!encontrou){
                    printf(
                        "Produto nao encontrado!\n"
                    );
                }

                break;
            }

            case 4:

                printf(
                    "\nTotal de vendas: %d\n",
                    totalVendas
                );

                printf(
                    "Faturamento: R$ %.2f\n",
                    faturamento
                );

                break;

        }

    } while(opcao != 5);

    free(produtos);

    return 0;
}
