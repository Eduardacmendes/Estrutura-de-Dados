#include "astar.h"
#include <string.h>

int main(int argc, char *argv[]) {
    const char *nomes[] = {
        "exemplo", "colado", "labirinto",
        "parede", "sem_caminho", "grade_trace"
    };

    const char *mapas[] = {
        // exemplo
        "4 5\n"
        "S##..\n"
        ".##.#\n"
        ".....\n"
        "####G\n",

        // colado
        "3 4\n"
        "SG..\n"
        ".##.\n"
        "....\n",

        // labirinto
        "5 7\n"
        "S..#...\n"
        ".#.#.#.\n"
        ".#...#.\n"
        ".####..\n"
        "......G\n",

        // parede
        "7 10\n"
        "S.........\n"
        "..........\n"
        "..........\n"
        ".########.\n"
        "..........\n"
        "..........\n"
        ".........G\n",

        // sem_caminho
        "4 5\n"
        "S..#.\n"
        "...#.\n"
        "####.\n"
        "....G\n",

        // grade_trace
        "5 7\n"
        "#.....#\n"
        "..#.#..\n"
        "S..#.#G\n"
        "#......\n"
        "..#....\n"
    };

    int quantidade = sizeof(mapas) / sizeof(mapas[0]);
    const char *nome = "exemplo";
    const char *entrada = NULL;
    FILE *arquivo;

    if (argc == 2 && strcmp(argv[1], "--listar") == 0) {
        for (int i = 0; i < quantidade; i++)
            puts(nomes[i]);
        return 0;
    }

    if (argc == 2)
        nome = argv[1];
    else if (argc != 1) {
        printf("Uso: %s [nome_do_mapa ou arquivo.txt]\n", argv[0]);
        return 1;
    }

    for (int i = 0; i < quantidade; i++) {
        if (strcmp(nome, nomes[i]) == 0) {
            entrada = mapas[i];
            break;
        }
    }

    if (entrada != NULL) {
        // Usa a mesma leitura e validacao dos mapas externos.
        arquivo = tmpfile();
        if (arquivo == NULL) {
            perror("Mapa");
            return 1;
        }

        if (fputs(entrada, arquivo) == EOF || fseek(arquivo, 0, SEEK_SET) != 0) {
            fclose(arquivo);
            return 1;
        }
    } else {
        arquivo = fopen(nome, "r");
        if (arquivo == NULL) {
            perror("Mapa");
            return 1;
        }
    }

    Mapa *mapa = mapa_ler(arquivo);
    fclose(arquivo);
    if (!mapa) {
        printf("Mapa invalido ou memoria insuficiente.\n");
        return 1;
    }

    int explorados;
    int comprimento = astar(mapa, &explorados);

    if (comprimento == -2) {
        fprintf(stderr, "Memoria insuficiente.\n");
        mapa_liberar(mapa);
        return 1;
    }

    if (comprimento < 0)
        printf("Sem caminho entre S e G.\n");
    else {
        printf("Comprimento do menor caminho: %d\n\n", comprimento);
        mapa_imprimir(mapa);
    }

    printf("\nPosicoes exploradas (A*): %d\n", explorados);
    mapa_liberar(mapa);
    return 0;
}