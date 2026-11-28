#include <stdio.h>
#include <string.h>
#include "jogo.h"

//Para remover o \r\n de arquivos editados no windows.
linha[strcspn(linha, "\r\n")] = '\0';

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
        strcpy(j->mensagem, "Erro ao ler o arquivo do mapa!");
        fclose(arquivo);
        return 0;
    }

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
        if (!simboloValido(c)) {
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
            if (c == 'S') qtdS++;
            if (c == 'C') totalCristais++;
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