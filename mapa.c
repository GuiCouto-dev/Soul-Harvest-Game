#include <stdio.h>
#include <string.h>
#include "jogo.h"
#include "raylib.h"

//defines para calcular o tamanho da janela do jogo (TAM_CASA é o tamanho das casas do jogo e altura é do painel superior (HUD))
#define TAM_CASA 40
#define ALTURA_PAINEL 70

//Função para verificar se o símbolo lido do mapa é valido.
int simboloValido(char c) {
    return (c == '#' || c == '.' || c == 'P' || c == 'S' || c == 'C' || c == 'R' || c == 'E' || c == 'A');
}


int carregarMapa(const char *nomeArquivo, Jogo *j) {
    FILE *arquivo = fopen(nomeArquivo, "r");

//Verifica se o mapa abriu.
    if (arquivo == NULL) {
        strcpy(j->mensagem, "Erro ao abrir o arquivo do mapa!");
        return 0;
    }

//Variaveis do jogo e contadores.
int qtdP = 0;
int qtdS= 0;
int i, k;
int totalCristais = 0;
j->cristais = 0;
j->turnos = 0;

//Lê as dimensões do mapa (linhas e colunas) e a energia e o minimo de Cristais do mapa1.txt.
    if (fscanf(arquivo, "%d %d %d %d ", &j->linhas, &j->colunas, &j->energia, &j->minimoCristais) != 4) {
        strcpy(j->mensagem, "Erro ao ler as dimensões do mapa, energia e o mínimo de cristais!");
        fclose(arquivo);
        return 0;
    }

    j->energiaMax = j->energia; //Define a energia inicial como o teto máximo.

//Verifica se as dimensões do mapa estão dentro do padrão estabelecido.
    if (j->linhas < 1 || j->linhas > MAX_LINHAS || j->colunas < 1 || j->colunas > MAX_COLUNAS) {
        strcpy(j->mensagem, "Dimensoes do mapa invalidas!");
        fclose(arquivo);
        return 0;
    }

//Verifica se a quantidade de energia é valida.
if(j->energia <= 0) {
    strcpy(j->mensagem, "Quantidade de energia invalida!");
    fclose(arquivo);
    return 0;
}

//Verifica se o minimo de cristais é valido.
if(j->minimoCristais < 0) {
    strcpy(j->mensagem, "Minimo de cristais invalido!");
    fclose(arquivo);
    return 0;
}

//Leitura do mapa:
    for(i = 0; i < j->linhas; i++) {
        for(k = 0; k < j->colunas; k++) {
            if(fscanf(arquivo, " %c", &j->mapa[i][k]) != 1) {
                strcpy(j->mensagem, "Erro ao ler o mapa!");
                fclose(arquivo);
                return 0;
            }
        
        //Recusa símbolos desconhecidos.
        if (!simboloValido(j->mapa[i][k])) {
           strcpy(j->mensagem, "Simbolo desconhecido encontrado no mapa!");
            fclose(arquivo);
            return 0;
        }
        
        //Guarda a posição do jogador.
        if (j->mapa[i][k] == 'P') {
            qtdP++;
            j->linhaJ = i;
            j->colunaJ = k;
            j->mapa[i][k] = '.'; //Limpa a casa do jogador, já que ele se move e não fica parado.
            }
        else {
            if (j->mapa[i][k] == 'S') qtdS++;
            if (j->mapa[i][k] == 'C') totalCristais++;
            }
        }
    }

//Verifica se há apenas um jogador no mapa.
if (qtdP != 1) {
    strcpy(j->mensagem, "O mapa deve ter exatamente um jogador!");
    fclose(arquivo);
    return 0;
}

//Verifica se há apenas uma saida no mapa.
if (qtdS != 1) {
    strcpy(j->mensagem, "O mapa deve ter exatamente uma saida!");
    fclose(arquivo);
    return 0;
}

//Recusa se o minimo de cristais for maior que o total disponível no mapa.
if (j->minimoCristais > totalCristais) {
    strcpy(j->mensagem, "Minimo de cristais maior que o total do mapa!");
    fclose(arquivo);
    return 0;
}
    
fclose(arquivo);
return 1;
}

//Calcula a largura da janela com base nas colunas do mapa.
int larguraJanela(Jogo *j) {
    int larguraMapa = j->colunas * TAM_CASA;
    if (larguraMapa < 480) {
        return 480;
    } else {
        return larguraMapa;
    }
}

//Calcula a altura total da janela somando o espaço do mapa e a área do painel superior (HUD).
int alturaJanela(Jogo *j) {
    return j->linhas * TAM_CASA + ALTURA_PAINEL;
}

int telaCabe(Jogo *j) {
    int monitor = GetCurrentMonitor();
    return (larguraJanela(j) <= GetMonitorWidth(monitor) && alturaJanela(j) <= GetMonitorHeight(monitor));
}

//Função auxiliar para desenhar qualquer textura ajustada ao tamanho de uma casa e deixar o laço de desenhar a grade do mapa mais legível.
void desenharSprite(Texture2D tex, int x, int y, Color corReserva) {
    if (tex.id > 0) {
        Rectangle origem = { 0, 0, (float)tex.width, (float)tex.height };
        Rectangle destino = { (float)x, (float)y, (float)TAM_CASA, (float)TAM_CASA };
        Vector2 pivo = { 0, 0 };
        DrawTexturePro(tex, origem, destino, pivo, 0.0f, WHITE);
    } else {
        //Caso o arquivo .png não seja encontrado, desenha um quadrado colorido no lugar.
        DrawRectangle(x, y, TAM_CASA - 1, TAM_CASA - 1, corReserva);
    }
}

void desenharJogo(Jogo *j) {
    ClearBackground(RAYWHITE);

    //Painel superior (HUD).
    DrawText(TextFormat("Combustível: %d  |  Almas: %d/%d  |  Turnos: %d", j->energia, j->cristais, j->minimoCristais, j->turnos), 10, 12, 18, DARKGRAY);

    //Mensagens de feedback (ex: "Movimento invalido!")
    if (j->mensagem[0] != '\0') {
        DrawText(j->mensagem, 10, 40, 18, MAROON);
    }

    //Desenha a grade do mapa.
    for (int i = 0; i < j->linhas; i++) {
        for (int k = 0; k < j->colunas; k++) {
            int x = k * TAM_CASA;
            int y = i * TAM_CASA + ALTURA_PAINEL;
            char c = j->mapa[i][k];

            if (c == '#') {
                desenharSprite(j->texParede, x, y, DARKGRAY);
            } else if (c == 'C') {
                desenharSprite(j->texAlma, x, y, SKYBLUE);
            } else if (c == 'S') {
                desenharSprite(j->texSaida, x, y, GREEN);
            } else if (c == 'A') {
                desenharSprite(j->texArmadilha, x, y, BLUE);
            } else if (c == 'R') {
                desenharSprite(j->texRecuperacao, x, y, DARKGREEN);
            } else if (c == 'E') {
                desenharSprite(j->texEvento, x, y, BLACK);
            } else {
                //Para '.' e qualquer outra casa transitável, desenha o chão.
                desenharSprite(j->texChao, x, y, LIGHTGRAY);
            }

            //Desenha o jogador por cima da casa atual (linhaJ, colunaJ).
            if (i == j->linhaJ && k == j->colunaJ) {
                if (j->texJogador.id > 0) {
                    desenharSprite(j->texJogador, x, y, BLUE);
                } else {
                    DrawCircle(x + TAM_CASA / 2, y + TAM_CASA / 2, TAM_CASA / 3, BLUE);
                }
            }
        }
    }
}

int movimentoValido(Jogo *j, int comando) {
    int x=0;
    if(j->jogadorIntangivel == 0){ // se o jogador nao estiver intangivel, checa paredes
        switch (comando) {
            case 'w': // se o comando for para cima, checa a linha acima do jogador
            case 'W':
                if (j->mapa[j->linhaJ-1][j->colunaJ] != '#') // retorna true ou false, false se o char na posicao acima for igual a #
                    x=1;
                break;
            case 's': // se o comando for para baixo, checa a linha abaixo do jogador
            case 'S':
                if (j->mapa[j->linhaJ+1][j->colunaJ] != '#')
                    x=1;
                break;
            case 'a': // se o comando for para esquerda, checa a coluna a esquerda do jogador
            case 'A':
                if (j->mapa[j->linhaJ][j->colunaJ-1] != '#')
                    x=1;
                break;
            case 'd': // se o comando for para direita, checa a coluna a direita
            case 'D':
                if (j->mapa[j->linhaJ][j->colunaJ+1] != '#')
                    x=1;
                break;
        }
    } else {
        switch (comando) { // se o jogador estiver intangivel, checa somente os limites do mapa
            case 'w': // se o comando for para cima, checa a linha acima do jogador
            case 'W':
                if ((j->linhaJ)-1 != 0) // se o comando for para cima, checa a linha acima do jogador, se nao for o limite do mapa, devolve 1
                    x=1;
                break;
            case 's': // se o comando for para baixo, 
            case 'S':
                if ((j->linhaJ)+1 != (j->linhas)-1) // se o comando for para baixo, checa a linha abaixo do jogador, se nao for o limite do mapa, devolve 1
                    x=1;
                break;
            case 'a': 
            case 'A':
                if ((j->colunaJ)-1 != 0) // se o comando for para esquerda, checa a coluna a esquerda do jogador, se nao for o limite do mapa, devolve 1
                    x=1;
                break;
            case 'd': 
            case 'D':
                if ((j->colunaJ)+1 != (j->colunas)-1) // se o comando for para direita, checa a coluna a direita do jogador, se nao for o limite do mapa, devolve 1
                    x=1;
                break;
        }
    }
    return x;
}