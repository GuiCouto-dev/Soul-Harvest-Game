#include <stdio.h>
#include <string.h>
#include "jogo.h"
#include "raylib.h"

#define ARQUIVO_MAPA "mapa1.txt"

int main(void) {
    Jogo jogo;
    int comando, resultado, jogarDeNovo;

    InitWindow(larguraJanela(&jogo), alturaJanela(&jogo), "Soul Harvest");
    SetExitKey(KEY_NULL); /* sem isso, a tecla ESC fecha a janela */
    SetTargetFPS(30); /* quadros por segundo, e nao turnos */

    // Carrega o PNG do jogador.
    jogo.texJogador = LoadTexture("jogador.png");

    do {
    if (!carregarMapa(ARQUIVO_MAPA, &jogo)) {
        CloseWindow(); /* restaura o terminal ANTES do printf */
        printf("Erro ao carregar %s: %s.\n", ARQUIVO_MAPA, jogo.mensagem);
        return 1;
    }
    if (!telaCabe(&jogo)) {
        CloseWindow();
        printf("Terminal pequeno para este mapa: aumente a janela.\n");
        return 1;
    }
    jogo.cristais = 0;
    jogo.turnos = 0;
    jogo.mensagem[0] = '\0';
    resultado = EM_ANDAMENTO;

    while (resultado == EM_ANDAMENTO) {
        comando = esperarTecla(&jogo, 0, 0); 
        jogo.mensagem[0] = '\0';

        if (comando == 'q' || comando == 'Q') {
            resultado = DESISTENCIA;
        } else if (movimentoValido(&jogo, comando)) {
            moverJogador(&jogo.linhaJ, &jogo.colunaJ, comando);
            jogo.energia--;
            jogo.turnos++;
            // processarCasa(&jogo);

            if (0 /*chegouNaSaida(&jogo) */) {
                if (jogo.cristais >= jogo.minimoCristais) {
                    resultado = VITORIA;
                } else {
                    strcpy(jogo.mensagem, "Cristais insuficientes para sair!");
                }
            }
            if (resultado == EM_ANDAMENTO && jogo.energia <= 0) {
            resultado = DERROTA;
            }
        } else {
            strcpy(jogo.mensagem, "Movimento invalido!");
        }
    }
    jogarDeNovo = true; // mostrarFimDeJogo(&jogo, resultado);
    } while (jogarDeNovo);

    UnloadTexture(jogo.texJogador); //Limpa o png do jogador da memória antes de fechar.
    CloseWindow();
    return 0;
}