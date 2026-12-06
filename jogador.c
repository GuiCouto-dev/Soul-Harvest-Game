#include <stdio.h>
#include "jogo.h"
#include "raylib.h"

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
    while (!WindowShouldClose()) {
        BeginDrawing();
        if (telaFinal) {
            desenharFimDeJogo(j, resultado);
        } else {
            desenharJogo(j);
        }
        EndDrawing();
        
        //isso aqui serve para filtrar o teclado e transformar tanto as setas quanto as letras WASD em um único código limpo para o resto do jogo e evitar "travadas" ao clicar na mesma tecla repetidamente.
        if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP))    return KEY_W;
        if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN))  return KEY_S;
        if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT))  return KEY_A;
        if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) return KEY_D;
        if (IsKeyPressed(KEY_R))                            return KEY_R;
        if (IsKeyPressed(KEY_Q))                            return KEY_Q;
    }
    return KEY_Q;
}
