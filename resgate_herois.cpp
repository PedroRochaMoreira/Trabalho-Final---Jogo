#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM 4
#define NUM_HEROIS 3
#define NUM_CIVIS 3
#define ENERGIA_INICIAL 12

typedef struct {
    char nome[20];
    char poder[60];
    int custoBusca;
    int custoPoder;
    int tipoPoder;
} Heroi;

int lerNumero(int minimo, int maximo) {
    int numero;
    int resultado;
    int c;
    int sobrou;

    while (1) {
        resultado = scanf("%d", &numero);
        if (resultado == EOF) {
            printf("\nEntrada encerrada. Saindo...\n");
            exit(0);
        }

        sobrou = 0;
        while ((c = getchar()) != '\n' && c != EOF) {
            if (c != ' ') {
                sobrou = 1;
            }
        }

        if (resultado == 1 && sobrou == 0 && numero >= minimo && numero <= maximo) {
            return numero;
        }
        printf("Entrada invalida! Digite um numero de %d a %d: ", minimo, maximo);
    }
}

void mostrarApresentacao() {
    printf("\n========================================\n");
    printf("  ACADEMIA DE HEROIS - PROVA DE RESGATE\n");
    printf("========================================\n");
    printf("Um terremoto atingiu a cidade de Vila Byte e %d pessoas\n", NUM_CIVIS);
    printf("ficaram presas em quarteiroes que ninguem sabe quais sao.\n");
    printf("Na prova final da academia, sua equipe precisa salvar todas!\n\n");
    printf("Objetivo: resgatar os %d civis antes da energia acabar.\n", NUM_CIVIS);
    printf("Energia inicial: %d\n\n", ENERGIA_INICIAL);
    printf("Regras:\n");
    printf("- Escolha um heroi antes de vasculhar ou usar poder\n");
    printf("- Trocar de heroi nao gasta energia\n");
    printf("- Cada heroi gasta uma quantidade diferente de energia\n");
    printf("- Vasculhar um lugar repetido nao gasta energia\n");
    printf("- Se a energia chegar a 0, voce e reprovado\n");
}

void mostrarHeroi(Heroi h) {
    printf("%s - busca: %d de energia, poder: %d de energia\n", h.nome, h.custoBusca, h.custoPoder);
    printf("    Poder: %s\n", h.poder);
}

void listarHerois(Heroi herois[], int heroiAtual) {
    int i;

    printf("\n===== EQUIPE DE HEROIS =====\n");
    for (i = 0; i < NUM_HEROIS; i++) {
        printf("%d - ", i + 1);
        mostrarHeroi(herois[i]);
        if (i == heroiAtual) {
            printf("    (em campo)\n");
        }
    }
}

void mostrarCidade(int cidade[TAM][TAM], int revelar) {
    int i, j;

    printf("\n===== MAPA DE VILA BYTE =====\n");
    printf("     C1  C2  C3  C4\n");
    for (i = 0; i < TAM; i++) {
        printf("L%d  ", i + 1);
        for (j = 0; j < TAM; j++) {
            if (cidade[i][j] == 2) {
                printf("[.] ");
            } else if (cidade[i][j] == 3) {
                printf("[R] ");
            } else if (cidade[i][j] == 1 && revelar == 1) {
                printf("[!] ");
            } else {
                printf("[?] ");
            }
        }
        printf("\n");
    }
    printf("? = nao vasculhado | . = vazio | R = resgatado | ! = civil perdido\n");
}

void sortearCivis(int cidade[TAM][TAM]) {
    int colocados = 0;
    int linha;
    int coluna;

    while (colocados < NUM_CIVIS) {
        linha = rand() % TAM;
        coluna = rand() % TAM;
        if (cidade[linha][coluna] == 0) {
            cidade[linha][coluna] = 1;
            colocados++;
        }
    }
}

void escolherHeroi(Heroi herois[], int *heroiAtual) {
    int escolha;

    listarHerois(herois, *heroiAtual);
    printf("\nQual heroi vai entrar em campo? (1 a %d): ", NUM_HEROIS);
    escolha = lerNumero(1, NUM_HEROIS);
    if (escolha - 1 == *heroiAtual) {
        printf("\n%s ja esta em campo!\n", herois[*heroiAtual].nome);
        return;
    }
    *heroiAtual = escolha - 1;
    printf("\n%s entrou em campo!\n", herois[*heroiAtual].nome);
}

void abrirQuarteirao(int cidade[TAM][TAM], int linha, int coluna, int *resgatados) {
    if (cidade[linha][coluna] == 1) {
        cidade[linha][coluna] = 3;
        (*resgatados)++;
        printf("Civil resgatado em L%d C%d!\n", linha + 1, coluna + 1);
    } else if (cidade[linha][coluna] == 0) {
        cidade[linha][coluna] = 2;
        printf("L%d C%d esta vazio.\n", linha + 1, coluna + 1);
    } else {
        printf("L%d C%d ja tinha sido vasculhado.\n", linha + 1, coluna + 1);
    }
}

void vasculhar(int cidade[TAM][TAM], Heroi heroi, int *energia, int *resgatados) {
    int linha;
    int coluna;

    if (*energia < heroi.custoBusca) {
        printf("\nEnergia insuficiente! %s precisa de %d. Troque de heroi.\n", heroi.nome, heroi.custoBusca);
        return;
    }

    mostrarCidade(cidade, 0);
    printf("Linha (1 a %d): ", TAM);
    linha = lerNumero(1, TAM) - 1;
    printf("Coluna (1 a %d): ", TAM);
    coluna = lerNumero(1, TAM) - 1;

    if (cidade[linha][coluna] >= 2) {
        printf("\nEsse quarteirao ja foi vasculhado! Nenhuma energia gasta.\n");
        return;
    }
    *energia = *energia - heroi.custoBusca;
    printf("\n%s vasculhou o quarteirao (-%d de energia)\n", heroi.nome, heroi.custoBusca);
    abrirQuarteirao(cidade, linha, coluna, resgatados);
}

void usarPoder(int cidade[TAM][TAM], Heroi heroi, int *energia, int *resgatados) {
    int i;
    int numero;
    int contador = 0;
    int linha;
    int coluna;

    if (*energia < heroi.custoPoder) {
        printf("\nEnergia insuficiente! O poder de %s custa %d.\n", heroi.nome, heroi.custoPoder);
        return;
    }

    if (heroi.tipoPoder == 1) {
        printf("Qual linha o Falcao vai sobrevoar? (1 a %d): ", TAM);
        numero = lerNumero(1, TAM) - 1;
        for (i = 0; i < TAM; i++) {
            if (cidade[numero][i] == 1) {
                contador++;
            }
        }
        printf("\nO Falcao viu %d civil(is) escondido(s) na linha %d.\n", contador, numero + 1);
    } else if (heroi.tipoPoder == 2) {
        printf("Qual coluna a Mente vai escutar? (1 a %d): ", TAM);
        numero = lerNumero(1, TAM) - 1;
        for (i = 0; i < TAM; i++) {
            if (cidade[i][numero] == 1) {
                contador++;
            }
        }
        printf("\nA Mente sentiu %d civil(is) escondido(s) na coluna %d.\n", contador, numero + 1);
    } else {
        mostrarCidade(cidade, 0);
        printf("Linha (1 a %d): ", TAM);
        linha = lerNumero(1, TAM) - 1;
        printf("Coluna da esquerda (1 a %d): ", TAM - 1);
        coluna = lerNumero(1, TAM - 1) - 1;
        if (cidade[linha][coluna] >= 2 && cidade[linha][coluna + 1] >= 2) {
            printf("\nOs dois quarteiroes ja foram vasculhados! Nenhuma energia gasta.\n");
            return;
        }
        printf("\nO Titan deu um soco sismico!\n");
        abrirQuarteirao(cidade, linha, coluna, resgatados);
        abrirQuarteirao(cidade, linha, coluna + 1, resgatados);
    }

    *energia = *energia - heroi.custoPoder;
    printf("(-%d de energia)\n", heroi.custoPoder);
}

int main() {
    Heroi herois[NUM_HEROIS] = {
        {"Falcao", "Sobrevoo - conta os civis escondidos em uma linha", 2, 2, 1},
        {"Mente", "Telepatia - conta os civis escondidos em uma coluna", 2, 2, 2},
        {"Titan", "Soco sismico - vasculha 2 quarteiroes lado a lado", 1, 3, 3}
    };
    int cidade[TAM][TAM] = {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    };
    int energia = ENERGIA_INICIAL;
    int resgatados = 0;
    int heroiAtual = -1;
    int opcao;

    srand(time(NULL));
    sortearCivis(cidade);
    mostrarApresentacao();

    do {
        printf("\n===== PROVA DE RESGATE =====\n");
        printf("Energia: %d | Resgatados: %d de %d\n", energia, resgatados, NUM_CIVIS);
        if (heroiAtual == -1) {
            printf("Heroi em campo: nenhum\n");
        } else {
            printf("Heroi em campo: %s\n", herois[heroiAtual].nome);
        }
        printf("1 - Ver equipe de herois\n");
        printf("2 - Ver mapa da cidade\n");
        printf("3 - Escolher heroi\n");
        printf("4 - Vasculhar quarteirao\n");
        printf("5 - Usar poder especial\n");
        printf("0 - Sair\n");
        printf("============================\n");
        printf("Escolha uma opcao: ");
        opcao = lerNumero(0, 5);

        switch (opcao) {
        case 1:
            listarHerois(herois, heroiAtual);
            break;
        case 2:
            mostrarCidade(cidade, 0);
            break;
        case 3:
            escolherHeroi(herois, &heroiAtual);
            break;
        case 4:
            if (heroiAtual == -1) {
                printf("\nEscolha um heroi primeiro (opcao 3)!\n");
            } else {
                vasculhar(cidade, herois[heroiAtual], &energia, &resgatados);
            }
            break;
        case 5:
            if (heroiAtual == -1) {
                printf("\nEscolha um heroi primeiro (opcao 3)!\n");
            } else {
                usarPoder(cidade, herois[heroiAtual], &energia, &resgatados);
            }
            break;
        case 0:
            printf("\nVoce desistiu da prova. Ate a proxima!\n");
            break;
        }

        if (resgatados == NUM_CIVIS) {
            printf("\nPARABENS! Voce resgatou todos os civis e foi APROVADO!\n");
            printf("Energia que sobrou: %d\n", energia);
            mostrarCidade(cidade, 1);
            opcao = 0;
        } else if (energia == 0) {
            printf("\nA energia acabou! Voce foi REPROVADO.\n");
            printf("Civis resgatados: %d de %d\n", resgatados, NUM_CIVIS);
            mostrarCidade(cidade, 1);
            opcao = 0;
        }
    } while (opcao != 0);
    return 0;
}
