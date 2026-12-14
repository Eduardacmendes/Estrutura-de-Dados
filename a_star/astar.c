#include "astar.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>
#include <stdint.h>

enum { NOVO, ABERTO, FECHADO };

typedef struct {
    int g;  // Custo desde o inicio.
    int h;  // Estimativa ate o destino.
    int f;  // Soma de g e h para os nos descobertos.
    int pai;
    char estado;
} No;


struct mapa {
    int linhas;
    int colunas;
    int inicio;
    int fim;
    char celulas[];
};

// Retorna 1 se leu, 0 no fim do arquivo, -1 se invalido.
static int ler_token(FILE *arquivo, char *texto, size_t capacidade) {
    int caractere;

    do {
        caractere = fgetc(arquivo);
    } while (caractere != EOF && isspace(caractere));

    if (caractere == EOF)
        return ferror(arquivo) ? -1 : 0;

    size_t i = 0;

    do {
        if (caractere == 0 || i + 1 >= capacidade)
            return -1;

        texto[i++] = (char)caractere;
        caractere = fgetc(arquivo);
    } while (caractere != EOF && !isspace(caractere));

    texto[i] = '\0';
    return ferror(arquivo) ? -1 : 1;
}

static int dimensao(FILE *arquivo) {
    char texto[32];
    int numero = 0;
    int digito;

    if (ler_token(arquivo, texto, sizeof(texto)) != 1)
        return 0;

    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] < '0' || texto[i] > '9')
            return 0;

        digito = texto[i] - '0';

        if (numero > (INT_MAX - digito) / 10)
            return 0;

        numero = numero * 10 + digito;
    }

    return numero;
}

Mapa *mapa_ler(FILE *arquivo) {
    int linhas = dimensao(arquivo);
    int colunas = dimensao(arquivo);
    size_t total;
    Mapa *mapa;

    if (!linhas || !colunas || linhas > (INT_MAX / 2) / colunas)
        return NULL;

    total = (size_t)linhas * colunas;

    if (total > SIZE_MAX - sizeof(Mapa) - 1 ||
        total > SIZE_MAX / sizeof(No))
        return NULL;

    mapa = malloc(sizeof *mapa + total + 1);
    if (!mapa)
        return NULL;

    mapa->linhas = linhas;
    mapa->colunas = colunas;
    mapa->inicio = -1;
    mapa->fim = -1;

    for (int i = 0; i < linhas; i++) {
        char *linha = mapa->celulas + i * colunas;

        if (ler_token(arquivo, linha, (size_t)colunas + 1) != 1 ||
            strlen(linha) != (size_t)colunas) {
            free(mapa);
            return NULL;
        }

        for (int j = 0; j < colunas; j++) {
            int posicao = i * colunas + j;
            char caractere = linha[j];

            if (caractere == 'S' && mapa->inicio == -1)
                mapa->inicio = posicao;
            else if (caractere == 'G' && mapa->fim == -1)
                mapa->fim = posicao;
            else if (caractere != '.' && caractere != '#') {
                free(mapa);
                return NULL;
            }
        }
    }

    char extra[2];
    if (mapa->inicio < 0 || mapa->fim < 0 ||
        ler_token(arquivo, extra, sizeof(extra)) != 0) {
        free(mapa);
        return NULL;
    }

    return mapa;
}

void mapa_liberar(Mapa *mapa) {
    free(mapa);
}

void mapa_imprimir(const Mapa *mapa) {
    for (int i = 0; i < mapa->linhas; i++) {
        for (int j = 0; j < mapa->colunas; j++)
            putchar(mapa->celulas[i * mapa->colunas + j]);
        putchar('\n');
    }
}

static int heuristica(int linha, int coluna, int linha_fim, int coluna_fim) {
    return abs(linha - linha_fim) + abs(coluna - coluna_fim);
}

static int dentro_mapa(const Mapa *mapa, int linha, int coluna) {
    return linha >= 0 && linha < mapa->linhas &&
           coluna >= 0 && coluna < mapa->colunas;
}

int astar(Mapa *mapa, int *explorados) {

    int colunas = mapa->colunas;
    int total = mapa->linhas * colunas;

    No *nos = malloc((size_t)total * sizeof *nos);
    int *abertos = malloc((size_t)total * sizeof *abertos);

    int quantidade = 0;
    int resultado = -1;

    int linha_fim = mapa->fim / colunas;
    int coluna_fim = mapa->fim % colunas;

    int desloc_linha[] = {-1, 1, 0, 0};
    int desloc_coluna[] = {0, 0, -1, 1};

    *explorados = 0;

    if (nos == NULL || abertos == NULL) {
        free(nos);
        free(abertos);
        return -2;
    }

    for (int i = 0; i < total; i++) {
        nos[i].g = INT_MAX;
        nos[i].h = heuristica(i / colunas, i % colunas, linha_fim, coluna_fim);
        nos[i].f = INT_MAX;
        nos[i].pai = -1;
        nos[i].estado = NOVO;

        if (mapa->celulas[i] == '*')
            mapa->celulas[i] = '.';
    }

    nos[mapa->inicio].g = 0;
    nos[mapa->inicio].f = nos[mapa->inicio].h;
    abertos[quantidade] = mapa->inicio;
    quantidade++;
    nos[mapa->inicio].estado = ABERTO;

    while (quantidade > 0) {
        // Procura o menor f apenas entre as posições abertas.
        int indice_melhor = 0;
        int menor_h = nos[abertos[0]].h;
        int menor_f = nos[abertos[0]].f;

        for (int indice = 1; indice < quantidade; indice++) {
            int posicao = abertos[indice];
            int h = nos[posicao].h;
            int f = nos[posicao].f;

            if (f < menor_f || (f == menor_f && h < menor_h) ||
                (f == menor_f && h == menor_h && posicao < abertos[indice_melhor])) {
                indice_melhor = indice;
                menor_f = f;
                menor_h = h;
            }
        }

        int atual = abertos[indice_melhor];
        // Remove sem deslocar o vetor inteiro.
        quantidade--;
        abertos[indice_melhor] = abertos[quantidade];
        nos[atual].estado = FECHADO;
        (*explorados)++;

        if (atual == mapa->fim) {
            int anterior = nos[atual].pai;

            while (anterior != mapa->inicio) {
                mapa->celulas[anterior] = '*';
                anterior = nos[anterior].pai;
            }

            resultado = nos[atual].g;
            break;
        }

        for (int direcao = 0; direcao < 4; direcao++) {
            int linha_vizinho = atual / colunas + desloc_linha[direcao];
            int coluna_vizinho = atual % colunas + desloc_coluna[direcao];

            if (!dentro_mapa(mapa, linha_vizinho, coluna_vizinho))
                continue;

            int vizinho = linha_vizinho * colunas + coluna_vizinho;
            int novo_g = nos[atual].g + 1;

            if (mapa->celulas[vizinho] == '#') {
                continue;
            }

            if (nos[vizinho].estado == FECHADO) {
                continue;
            }

            if (novo_g < nos[vizinho].g) {

                nos[vizinho].g = novo_g;
                nos[vizinho].f = novo_g + nos[vizinho].h;
                nos[vizinho].pai = atual;

                if (nos[vizinho].estado == NOVO) {
                    abertos[quantidade] = vizinho;
                    quantidade++;
                    nos[vizinho].estado = ABERTO;
                }
            }
        }
    }

    free(nos);
    free(abertos);
    return resultado;
}