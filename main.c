// Inicialização da Raylib e Loop Principal

#include <stdio.h>
#include "jogo.h"

// Inicialização da Raylib e Loop Principal

int main()
{
    // Define as constantes de largura e altura da tela
    const int screenWidht = 800;
    const int screenHeight = 650;
    
    Jogador jogador; // Definição de jogador
    Textura textura; // Definição textura
    Jogo jogo;       // Definicao do jogo
    
    int estado = ROLANDO;
    int tocar = TOCA;
    
    jogo.turno = 0;
    jogador.angulo = 180;
    jogador.cristais = 0;
    
    printf("Mapa modelo: \n");

    char mapa[LINHAS][COLUNAS];

    if (!carregar_mapa(mapa, &jogo, &jogador))
    {
        printf("Erro: nao foi possivel carregar o mapa. Encerrando.\n");
        return 1;
    }
    for (int i = 0; i < LINHAS; i++)
    {
        for (int j = 0; j < COLUNAS; j++)
        {
            printf("%c", mapa[i][j]);
        }
        printf("\n");
    }

    InitWindow(screenWidht, screenHeight, "Expedicao na ilha dos patos");
    
    InitAudioDevice();
    
    SetTargetFPS(60);

    carregarTexturas(&textura);
    carregarAudio(&jogo);

    while (!WindowShouldClose() && estado != ENCERRAR)
    {
        tocarMusica(&jogo, &estado);
        tocarEfeitos(&jogo, &estado, &tocar);
        if (IsKeyPressed(KEY_Q))
        {
            estado = DESISTIR;
        }
        if (IsKeyPressed(KEY_G))
        {
            estado = ENCERRAR;
        }
        if (estado == ROLANDO)
        {
            determinarPosicao(&jogador, mapa);
            usarColetavel(&jogador, &jogo, mapa);
            atualizarPosicao(&jogador, &jogo, mapa);
            estado = verificarFim(&jogador, mapa);
        }
        else
        {
            if (IsKeyPressed(KEY_R))
            {
                reiniciarJogo(&jogador, &jogo, mapa);
                estado = ROLANDO;
            }
        }
        
        BeginDrawing();
        ClearBackground(WHITE);

        desenha_mapa(mapa, &textura);
        desenharHUD(&jogador, &jogo, &textura);
        desenharJogador(&jogador, &textura);

        if (estado != ROLANDO)
        {
            desenharTelaFinal(&jogador, &jogo, estado); // por último, para ficar por cima
        }
        else
        {
            saidaSemCristais(&jogador, mapa);
            avisoBateObstaculo(); // aviso de obstaculo, só durante o jogo
            DesenhaMensagemDobraEnergia();
            DesenhaMensagemReduzEnergia();
        }
        EndDrawing();
    }
    
    descarregarAudio(&jogo);
    descarregarTexturas(&textura);

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
