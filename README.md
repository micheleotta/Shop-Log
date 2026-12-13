# Shop Log

Registro e processamento do log de vendas de uma loja a cada dia. Calcula o valor total geral vendido, valor total vendido por cada produto e valor total vendido por cada vendedor.

## Arquivos

| Arquivo | Descrição | Conteúdo |
|---|---|---|
| `vendas.txt` | log de vendas | `código-do-vendedor`  `código-do-produto`  `unidades-vendidas` |
| `produtos.txt` | catálogo de produtos | `código-do-produto`  `preço-do-produto`  `descrição-do-produto` |
| `vendedores.txt` | lista de vendedores | `código-do-vendedor`  `nome-do-vendedor` |
| `output/totais.txt` | saída gerada | contém todos os dados lidos e os totais calculados (valor total geral, por produto e por vendedor) |

## Para rodar:
**No terminal**
* `gcc main.c -o main`
* `main`