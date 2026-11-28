#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_FATURAS 100
#define TAM_STR 256

typedef struct {
    char tipo[TAM_STR];
    char detalhes[512];
    double total;
} Fatura;

char *lerLinha(char *buffer, size_t tamanho) {
    if (fgets(buffer, (int)tamanho, stdin) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';
        return buffer;
    }
    buffer[0] = '\0';
    return NULL;
}

int lerInteiro(const char *mensagem) {
    char entrada[64];
    char *fim;
    long valor;

    while (1) {
        printf("%s", mensagem);
        if (lerLinha(entrada, sizeof(entrada)) == NULL) {
            continue;
        }

        valor = strtol(entrada, &fim, 10);

        if (fim != entrada && *fim == '\0') {
            return (int)valor;
        }

        printf("Entrada invalida! Digite apenas um numero inteiro.\n");
    }
}

double lerReal(const char *mensagem) {
    char entrada[64];
    char *fim;
    double valor;

    while (1) {
        printf("%s", mensagem);
        if (lerLinha(entrada, sizeof(entrada)) == NULL) {
            continue;
        }

        valor = strtod(entrada, &fim);

        if (fim != entrada && *fim == '\0') {
            return valor;
        }

        printf("Entrada invalida! Digite um valor numerico valido (ex: 3.50).\n");
    }
}

char lerResposta(const char *mensagem) {
    char resposta[TAM_STR];

    while (1) {
        printf("%s", mensagem);
        lerLinha(resposta, sizeof(resposta));

        if (strlen(resposta) == 1 &&
            (resposta[0] == 's' || resposta[0] == 'S' ||
             resposta[0] == 'n' || resposta[0] == 'N')) {
            return (char)toupper((unsigned char)resposta[0]);
        }

        printf("Resposta invalida! Digite apenas S ou N: ");
    }
}

void limparTela(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pausar(void) {
    char enter[TAM_STR];
    printf("\nPrima ENTER para voltar ao menu...");
    lerLinha(enter, sizeof(enter));
}

int main(void) {
    int opcao = -1;
    int qtBilhetes = 0, qtMenor = 0, qtPipocas = 0, qtBebida = 0;
    int totalBilhetes = 0, totalPipocas = 0, totalBebidas = 0;
    int opcaoGestor, opcaoFilme, opcaoPreco, filmeOpcao;

    double precoBilhete = 5.0;
    double precoBilheteMenor = 3.0;
    double totalApagar = 0.0;
    double totalComidaTemp = 0.0;
    double totalComida = 0.0;
    double precoPipocas = 1.0;
    double precoBebida = 2.0;
    double totalVendas = 0.0;
    double totalApagarTemp = 0.0;

    char nomeFilme[TAM_STR] = "";
    char resposta;

    char filme1[TAM_STR] = "Duna: Parte 2";
    char filme2[TAM_STR] = "Divertida-Mente 2";
    char filme3[TAM_STR] = "Gladiador 2";

    Fatura faturas[MAX_FATURAS];
    int numFatura = 0;

    while (opcao != 0) {
        limparTela();

        printf("==========================\n");
        printf("   Bilheteira de cinema   \n");
        printf("==========================\n");
        printf("=================================\n");
        printf("1 - Comprar Bilhete\n");
        printf("2 - Comprar Pipocas e Bebidas\n");
        printf("3 - Ver Total do Caixa\n");
        printf("4 - Gestor: Alterar Cartaz e precos\n");
        printf("5 - Consultar Historico de Faturas\n");
        printf("0 - Sair\n");
        printf("=================================\n");

        opcao = lerInteiro("Escolha uma opcao: ");

        /* Comprar bilhete */
        if (opcao == 1) {
            limparTela();
            qtMenor = 0;

            printf("--- COMPRA DE BILHETES ---\n");
            printf("1 - %s\n", filme1);
            printf("2 - %s\n", filme2);
            printf("3 - %s\n", filme3);

            filmeOpcao = lerInteiro("Escolha o filme: ");

            while (filmeOpcao < 1 || filmeOpcao > 3) {
                printf("Opcao invalida!\n");
                filmeOpcao = lerInteiro("Escolha o filme (1, 2 ou 3): ");
            }

            if (filmeOpcao == 1)
                strcpy(nomeFilme, filme1);
            else if (filmeOpcao == 2)
                strcpy(nomeFilme, filme2);
            else
                strcpy(nomeFilme, filme3);

            qtBilhetes = lerInteiro("Quantos bilhetes quer? \n");
            while (qtBilhetes <= 0) {
                qtBilhetes = lerInteiro(
                    "Quantidade invalida! Digite pelo menos 1 bilhete: \n");
            }

            resposta = lerResposta("Alguem tem menos de 18 anos? S/N\n");

            if (resposta == 'S') {
                qtMenor = lerInteiro("Quantos?\n");

                while (qtMenor > qtBilhetes || qtMenor <= 0) {
                    printf("Quantidade invalida! Deve ser entre 1 e %d.\n",
                           qtBilhetes);
                    qtMenor = lerInteiro("Quantos menores sao?\n");
                }
            }

            totalApagarTemp =
                qtMenor * precoBilheteMenor +
                (qtBilhetes - qtMenor) * precoBilhete;

            printf("Sao %d bilhetes para o filme %s pelo preco de %.2f Euros\n",
                   qtBilhetes, nomeFilme, totalApagarTemp);

            resposta = lerResposta("Confirma a compra? S/N\n");

            if (resposta == 'S') {
                totalApagar = totalApagarTemp;
                totalBilhetes += qtBilhetes;
                totalVendas += totalApagar;

                printf("Sao %d bilhetes para o filme %s pelo preco de %.2f Euros\n",
                       qtBilhetes, nomeFilme, totalApagar);

                if (numFatura < MAX_FATURAS) {
                    strcpy(faturas[numFatura].tipo, "Bilheteira");

                    snprintf(faturas[numFatura].detalhes,
                             sizeof(faturas[numFatura].detalhes),
                             "Filme: %s (%d Adulto, %d Menor)",
                             nomeFilme,
                             qtBilhetes - qtMenor,
                             qtMenor);

                    faturas[numFatura].total = totalApagar;

                    limparTela();
                    printf("=================================\n");
                    printf("         FATURA Nº %d\n", numFatura + 1);
                    printf("=================================\n");
                    printf("Secao: %s\n", faturas[numFatura].tipo);
                    printf("Detalhe: %s\n", faturas[numFatura].detalhes);
                    printf("Total Pago: %.2f Euros\n", faturas[numFatura].total);
                    printf("=================================\n");

                    numFatura++;
                }
            }

            pausar();
        }

        /* Comprar pipocas e bebidas */
        else if (opcao == 2) {
            limparTela();
            qtPipocas = 0;
            qtBebida = 0;

            resposta = lerResposta("Quer pipocas?\n");
            if (resposta == 'S') {
                qtPipocas = lerInteiro("Quantas?\n");

                while (qtPipocas <= 0) {
                    qtPipocas =
                        lerInteiro("Quantidade invalida! Digite pelo menos 1: \n");
                }
            }

            resposta = lerResposta("Quer bebida?\n");
            if (resposta == 'S') {
                qtBebida = lerInteiro("Quantas quer?\n");

                while (qtBebida <= 0) {
                    qtBebida =
                        lerInteiro("Quantidade invalida! Digite pelo menos 1: \n");
                }
            }

            totalComidaTemp =
                qtPipocas * precoPipocas +
                qtBebida * precoBebida;

            printf("Sao %.2f Euros a pagar.\n", totalComidaTemp);

            resposta = lerResposta("Confirma a compra? S/N\n");

            if (resposta == 'S') {
                totalComida = totalComidaTemp;
                totalPipocas += qtPipocas;
                totalBebidas += qtBebida;
                totalVendas += totalComida;

                printf("Sao %.2f euros a pagar.\n", totalComida);

                if (numFatura < MAX_FATURAS) {
                    strcpy(faturas[numFatura].tipo, "Bar");

                    snprintf(faturas[numFatura].detalhes,
                             sizeof(faturas[numFatura].detalhes),
                             "%dx Pipocas (%.2f euros) + %dx Bebidas (%.2f euros)",
                             qtPipocas,
                             precoPipocas,
                             qtBebida,
                             precoBebida);

                    faturas[numFatura].total = totalComida;

                    limparTela();
                    printf("=================================\n");
                    printf("         FATURA Nº %d\n", numFatura + 1);
                    printf("=================================\n");
                    printf("Secao: %s\n", faturas[numFatura].tipo);
                    printf("Detalhe: %s\n", faturas[numFatura].detalhes);
                    printf("Total Pago: %.2f euros\n", faturas[numFatura].total);
                    printf("=================================\n");

                    numFatura++;
                }
            }

            pausar();
        }

        /* Ver total do caixa */
        else if (opcao == 3) {
            limparTela();

            printf("---Total do Caixa---\n");
            printf("Vendeu %d bilhetes\n", totalBilhetes);
            printf("Vendeu %d pipocas e %d bebidas\n",
                   totalPipocas, totalBebidas);
            printf("Teve um total de vendas de %.2f euros\n", totalVendas);

            pausar();
        }

        /* Menu gestor */
        else if (opcao == 4) {
            limparTela();

            printf("--- MENU GESTOR ---\n");
            printf("1 - Alterar Cartaz (Filmes)\n");
            printf("2 - Alterar Precos\n");
            printf("3 - Sair\n");

            opcaoGestor = lerInteiro("Escolha uma opcao: ");

            while (opcaoGestor <= 0 || opcaoGestor > 3) {
                printf("Opcao invalida\n");
                printf("--- MENU GESTOR ---\n");
                printf("1 - Alterar Cartaz (Filmes)\n");
                printf("2 - Alterar Precos\n");
                printf("3 - Sair\n");

                opcaoGestor = lerInteiro("Escolha uma opcao: ");
            }

            if (opcaoGestor == 1) {
                limparTela();

                printf("Indique o numero do filme que quer alterar: \n");
                printf("Filme 1: %s.\n", filme1);
                printf("Filme 2: %s.\n", filme2);
                printf("Filme 3: %s.\n", filme3);
                printf("Sair 4.\n");

                opcaoFilme = lerInteiro("");

                if (opcaoFilme == 1) {
                    printf("Indique o nome do novo filme\n");
                    lerLinha(filme1, sizeof(filme1));
                } else if (opcaoFilme == 2) {
                    printf("Indique o nome do novo filme\n");
                    lerLinha(filme2, sizeof(filme2));
                } else if (opcaoFilme == 3) {
                    printf("Indique o nome do novo filme\n");
                    lerLinha(filme3, sizeof(filme3));
                } else if (opcaoFilme == 4) {
                    printf("Sair.\n");
                }

                pausar();
            } else if (opcaoGestor == 2) {
                limparTela();

                printf("Alterar preco da bebida - digite 1\n");
                printf("Alterar preco das pipocas - digite 2\n");
                printf("Alterar preco dos bilhetes de adulto - digite 3\n");
                printf("Alterar preco dos bilhetes de crianca - digite 4\n");
                printf("Sair - digite 5\n");

                opcaoPreco = lerInteiro("");

                if (opcaoPreco == 1) {
                    precoBebida = lerReal("Indique o novo preco: ");
                } else if (opcaoPreco == 2) {
                    precoPipocas = lerReal("Indique o novo preco: ");
                } else if (opcaoPreco == 3) {
                    precoBilhete = lerReal("Indique o novo preco: ");
                } else if (opcaoPreco == 4) {
                    precoBilheteMenor = lerReal("Indique o novo preco: ");
                } else if (opcaoPreco == 5) {
                    printf("Sair.\n");
                }

                pausar();
            } else if (opcaoGestor == 3) {
                printf("A sair do menu gestor.\n");
                pausar();
            }
        }

        /* Histórico de faturas */
        else if (opcao == 5) {
            limparTela();

            printf("=========================================\n");
            printf("          HISTÓRICO DE FATURAS           \n");
            printf("=========================================\n");

            if (numFatura == 0) {
                printf("Ainda nao foram registadas vendas.\n");
            } else {
                for (int i = 0; i < numFatura; i++) {
                    printf("Fatura #%d [%s]\n",
                           i + 1, faturas[i].tipo);
                    printf("  -> %s\n", faturas[i].detalhes);
                    printf("  -> Valor: %.2f euros\n", faturas[i].total);
                    printf("-----------------------------------------\n");
                }
            }

            pausar();
        }
    }

    limparTela();
    printf("=====Programa a encerrar=====\n");

    return 0;
}
