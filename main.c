#include <stdio.h>
#include <string.h>
#include "jogo.h"
#include "raylib.h"

//Bibliotecas para gerar números aleatórios para eventos aleatórios:
#include <stdlib.h>
#include <time.h>

#define ARQUIVO_MAPA "mapa1.txt"

int main(void) {
    Jogo jogo;
    int comando, resultado, jogarDeNovo;
    srand(time(NULL)); //Devolve a hora atual do relógio do sistema em segundos para os eventos aleatórios.

    if (!carregarMapa(ARQUIVO_MAPA, &jogo)) {
        printf("Erro ao carregar %s: %s.\n", ARQUIVO_MAPA, jogo.mensagem);
        return 1;
    }

    InitWindow(larguraJanela(&jogo), alturaJanela(&jogo), "Soul Harvest");
    SetExitKey(KEY_NULL); /* sem isso, a tecla ESC fecha a janela */
    SetTargetFPS(60); /* quadros por segundo, e nao turnos */

    if (!telaCabe(&jogo)) {
        CloseWindow();
        printf("Terminal pequeno para este mapa: aumente a janela.\n");
        return 1;
    }

    //Carrega os PNGs do jogo.
    jogo.texJogador = LoadTexture("jogador.png");
    jogo.texChao    = LoadTexture("chao.png");
    jogo.texParede  = LoadTexture("parede.png");
    jogo.texAlma    = LoadTexture("alma.png");
    jogo.texSaida   = LoadTexture("saida.png");
    jogo.texArmadilha = LoadTexture("armadilha.png");
    jogo.texEvento = LoadTexture("evento.png");
    jogo.texRecuperacao = LoadTexture("recuperacao.png");

    //Mantém o png nítido sem borrar, com "Texture_filter_point" a raylib não mistura nenhuma cor, ela simplesmente copia a cor exata do pixel original para preencher o espaço esticado.
    SetTextureFilter(jogo.texJogador, TEXTURE_FILTER_POINT);
    SetTextureFilter(jogo.texChao,    TEXTURE_FILTER_POINT);
    SetTextureFilter(jogo.texParede,  TEXTURE_FILTER_POINT);
    SetTextureFilter(jogo.texAlma,    TEXTURE_FILTER_POINT);
    SetTextureFilter(jogo.texSaida,   TEXTURE_FILTER_POINT);
    SetTextureFilter(jogo.texArmadilha, TEXTURE_FILTER_POINT);
    SetTextureFilter(jogo.texEvento, TEXTURE_FILTER_POINT);
    SetTextureFilter(jogo.texRecuperacao, TEXTURE_FILTER_POINT);

    int primeiraPartida = 1;

    do {
        if (!primeiraPartida) {
            if (!carregarMapa(ARQUIVO_MAPA, &jogo)) {
                CloseWindow(); /* restaura o terminal ANTES do printf */
                printf("Erro ao carregar %s: %s.\n", ARQUIVO_MAPA, jogo.mensagem);
                return 1;
            }
        }
        primeiraPartida = 0;

        jogo.cristais = 0;
        jogo.turnos = 0;
        jogo.mensagem[0] = '\0';
        jogo.jogadorIntangivel = 0;
        resultado = EM_ANDAMENTO;

        while (resultado == EM_ANDAMENTO && !WindowShouldClose()) {
            comando = esperarTecla(&jogo, 0, 0); 
            jogo.mensagem[0] = '\0';

            if (comando == 'q' || comando == 'Q') {
                resultado = DESISTENCIA;
            } else if (movimentoValido(&jogo, comando)) {
                moverJogador(&jogo.linhaJ, &jogo.colunaJ, comando);
                jogo.energia--;
                jogo.turnos++;
                processarCasa(&jogo);

                if (chegouNaSaida(&jogo)) {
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

        if (WindowShouldClose()) {
            jogarDeNovo = 0;
        } else {
            jogarDeNovo = mostrarFimDeJogo(&jogo, resultado);
        }
    } while (jogarDeNovo);

    //Limpa os PNGs do jogo da memória antes de fechar.
    UnloadTexture(jogo.texJogador); 
    UnloadTexture(jogo.texChao);
    UnloadTexture(jogo.texParede);
    UnloadTexture(jogo.texAlma);
    UnloadTexture(jogo.texSaida);
    UnloadTexture(jogo.texArmadilha);
    UnloadTexture(jogo.texEvento);
    UnloadTexture(jogo.texRecuperacao);
    CloseWindow();
    return 0;
}