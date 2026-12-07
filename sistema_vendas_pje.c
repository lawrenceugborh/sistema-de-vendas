#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

//Limite simples pra evitar estourar o vetor
#define MAX_VENDAS 50 

// estrutura principal: representa uma venda feita no sistema
typedef struct {
    char cliente[50];
    char produto[50];
    float preco;
    int quantidade;
    int devolucoes;
    float total;
    int mes;
} Venda;

//Estrutura do relatório anual pra organizar por mês
typedef struct {
    char nome[20];
    float total;
} Mes;


//Calcula o total da venda
float calcularTotal(float preco, int quantidade, int devolucoes)
{
    float total;

    total = preco * quantidade;

    // regra meio “extra” do sistema: se tiver 2 ou mais devoluções,
    if (devolucoes >= 2)
    {
        // adiciona uma taxa fixa (tipo penalidade)
        total += 20.0;
    }

    return total;
}


//Cadastro de venda

// função responsável por preencher uma posição do vetor de vendas
void cadastrarVenda(Venda vendas[], int pos)
{
    int op;

    printf("\n=== CADASTRO DE VENDA ===\n");

    printf("Nome do cliente: ");
    scanf(" %[^\n]", vendas[pos].cliente); //Lê nome com espaço

    //Catálogo fixo só pra simular um sistema real
    printf("\nPRODUTOS DISPONIVEIS\n");
    printf("[1] Mouse Gamer      - R$ 89.90\n");
    printf("[2] Teclado Mecanico - R$ 199.90\n");
    printf("[3] Headset Gamer    - R$ 149.90\n");
    printf("[4] Monitor 240Hz    - R$ 749.90\n");
    printf("[5] Cadeira Gamer    - R$ 899.90\n");

    printf("\nEscolha o produto: ");
    scanf("%d", &op);

    //Aqui converte o código em produto real
    switch(op)
    {
        case 1:
            strcpy(vendas[pos].produto, "Mouse Gamer");
            vendas[pos].preco = 89.90;
            break;

        case 2:
            strcpy(vendas[pos].produto, "Teclado Mecanico");
            vendas[pos].preco = 199.90;
            break;

        case 3:
            strcpy(vendas[pos].produto, "Headset Gamer");
            vendas[pos].preco = 149.90;
            break;

        case 4:
            strcpy(vendas[pos].produto, "Monitor 240Hz");
            vendas[pos].preco = 749.90;
            break;

        case 5:
            strcpy(vendas[pos].produto, "Cadeira Gamer");
            vendas[pos].preco = 899.90;
            break;

        default:
            printf("\nProduto invalido!\n");
            return; //Sai da função se não escolher algo válido
    }

    printf("Quantidade comprada: ");
    scanf("%d", &vendas[pos].quantidade);

    printf("Quantidade de devolucoes: ");
    scanf("%d", &vendas[pos].devolucoes);

    printf("Mes da venda (1-12): ");
    scanf("%d", &vendas[pos].mes);

    //Depois de coletar tudo, calcula o total da venda
    vendas[pos].total =
        calcularTotal(
            vendas[pos].preco,
            vendas[pos].quantidade,
            vendas[pos].devolucoes
        );

    printf("\nVenda cadastrada com sucesso!\n");
    printf("Valor total: R$ %.2f\n", vendas[pos].total);
}


//Relatório diário
//Mostra tudo que foi vendido até o momento e soma o total do “dia”
void relatorioDiario(Venda vendas[], int qtdVendas)
{
    int i;
    float totalDia = 0;

    printf("\n===== RELATORIO DIARIO =====\n");

    //Caso não tenha venda ainda, evita loop inútil
    if(qtdVendas == 0)
    {
        printf("Nenhuma venda cadastrada.\n");
        return;
    }

    //Percorre todas as vendas e imprime
    for(i = 0; i < qtdVendas; i++)
    {
        printf("\nVenda %d\n", i + 1);

        printf("Cliente: %s\n", vendas[i].cliente);
        printf("Produto: %s\n", vendas[i].produto);
        printf("Quantidade: %d\n", vendas[i].quantidade);
        printf("Valor: R$ %.2f\n", vendas[i].total);

        totalDia += vendas[i].total; // acumulador simples
    }

    printf("\nTotal vendido no dia: R$ %.2f\n", totalDia);
}

//Relatório mensal
//Separa vendas por mês e soma tudo em um vetor de 12 posições
void relatorioMensal(Venda vendas[], int qtdVendas)
{
    int i;
    //Cada posição = um mês
    float totalMes[12] = {0}; 

    char nomesMeses[12][20] = {
        "Janeiro","Fevereiro","Marco","Abril","Maio","Junho",
        "Julho","Agosto","Setembro","Outubro","Novembro","Dezembro"
    };

    float totalGeral = 0;

    //Distribui cada venda no mês correspondente
    for(i = 0; i < qtdVendas; i++)
    {
        totalMes[vendas[i].mes - 1] += vendas[i].total;
    }

    printf("\n===== RELATORIO MENSAL =====\n");

    //Imprime todos os meses mesmo que estejam zerados
    for(i = 0; i < 12; i++)
    {
        printf("%-10s : R$ %.2f\n",
               nomesMeses[i],
               totalMes[i]);

        totalGeral += totalMes[i];
    }

    printf("\nTotal consolidado: R$ %.2f\n", totalGeral);
}


//Ordena os meses
// bubble sort simples pra ordenar do maior pro menor
void ordenarMeses(Mes meses[])
{
    int i, j;
    Mes aux;

    for(i = 0; i < 11; i++)
    {
        for(j = 0; j < 11 - i; j++)
        {
            if(meses[j].total < meses[j + 1].total)
            {
                aux = meses[j];
                meses[j] = meses[j + 1];
                meses[j + 1] = aux;
            }
        }
    }
}

//Relatório anual
// aqui junta tudo e mostra ranking dos meses
void relatorioAnual(Venda vendas[], int qtdVendas)
{
    int i;
    float totalAnual = 0;

    //Vetor já inicializado com nomes dos meses
    Mes meses[12] = {
        {"Janeiro",0},{"Fevereiro",0},{"Marco",0},{"Abril",0},
        {"Maio",0},{"Junho",0},{"Julho",0},{"Agosto",0},
        {"Setembro",0},{"Outubro",0},{"Novembro",0},{"Dezembro",0}
    };

    //Soma vendas por mês
    for(i = 0; i < qtdVendas; i++)
    {
        meses[vendas[i].mes - 1].total += vendas[i].total;
        totalAnual += vendas[i].total;
    }
    //Organiza ranking
    ordenarMeses(meses);

    printf("\n===== RELATORIO ANUAL =====\n");

    printf("Total anual: R$ %.2f\n\n", totalAnual);

    printf("Meses em ordem decrescente:\n");

    for(i = 0; i < 12; i++)
    {
        printf("%-10s : R$ %.2f\n",
               meses[i].nome,
               meses[i].total);
    }
}

int main()
{
    setlocale(LC_ALL, "Portuguese");

    Venda vendas[MAX_VENDAS];

    int qtdVendas = 0;
    int opcao;

    //Loop principal do sistema (menu)
    do
    {
        printf("========================\n");
        printf("SISTEMA DE VENDAS GAMER\n");
        printf("========================\n");

        printf("1 - Registrar venda\n");
        printf("2 - Relatorio diario\n");
        printf("3 - Relatorio mensal\n");
        printf("4 - Relatorio anual\n");
        printf("5 - Sair\n");

        printf("\nOpção: ");
        scanf("%d", &opcao);

        switch(opcao)
        {
            case 1:
                //Evita estourar o vetor
                if(qtdVendas < MAX_VENDAS)
                {
                    cadastrarVenda(vendas, qtdVendas);
                    qtdVendas++;
                }
                else
                {
                    printf("\nLimite de 50 vendas atingido!\n");
                }
                break;

            case 2:
                relatorioDiario(vendas, qtdVendas);
                break;

            case 3:
                relatorioMensal(vendas, qtdVendas);
                break;

            case 4:
                relatorioAnual(vendas, qtdVendas);
                break;

            case 5:
                printf("\nEncerrando sistema...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while(opcao != 5);

    return 0;
}