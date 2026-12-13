// PARA LEITURA E ESCRITA EM ARQUIVOS:
// https://linguagemc.com.br/arquivos-em-c-categoria-usando-arquivos/

// Trabalho por: Michele Cristina Otta e Yejin Chung

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int codigo_produto;
    float preco;
    char descricao[20];
} Produto;

typedef struct
{
    int codigo_vendedor;
    char nome[20];
} Vendedor;

typedef struct
{
    int codigo_vendedor;
    int codigo_produto;
    int unidades_vendidas;
} Vendas;

void limpaVetorFloat(float* vetor, int loop)
{
    for(int i = 0; i < loop; i++)
    {
        vetor[i] = 0.0;
    }
}

int main(void)
{

    /** LÊ ARQUIVO VENDEDORES */
    int i = 0, qtd_vendedores = 0;
    FILE* arquivo;
    arquivo = fopen("vendedores.txt", "r");
    if(arquivo == NULL)
    {
        printf("Erro, nao foi possivel abrir o arquivo de vendedores\n");
        return 1; // encerra execução código!
    }

    fscanf(arquivo, "%d", &qtd_vendedores);

    // cria e inicializa vetor de VENDEDORES
    Vendedor lista_vendedores[qtd_vendedores];
    for(i = 0; i < qtd_vendedores; i++)
    {
        strcpy(lista_vendedores[i].nome, "");
        lista_vendedores[i].codigo_vendedor = 0;
    }

    // preenche vetor VENDEDORES
    for(i = 0; i < qtd_vendedores; i++)
    {
        fscanf(arquivo, "%d", &lista_vendedores[i].codigo_vendedor);
        fscanf(arquivo, "%s", lista_vendedores[i].nome);
    }
    fclose(arquivo);


    /** LÊ ARQUIVO PRODUTOS */
    int qtd_produtos = 0;
    arquivo = fopen("produtos.txt", "r");
    if(arquivo == NULL)
    {
        printf("Erro, nao foi possivel abrir o arquivo de produtos\n");
        return 1;
    }

    fscanf(arquivo, "%d", &qtd_produtos);

    // cria e inicializa vetor PRODUTOS
    Produto lista_produtos[qtd_produtos];
    for(i = 0; i < qtd_produtos; i++)
    {
        strcpy(lista_produtos[i].descricao, "");
        lista_produtos[i].preco = 0.0;
        lista_produtos[i].codigo_produto = 0;
    }

    // preenche vetor PRODUTOS
    for(i = 0; i < qtd_produtos; i++)
    {
        fscanf(arquivo, "%d", &lista_produtos[i].codigo_produto);
        fscanf(arquivo, "%f", &lista_produtos[i].preco);
        fscanf(arquivo, "%s", lista_produtos[i].descricao);
    }
    fclose(arquivo);


    /** LÊ ARQUIVO VENDAS */
    int qtd_vendas = 0;
    arquivo = fopen("vendas.txt", "r");
    if(arquivo == NULL)
    {
        printf("Erro, nao foi possivel abrir o arquivo de vendas\n");
        return 1;
    }

    fscanf(arquivo, "%d", &qtd_vendas);

    // cria e inicializa vetor VENDAS
    Vendas lista_vendas[qtd_vendas];
    for(i = 0; i < qtd_vendas; i++)
    {
        lista_vendas[i].codigo_vendedor = 0;
        lista_vendas[i].codigo_produto = 0;
        lista_vendas[i].unidades_vendidas = 0;
    }

    // preenche vetor VENDAS
    for(i = 0; i < qtd_vendas; i++)
    {
        fscanf(arquivo, "%d", &lista_vendas[i].codigo_vendedor);
        fscanf(arquivo, "%d", &lista_vendas[i].codigo_produto);
        fscanf(arquivo, "%d", &lista_vendas[i].unidades_vendidas);
    }
    fclose(arquivo);


    /** CALCULA FATURAMENTO */
    float vendas_total = 0;
    float vendas_produto[qtd_produtos], vendas_vendedor[qtd_vendedores];
    int v = 0, k = 0;

    limpaVetorFloat(vendas_produto, qtd_produtos);
    limpaVetorFloat(vendas_vendedor, qtd_vendedores);

    for(v = 0; v < qtd_vendas; v++){
        for(i = 0; lista_vendas[v].codigo_produto != lista_produtos[i].codigo_produto && i < qtd_produtos; i++) {}
        for(k = 0; lista_vendas[v].codigo_vendedor != lista_vendedores[k].codigo_vendedor && k < qtd_vendedores; k++) {}
        vendas_total += ((float)lista_vendas[v].unidades_vendidas * lista_produtos[i].preco);
        vendas_produto[i] += ((float)lista_vendas[v].unidades_vendidas * lista_produtos[i].preco);
        vendas_vendedor[k] += ((float)lista_vendas[v].unidades_vendidas * lista_produtos[i].preco);
    }


    /** ESCREVE NO ARQUIVO DE SAÍDA OS RESULTADOS */
    arquivo = fopen("output/totais.txt", "w");

    if(arquivo == NULL)
    {
        printf("Erro na abertura do arquivo de saida!");
        return 1;
    }

    // preenche:
    fprintf(arquivo, "Log de Vendas: ");
    for(i = 0; i < qtd_vendas; i++){
        fprintf(arquivo, "\n[%d] %d %d %d", i, lista_vendas[i].codigo_vendedor, lista_vendas[i].codigo_produto, lista_vendas[i].unidades_vendidas);
    }

    fprintf(arquivo, "\n\nCatalogo de Produtos: ");
    for(i = 0; i < qtd_produtos; i++){
        fprintf(arquivo, "\n[%d] %d %.2f %s", i, lista_produtos[i].codigo_produto, lista_produtos[i].preco, lista_produtos[i].descricao);
    }

    fprintf(arquivo, "\n\nLista de Vendedores: ");
    for(i = 0; i < qtd_produtos; i++){
        fprintf(arquivo, "\n[%d] %d %s", i, lista_vendedores[i].codigo_vendedor, lista_vendedores[i].nome);
    }

    fprintf(arquivo, "\n\nTotal geral vendido: R$%.2f", vendas_total);

    fprintf(arquivo, "\n\nTotal de vendas de cada produto: ");
    for(int i = 0; i < qtd_produtos; i++){
        fprintf(arquivo, "\nProduto %d (%s): R$%.2f", lista_produtos[i].codigo_produto, lista_produtos[i].descricao, vendas_produto[i]);
    }

    fprintf(arquivo, "\n\nTotal de vendas de cada vendedor: ");
    for(int i = 0; i < qtd_vendedores; i++){
        fprintf(arquivo, "\nVendedor %d (%s): R$%.2f", lista_vendedores[i].codigo_vendedor, lista_vendedores[i].nome, vendas_vendedor[i]);
    }
    fclose(arquivo);

    return 0;
}
