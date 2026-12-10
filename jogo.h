#ifndef JOGO_H
#define JOGO_H

#include <stdbool.h>
#include "raylib.h"

// def. mapa:
#define LINHAS 8
#define COLUNAS 16
#define CRISTAIS_INICIAL 5
#define ENERGIA_INICIAL 35
#define TILE 50
#define TAM_MSG 80
#define ARQUIVO_MAPA "assets/maps/mapa.txt"

// def. eventos
#define CRISTAIS_MIN 3
#define ROLANDO 0
#define VITORIA 1
#define DERROTA 2
#define DESISTIR 3
#define ENCERRAR 4

// def. audio
#define TOCA 0
#define NAO_TOCA 1 

typedef struct
{
    Music musica;
    Sound som_obstaculo;
    Sound som_armadilha;
    Sound som_vida;
    Sound som_evento;
    Sound som_derrota;
    Sound som_vitoria;
    int turno;
    int linhas, colunas;
    int min_cristais;
} Jogo;

typedef struct
{
    Vector2 posicao;
    int energia;
    int cristais;
    float angulo; // angulo da rotacao
} Jogador;

// map

typedef struct
{
    Texture2D imagemFundo;
    Texture2D texturaChao;
    Texture2D texturaEvento;
    Texture2D texturaCristal;
    Texture2D texturaParede;
    Texture2D texturaBorda;
    Texture2D texturaArmadilha;
    Texture2D texturaSaida;
    Texture2D texturaJogador;
    Texture2D texturaEnergia;
} Textura;

void carregarTexturas(Textura *textura);
void descarregarTexturas(Textura *textura);
int leitura_arq(char mapa[][COLUNAS], const char *nome_arquivo, Jogo *jogo, Jogador *jogador); // le o mapa de um .txt (1 = ok, 0 = erro)
int carregar_mapa(char mapa[][COLUNAS], Jogo *jogo, Jogador *jogador);
char consulta_tile(char mapa[][COLUNAS], int linha, int coluna);
int verificar_mapa(char mapa[][COLUNAS]); // verifica se o mapa é válido (1 = ok, 0 = invalido)
void desenha_mapa(char mapa[][COLUNAS], Textura *textura);

// player

void atualizarPosicao(Jogador *jogador, Jogo *jogo, char mapa[][COLUNAS]);
Vector2 calcularDestino(Jogador *jogador);
bool testarMovimento();
void desenharJogador(Jogador *jogador, Textura *textura);
void determinarPosicao(Jogador *jogador, char mapa[][COLUNAS]);

// eventos

void coletarEnergia(Jogador *jogador, Jogo *jogo); // *
void usarColetavel(Jogador *jogador, Jogo *jogo, char mapa[][COLUNAS]);
void coletarCristais(Jogador *jogador, Jogo *jogo);                     //*
void coletarArmadilha(Jogador *jogador, Jogo *jogo);                    // *
void coletarEvento(Jogador *jogador, Jogo *jogo);                       // *
int verificarFim(Jogador *jogador, char mapa[][COLUNAS]);               // *
bool encontraSaida(Jogador *jogador, char mapa[][COLUNAS]);             // *
void reiniciarJogo(Jogador *jogador, Jogo *jogo, char mapa[][COLUNAS]); 
void saidaSemCristais(Jogador *jogador, char mapa[][COLUNAS]);
void mensagemDobraEnergia(void);
void mensagemReduzEnergia(void);
void DesenhaMensagemDobraEnergia(void);
void DesenhaMensagemReduzEnergia(void);

// game
void desenharHUD(Jogador *jogador, Jogo *jogo, Textura *textura);
void desenharTelaFinal(Jogador *jogador, Jogo *jogo, int estado);
void definirAviso(float segundos); // liga o aviso de obstaculo (0 desliga)
void avisoBateObstaculo(void);     // desenha o aviso enquanto o tempo nao acabar

// audio
void tocarMusica(Jogo *jogo, int *estado);
void tocarEfeitos(Jogo *jogo, int *estado, int *n);
void carregarAudio(Jogo *jogo);
void descarregarAudio(Jogo *jogo);
#endif