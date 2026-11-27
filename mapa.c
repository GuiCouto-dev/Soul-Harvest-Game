#include <stdio.h>
#include "jogo.h"

int carregarMapa(const char *nomeArquivo, Jogo *j) {
    FILE *arquivo = fopen("mapa1.txt", "r");

    if (arquivo == NULL) {
        return 0;
    }

    if(fscanf(arquivo, "%d %d %d %d ", &j->linhas, &j->colunas, &j->energia, &j->cristais) != 4) {
        printf("Erro ao ler o mapa!\n Encerrando o Jogo!");
        return 0;
    }
    
    fclose(arquivo);
    return 1;
}

