// Máquina de estados, menu, HUD e placar
#include "jogo.h"

void desenharHUD(Jogador *jogador, Jogo *jogo, Textura *textura)
{
    // DrawText(texto, posX, posY, tamanhoFonte, cor);
    DrawTexture(textura->imagemFundo, 0, TILE * 8, WHITE);
    DrawText(TextFormat("Energia: %d", jogador->energia), TILE / 4.0 + 2, 8.5 * TILE + 2, TILE / 1.25, DARKGRAY);
    DrawText(TextFormat("Ovos: %d/%d", jogador->cristais, CRISTAIS_INICIAL), TILE / 4.0 + 2, 9.5 * TILE + 2, TILE / 1.25, DARKGRAY);
    DrawText(TextFormat("Turno: %d", jogo->turno), TILE / 4.0 + 2, 10.5 * TILE + 2, TILE / 1.25, DARKGRAY);
    DrawText(TextFormat("Desistir: pressione Q"), TILE / 4.0 + 2, 11.5 * TILE + 2, TILE / 1.25, DARKGRAY);
    DrawText(TextFormat("Energia: %d", jogador->energia), TILE / 4.0, 8.5 * TILE, TILE / 1.25, WHITE);
    DrawText(TextFormat("Ovos: %d/%d", jogador->cristais, CRISTAIS_INICIAL), TILE / 4.0, 9.5 * TILE, TILE / 1.25, WHITE);
    DrawText(TextFormat("Turno: %d", jogo->turno), TILE / 4.0, 10.5 * TILE, TILE / 1.25, WHITE);
    DrawText(TextFormat("Desistir: pressione Q"), TILE / 4.0, 11.5 * TILE, TILE / 1.25, RED);
}

static float tempoAviso = 0.0f; // quanto tempo falta para o aviso sumir

// Liga o aviso por "segundos" segundos (chame com 0 para desligar)
void definirAviso(float segundos)
{
    tempoAviso = segundos;
}

// Desenha o aviso de obstaculo enquanto ainda houver tempo
void avisoBateObstaculo(void)
{
    if (tempoAviso <= 0.0f)
        return;

    tempoAviso -= GetFrameTime(); // funciona um cronometro de parada

    int largura = GetScreenWidth();
    int altura = GetScreenHeight();

    const char *titulo = "Obstaculo!";
    const char *motivo1 = "Voce nao pode atravessar obstaculos!";
    const char *motivo2 = "Tente outro caminho.";

    // escurece o jogo atrás do painel
    DrawRectangle(0, 0, largura, altura, Fade(BLACK, 0.6f));

    // painel claro com cantos arredondados
    Rectangle painel = {largura * 0.15f, altura * 0.25f, largura * 0.70f, altura * 0.50f};
    DrawRectangleRounded(painel, 0.08f, 12, RAYWHITE);

    // título e linha embaixo
    DrawText(titulo, largura / 2 - MeasureText(titulo, 60) / 2, (int)painel.y + 40, 60, BLACK);
    DrawRectangle((int)painel.x + 60, (int)painel.y + 120, (int)painel.width - 120, 4, BLACK);

    // motivo
    DrawText(motivo1, largura / 2 - MeasureText(motivo1, 24) / 2, (int)painel.y + 150, 24, DARKGRAY);
    DrawText(motivo2, largura / 2 - MeasureText(motivo2, 24) / 2, (int)painel.y + 190, 24, DARKGRAY);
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
        motivo = "Voce escapou da ilha com os ovos!";
    }
    else if (jogador->energia <= 0)
    {
        motivo = "Sua energia acabou.";
    }
    else if (estado == DESISTIR)
    {
        motivo = "Voce desistiu do jogo.";
    }

    // escurece o jogo atrás do painel
    // DrawRectangle(posX, posY, width, height, color)
    DrawRectangle(0, 0, largura, altura, Fade(BLACK, 0.6f));

    // painel claro com cantos arredondados
    Rectangle painel = {largura * 0.15f, altura * 0.15f, largura * 0.70f, altura * 0.70f};
    DrawRectangleRounded(painel, 0.08f, 12, RAYWHITE);
    // DrawRectangleRounded((Rectangle){ posX, posY, width, height }, arredondamento, segments, color)

    // título e linha colorida embaixo
    // DrawText(texto, posX, posY, tamanhoFonte, cor)
    DrawText(titulo, largura / 2 - MeasureText(titulo, 60) / 2, (int)painel.y + 40, 60, corTema);
    DrawRectangle((int)painel.x + 60, (int)painel.y + 120, (int)painel.width - 120, 4, corTema);

    // motivo e resumo
    DrawText(motivo, largura / 2 - MeasureText(motivo, 24) / 2, (int)painel.y + 150, 24, DARKGRAY);

    const char *resumo = TextFormat("Ovos: %d/%d   Energia: %d   Turnos: %d",
                                    jogador->cristais, CRISTAIS_INICIAL, jogador->energia, jogo->turno);
    DrawText(resumo, largura / 2 - MeasureText(resumo, 22) / 2, (int)painel.y + 195, 22, GRAY);

    // opções
    const char *op1 = "R - Jogar de novo";
    const char *op2 = "G - Encerrar o jogo";
    DrawText(op1, largura / 2 - MeasureText(op1, 28) / 2, (int)painel.y + 280, 28, corTema);
    DrawText(op2, largura / 2 - MeasureText(op2, 28) / 2, (int)painel.y + 325, 28, DARKGRAY);
}

void descarregarAudio(Jogo *jogo){
    UnloadMusicStream(jogo->musica);
    UnloadSound(jogo->som_armadilha);
    UnloadSound(jogo->som_derrota);
    UnloadSound(jogo->som_evento);
    UnloadSound(jogo->som_vida);
    UnloadSound(jogo->som_vitoria);
}