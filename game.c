//Máquina de estados, menu, HUD e placar
#include "jogo.h"

void desenharHUD(Jogador *jogador, Jogo *jogo)
{
    const float tempo;
    char * mensagem[TAM_MSG];
    
    DrawText(TextFormat("Energia: %d", jogador->energia), TILE / 4.0, 8.5 * TILE, TILE / 1.25, GREEN);
    DrawText(TextFormat("Ovos: %d/%d", jogador->cristais, CRISTAIS_INICIAL), TILE / 4.0, 9.5 * TILE, TILE/1.25, YELLOW);
    DrawText(TextFormat("Turno: %d", jogo->turno), TILE / 4.0,  10.5 * TILE, TILE/1.25, BLACK);
    DrawText(TextFormat("Desistir: pressione Q"), TILE / 4.0,  11.5 * TILE, TILE/1.25, RED);
}



void desenharTelaFinal(Jogador *jogador, Jogo *jogo, int estado)
{
    int largura = GetScreenWidth();
    int altura = GetScreenHeight();

    Color corTema = (estado == VITORIA) ? DARKGREEN : MAROON;
    const char *titulo = (estado == VITORIA) ? "VOCE VENCEU!" : "GAME OVER";
    const char *motivo;

    if (estado == VITORIA)
    {
        motivo = "Voce escapou da ilha com os cristais!";
    }
    else if (jogador->energia <= 0)
    {
        motivo = "Sua energia acabou.";
    }
    else
    {
        motivo = TextFormat("Voce precisava de pelo menos %d cristais.", CRISTAIS_MIN);
    }

    // escurece o jogo atrás do painel
    DrawRectangle(0, 0, largura, altura, Fade(BLACK, 0.6f));

    // painel claro com cantos arredondados
    Rectangle painel = {largura * 0.15f, altura * 0.15f, largura * 0.70f, altura * 0.70f};
    DrawRectangleRounded(painel, 0.08f, 12, RAYWHITE);

    // título e linha colorida embaixo
    DrawText(titulo, largura / 2 - MeasureText(titulo, 60) / 2, (int)painel.y + 40, 60, corTema);
    DrawRectangle((int)painel.x + 60, (int)painel.y + 120, (int)painel.width - 120, 4, corTema);

    // motivo e resumo
    DrawText(motivo, largura / 2 - MeasureText(motivo, 24) / 2, (int)painel.y + 150, 24, DARKGRAY);

    const char *resumo = TextFormat("Cristais: %d/%d   Energia: %d   Turnos: %d",
                                    jogador->cristais, CRISTAIS_INICIAL, jogador->energia, jogo->turno);
    DrawText(resumo, largura / 2 - MeasureText(resumo, 22) / 2, (int)painel.y + 195, 22, GRAY);

    // opções
    const char *op1 = "ENTER - Jogar de novo";
    const char *op2 = "Q - Sair";
    DrawText(op1, largura / 2 - MeasureText(op1, 28) / 2, (int)painel.y + 280, 28, corTema);
    DrawText(op2, largura / 2 - MeasureText(op2, 28) / 2, (int)painel.y + 325, 28, DARKGRAY);
}

