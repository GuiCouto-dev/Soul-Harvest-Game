#include <stdio.h>
#include "jogo.h"
#include <string.h>
#include "raylib.h"
#include <stdlib.h>

#define N 4 //"N" é o número de eventos aleatórios.

//Verifica e aplica o efeito da casa onde o jogador acabou de pisar.
void processarCasa(Jogo *j) {
    char *casa = &j->mapa[j->linhaJ][j->colunaJ];

    if(casa == 'C') {
        j->cristais++;
        *casa = '.'; //Remove a alma da casa que o jogador acabou de pegar.
        snprintf(j->mensagem, TAM_MSG, "Voce coletou uma alma! (%d/%d)", j->cristais, j->minimoCristais); //Usei "snprintf" pois aceita colocar variável %d, já o strcpy só aceita mensagens fixas.
    
    } else if (*casa == 'R') {
        j->energia+=5;
        if (j->energia > j->energiaMax) {
            j->energia = j->energiaMax; //Trava no teto máximo.
        }
        *casa = '.'; //Remove a recuperação de energia da casa que o jogador acabou de pegar.
        strcpy(j->mensagem, "Recuperação! O Motoqueiro Fantasma absorve as chamas do submundo para alimentar a moto e o corpo! (+5 de combustível)");
    
    } else if (*casa == 'A') {
        j->energia-=3;
        if(j->energia < 0) {
            j->energia = 0; //Combustível do jogador não pode ser menor do que zero.
        }
        *casa = '.';
        strcpy(j->mensagem, "Armardilha! -3 de Combustível");
    
    } else if (*casa == 'E') {
        int sorteio = rand() % N; //Sorteia um número entre os 'N' eventos.

        switch (sorteio) {
        case 0:
            j->cristais++;
            snprintf(j->mensagem, TAM_MSG, "Olhar da Penitencia! +1 alma (%d/%d).",j->cristais, j->minimoCristais);
            break;
        
        case 1:
            j->energia+= 6;
            if (j->energia > j->energiaMax) {
                    j->energia = j->energiaMax; //Trava no teto máximo.
            }
            strcpy(j->mensagem, "Chama do Submundo! Combustível +6.");
            break;

        case 2:
            j->cristais++;
            j->energia-=3;
            if (j->energia < 0) {
                j->energia = 0;
            }
            snprintf(j->mensagem, TAM_MSG, "Pacto de Mefisto! +1 alma, mas -3 de combustível.");
             break;       
            
        case 3:
        if (j->cristais < j->minimoCristais) {
            j->cristais = j->minimoCristais; //Completa as almas exigidas para o final.
        }
        snprintf(j->mensagem, TAM_MSG, "Pacto com Galactus! Almas completas (%d/%d) — Vá para a saida!", j->cristais, j->minimoCristais);
        break;
        }
    
    *casa = '.';
    }
}

//Retorna 1 se o jogador estiver na casa de saida ('S'), ou 0 caso contrario.
int chegouNaSaida(Jogo *j) {
    return j->mapa[j->linhaJ][j->colunaJ] == 'S';
}

//Desenha a tela de fim de jogo.
void desenharFimDeJogo(Jogo *j, int resultado) {
    ClearBackground(RAYWHITE);

    const char *titulo;
    Color corTitulo;

    if (resultado == VITORIA) {
        titulo = "VITORIA - voce escapou com as almas!";
        corTitulo = DARKGREEN;
    } else if (resultado == DERROTA) {
        titulo = "DERROTA - seu combustivel acabou.";
        corTitulo = RED;
    } else {
        titulo = "DESISTENCIA - voce abandonou a expedicao.";
        corTitulo = BLUE;
    }

    DrawText(titulo, 30, 35, 22, corTitulo);

    DrawText(TextFormat("Almas coletadas: %d (minimo exigido: %d)",
             j->cristais, j->minimoCristais), 30, 90, 20, BLACK);
    DrawText(TextFormat("Turnos: %d", j->turnos), 30, 125, 20, BLACK);
    DrawText(TextFormat("Combustivel restante: %d", j->energia), 30, 160, 20, BLACK);

    DrawText("[R] Jogar novamente", 30, 225, 20, RED);
    DrawText("[Q] Sair", 280, 225, 20, RED);
}

//Aguarda R (para jogar de novo) ou Q (para sair), ignorando outras teclas.
int mostrarFimDeJogo(Jogo *j, int resultado) {
    int tecla;
    do {
        tecla = esperarTecla(j, 1, resultado);
    } while (tecla != KEY_R && tecla != KEY_Q);
    return tecla == KEY_R;
}