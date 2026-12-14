#ifndef ASTAR_H
#define ASTAR_H

#include <stdio.h>

typedef struct mapa Mapa;

Mapa *mapa_ler(FILE *arquivo);
void mapa_liberar(Mapa *mapa);
void mapa_imprimir(const Mapa *mapa);

/* Retorna o comprimento, ou -1 sem caminho, -2 sem memoria. */
int astar(Mapa *mapa, int *explorados);

#endif