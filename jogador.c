#include <stdio.h>
#include "jogo.h"

void moverJogador(int *linha, int *coluna, int comando) { 
    switch (comando) {
        case 'w': // se o comando for para cima, sobe (diminui) uma linha
        case 'W':
            (*linha)--;
            break;
        case 's': // se o comando for para baixo, desce (aumenta) uma linha
        case 'S':
            (*linha)++;
            break;
        case 'a': // se o comando for para esquerda, diminui a coluna
        case 'A':
            (*coluna)--;
            break;
        case 'd': // se o comando for para direita, aumenta a coluna
        case 'D':
            (*coluna)++;
            break;
    }
}


/*
* Redesenha a tela a cada quadro ate uma tecla ser pressionada e a retorna.
* telaFinal = 0 desenha a exploracao; 1 desenha a tela de fim de jogo.
* Se a janela for fechada pelo X, retorna KEY_Q (sair).
*/
int esperarTecla(Jogo *j, int telaFinal, int resultado) {
    int tecla;

    while (!WindowShouldClose()) {
        BeginDrawing();
        if (telaFinal) {
            printf("%d", resultado); // REMOVER DEPOIS
            // mostrarFimDeJogo(j, resultado);
        } else {
            desenharJogo(j);
        }
            EndDrawing();

        tecla = GetKeyPressed(); /* letras chegam sempre em maiuscula */
        if (tecla != 0) {
        return tecla;
        }
    }
    return KEY_Q;
}
