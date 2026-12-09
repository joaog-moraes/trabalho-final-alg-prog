// Inicialização da Raylib e Loop Principal

#include <stdio.h>
#include "jogo.h"

// Inicialização da Raylib e Loop Principal

int main()
{
    // Define as constantes de largura e altura da tela
    const int screenWidht = 800;
    const int screenHeight =650;

    Jogador jogador; // Definição de jogador
    Textura textura; // Definição textura
    Jogo jogo;       // Definicao do jogo
    
    printf("Mapa modelo: \n");
    char mapa[LINHAS][COLUNAS];
    if (!carregar_mapa(mapa))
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

    jogo.turno = 0;
    jogador.energia = ENERGIA_INICIAL;
    jogador.cristais = 0;
    jogador.angulo = 180;
    
    InitWindow(screenWidht, screenHeight, "Expedicao na ilha dos patos");
    
    SetTargetFPS(60);
    
    textura.texturaJogador = LoadTexture("assets/sprites/pato-jogador.png");
    textura.texturaChao = LoadTexture("assets/sprites/agua-chao.png");
    textura.texturaParede = LoadTexture("assets/sprites/areia-parede.png");
    textura.texturaCristal = LoadTexture("assets/sprites/ovo-cristal-transparente.png");
    textura.texturaEvento = LoadTexture("assets/sprites/bola-evento.png");
    textura.texturaArmadilha = LoadTexture("assets/sprites/barbatana-armadilha.png");
    textura.texturaEnergia = LoadTexture("assets/sprites/peixe-energia.png");
    textura.texturaSaida = LoadTexture("assets/sprites/boia-saida.png");


    int estado = ROLANDO;
    while (!WindowShouldClose() && estado != ENCERRAR)
{
    if(IsKeyPressed(KEY_Q)){

        estado = DESISTIR;
    }
    if(IsKeyPressed(KEY_G)){

        estado = ENCERRAR;
    }
    if (estado == ROLANDO)
    {
        determinarPosicao(&jogador, mapa);
        usarColetavel(&jogador, mapa);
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
    desenharHUD(&jogador, &jogo);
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
   
    UnloadTexture(textura.texturaJogador);
    UnloadTexture(textura.texturaChao);
    UnloadTexture(textura.texturaParede);
    UnloadTexture(textura.texturaCristal);
    UnloadTexture(textura.texturaEvento);
    UnloadTexture(textura.texturaArmadilha);
    UnloadTexture(textura.texturaSaida);
    CloseWindow();
    return 0;
}
