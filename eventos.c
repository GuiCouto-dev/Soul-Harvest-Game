#include <stdio.h>
#include "jogo.h"
#include <string.h>
#include "raylib.h"
#include <stdlib.h>

#define N 4 //"N" é o número de eventos aleatórios.

//Verifica e aplica o efeito da casa onde o jogador acabou de pisar.
void processarCasa(Jogo *j) {
    char *casa = &j->mapa[j->linhaJ][j->colunaJ];

    if(*casa == 'C') {
        j->cristais++;
        *casa = '.'; //Remove a alma da casa que o jogador acabou de pegar.
        snprintf(j->mensagem, TAM_MSG, "Voce coletou uma alma! (%d/%d)", j->cristais, j->minimoCristais); //Usei "snprintf" pois aceita colocar variável %d, já o strcpy só aceita mensagens fixas.
    
    } else if (*casa == 'R') {
        j->energia+=8;
        if (j->energia > j->energiaMax) {
            j->energia = j->energiaMax; //Trava no teto máximo.
        }
        *casa = '.'; //Remove a recuperação de energia da casa que o jogador acabou de pegar.
        strcpy(j->mensagem, "Fogo Infernal! Combustivel +8.");
    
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
            j->jogadorIntangivel = 1;
            strcpy(j->mensagem, "Pacto da intangibilidade! Agora é possível atravessar paredes.");
            break;

        case 2:
            j->cristais++;
            j->energia-=3;
            if (j->energia < 0) {
                j->energia = 0;
            }
            snprintf(j->mensagem, TAM_MSG, "Pacto de Mefisto! +1 alma, mas -3 de combustivel.");
             break;       
            
        case 3:
        invocaArmadilhas(j);
        snprintf(j->mensagem, TAM_MSG, "Armadilha! Boa sorte tentando escapar desta!");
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

    DrawText(TextFormat("Almas coletadas: %d (minimo exigido: %d)", j->cristais, j->minimoCristais), 30, 90, 20, BLACK);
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

void invocaArmadilhas(Jogo *j) {
    if (j->linhaJ > 0 && j->mapa[j->linhaJ - 1][j->colunaJ] == '.') // checa se a casa acima esta livre e dentro dos limites, se sim, coloca uma armadilha
        j->mapa[j->linhaJ - 1][j->colunaJ] = 'A';
    
    if (j->linhaJ < j->linhas - 1 && j->mapa[j->linhaJ + 1][j->colunaJ] == '.') // checa se a casa abaixo esta livre e dentro dos limites, se sim, coloca uma armadilha
        j->mapa[j->linhaJ + 1][j->colunaJ] = 'A';
    
    if (j->colunaJ > 0 && j->mapa[j->linhaJ][j->colunaJ - 1] == '.') // checa se a casa a esquerda esta livre e dentro dos limites, se sim, coloca uma armadilha
        j->mapa[j->linhaJ][j->colunaJ - 1] = 'A';
    
    if (j->colunaJ < j->colunas - 1 && j->mapa[j->linhaJ][j->colunaJ + 1] == '.') // checa se a casa a direita esta livre e dentro dos limites, se sim, coloca uma armadilha
        j->mapa[j->linhaJ][j->colunaJ + 1] = 'A';
    
}