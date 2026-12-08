#ifndef JOGO_H
#define JOGO_H
#define MAX_LINHAS 20
#define MAX_COLUNAS 40
#define TAM_MSG 80

#include "raylib.h"

/* resultado da partida */
#define EM_ANDAMENTO 0
#define VITORIA 1
#define DERROTA 2
#define DESISTENCIA 3



typedef struct {
char mapa[MAX_LINHAS][MAX_COLUNAS];
int linhas, colunas; /* dimensoes lidas do arquivo */
int linhaJ, colunaJ; /* posicao atual do jogador */
int energia; /* energia inicial vem do arquivo */
int energiaMax; /*Guarda o teto máximo lido do arquivo.*/
int minimoCristais; /* lido do arquivo */
int cristais, turnos;
int jogadorIntangivel; /* 0 = normal, 1 = atravessa paredes */
char mensagem[TAM_MSG]; /* ultima mensagem mostrada na tela */
Texture2D texJogador;
Texture2D texChao;
Texture2D texParede;
Texture2D texAlma;
Texture2D texSaida; 
Texture2D texEvento;
Texture2D texArmadilha;
Texture2D texRecuperacao;
} Jogo;


/* mapa.c */
int carregarMapa(const char *nomeArquivo, Jogo *j); /* 1 = ok, 0 = erro */
int telaCabe(Jogo *j); /* ncurses: 1 se mapa + painel cabem */
void desenharJogo(Jogo *j);
int movimentoValido(Jogo *j, int comando);
int larguraJanela(Jogo *j);
int alturaJanela(Jogo *j);
void desenharSprite(Texture2D tex, int x, int y, Color corReserva);

/* jogador.c */
void moverJogador(int *linha, int *coluna, int comando);
int esperarTecla(Jogo *j, int telaFinal, int resultado);


/* eventos.c */
void processarCasa(Jogo *j); /* cristal/evento; atualiza mensagem */
int chegouNaSaida(Jogo *j);
int mostrarFimDeJogo(Jogo *j, int resultado);
void desenharFimDeJogo(Jogo *j, int resultado); //Desenha a tela de fim de jogo.
void invocaArmadilhas(Jogo *j); // invoca armadilhas ao redor do jogador no evento aleatorio
#endif