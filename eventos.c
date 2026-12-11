// Colisão: itens/inimigos, Cristais e Energia, Vitória / Derrota
#include "jogo.h"


void coletarEnergia(Jogador *jogador, Jogo *jogo)
{
    jogador->energia *= 2;
    PlaySound(jogo->som_vida);
}

void coletarCristais(Jogador *jogador, Jogo *jogo)
{
    jogador->cristais++;
    PlaySound(jogo->som_evento);
}

void coletarArmadilha(Jogador *jogador, Jogo *jogo)
{
    jogador->energia /= 2;
    PlaySound(jogo->som_armadilha);
}

void coletarEvento(Jogador *jogador, Jogo *jogo)
{
    Vector2 posicao_inicial = {TILE * 2, TILE * 2};
    jogador->posicao = posicao_inicial;
    PlaySound(jogo->som_evento);
}

void usarColetavel(Jogador *jogador, Jogo *jogo, char mapa[][COLUNAS])
{
    int linha_destino, coluna_destino;
    char retorno_tile;
    Vector2 destino;
    destino = calcularDestino(jogador);
    linha_destino = (int)destino.y / TILE;
    coluna_destino = (int)destino.x / TILE;
    retorno_tile = consulta_tile(mapa, linha_destino, coluna_destino);
    switch (retorno_tile)
    {
    case 'R':
        mensagemDobraEnergia();
        coletarEnergia(jogador, jogo);
        mapa[linha_destino][coluna_destino] = '.';

        break;
    case 'C':
        coletarCristais(jogador, jogo);
        mapa[linha_destino][coluna_destino] = '.';
        break;
    case 'A':
        mensagemReduzEnergia();
        coletarArmadilha(jogador, jogo);
        mapa[linha_destino][coluna_destino] = '.';
        break;
    case 'P':
        mapa[linha_destino][coluna_destino] = '.';
        break;
    case 'E':
        coletarEvento(jogador, jogo);    
    mapa[linha_destino][coluna_destino] = '.';
        break;
    }
}

bool encontraSaida(Jogador *jogador, char mapa[][COLUNAS])
{
    int linha = (int)jogador->posicao.y / TILE;
    int coluna = (int)jogador->posicao.x / TILE;

    return consulta_tile(mapa, linha, coluna) == 'S';
}

static float tempoMensagemDobra = 0.0f; // quanto tempo falta para o aviso sumir 
static float tempoMensagemReduz = 0.0f;
 
// Essas funções ligam o aviso no case da função usarColetavel, isso que ativa a DesenhaMensagemDobraEnergia, no final da main, porque "liga" o static tempoMensagemDobra
void mensagemDobraEnergia(void) {
    tempoMensagemDobra = 0.5f;
}
void mensagemReduzEnergia(void) {
    tempoMensagemReduz = 0.5f;
}

void DesenhaMensagemDobraEnergia (void) {
    if (tempoMensagemDobra <= 0.0f)
        return;
 
    tempoMensagemDobra -= GetFrameTime(); //funciona um cronometro de parada

        int largura = GetScreenWidth();
        int altura = GetScreenHeight();
 
        Color corTema = DARKGREEN;
    
        const char *titulo;
        const char *motivo;

        titulo = TextFormat("Se deu bem!");
        motivo = TextFormat("Energia dobrada!");

        // escurece o jogo atrás do painel
        //DrawRectangle(posX, posY, width, height, color)
        DrawRectangle(0, 0, largura, altura, Fade(BLACK, 0.6f));
 
       // painel claro com cantos arredondados
       Rectangle painel = {largura * 0.15f, altura * 0.15f, largura * 0.70f, altura * 0.50f};
       DrawRectangleRounded(painel, 0.08f, 12, RAYWHITE);
       // DrawRectangleRounded((Rectangle){ posX, posY, width, height }, arredondamento, segments, color)
 
       // título e linha colorida embaixo
       // DrawText(texto, posX, posY, tamanhoFonte, cor)
       DrawText(titulo, largura / 2 - MeasureText(titulo, 60) / 2, (int)painel.y + 40, 60, corTema);
       DrawRectangle((int)painel.x + 60, (int)painel.y + 120, (int)painel.width - 120, 4, corTema);
 
       // motivo e resumo
       DrawText(motivo, largura / 2 - MeasureText(motivo, 24) / 2, (int)painel.y + 150, 24, DARKGRAY);
       }


void DesenhaMensagemReduzEnergia(void) {
    if (tempoMensagemReduz <= 0.0f)
        return;
 
    tempoMensagemReduz -= GetFrameTime(); //funciona um cronometro de parada

    int largura = GetScreenWidth();
    int altura = GetScreenHeight();
 
    Color corTema = RED;
    
    const char *titulo;
    const char *motivo;
    
        titulo = TextFormat("Se deu mal!");
        motivo = TextFormat("Energia caiu pela metade! Evite as barbatanas");

            // escurece o jogo atrás do painel
    //DrawRectangle(posX, posY, width, height, color)
    DrawRectangle(0, 0, largura, altura, Fade(BLACK, 0.6f));
    
    // painel claro com cantos arredondados
    Rectangle painel = {largura * 0.15f, altura * 0.15f, largura * 0.70f, altura * 0.50f};
    DrawRectangleRounded(painel, 0.08f, 12, RAYWHITE);
    // DrawRectangleRounded((Rectangle){ posX, posY, width, height }, arredondamento, segments, color)
 
    // título e linha colorida embaixo
    // DrawText(texto, posX, posY, tamanhoFonte, cor)
    DrawText(titulo, largura / 2 - MeasureText(titulo, 60) / 2, (int)painel.y + 40, 60, corTema);
    DrawRectangle((int)painel.x + 60, (int)painel.y + 120, (int)painel.width - 120, 4, corTema);
 
    // motivo e resumo
    DrawText(motivo, largura / 2 - MeasureText(motivo, 24) / 2, (int)painel.y + 150, 24, DARKGRAY);
    
}

int verificarFim(Jogador *jogador, char mapa[][COLUNAS])
{
    
    if (encontraSaida(jogador, mapa))
    {
        if (jogador->cristais >= CRISTAIS_MIN && jogador->energia >= 0)
        {
            return VITORIA;
        }
        else if(jogador->cristais <= CRISTAIS_MIN && jogador->energia >= 0) {
        return ROLANDO;
        }
        else {
            return DERROTA;
        }

    }

    if (jogador->energia <= 0)
    {
        return DERROTA;
    }

    return ROLANDO;
}

void saidaSemCristais(Jogador *jogador, char mapa[][COLUNAS]) {
    
    int largura = GetScreenWidth();
    int altura = GetScreenHeight();
 
    Color corTema = DARKBLUE;
    
    const char *titulo = TextFormat("Continue jogando!");
    const char *motivo = TextFormat("Voce precisa de pelo menos %d ovos.", CRISTAIS_MIN);

    if(encontraSaida(jogador, mapa) && jogador->cristais <= CRISTAIS_MIN && jogador->energia >= 0) {

     // escurece o jogo atrás do painel
    //DrawRectangle(posX, posY, width, height, color)
    DrawRectangle(0, 0, largura, altura, Fade(BLACK, 0.6f));
    // Rectange retangulo = {posX, posY, largura, altura}
    // painel claro com cantos arredondados
    Rectangle painel = {largura * 0.15f, altura * 0.15f, largura * 0.70f, altura * 0.50f};
    DrawRectangleRounded(painel, 0.08f, 12, RAYWHITE);
    // DrawRectangleRounded((Rectangle){ posX, posY, width, height }, arredondamento, segments, color)
 
    // título e linha colorida embaixo
    // DrawText(texto, posX, posY, tamanhoFonte, cor)
    DrawText(titulo, largura / 2 - MeasureText(titulo, 60) / 2, (int)painel.y + 40, 60, corTema);
    DrawRectangle((int)painel.x + 60, (int)painel.y + 120, (int)painel.width - 120, 4, corTema);
    
    // motivo e resumo
    DrawText(motivo, largura / 2 - MeasureText(motivo, 24) / 2, (int)painel.y + 150, 24, DARKGRAY);
    }
}

void reiniciarJogo(Jogador *jogador, Jogo *jogo, char mapa[][COLUNAS])
{
    carregar_mapa(mapa, jogo, jogador);           // recarrega o mapa (do arquivo ou, se falhar, do criar_mapa)
    definirAviso(0.0f);            // apaga qualquer aviso de obstaculo que ainda estivesse na tela
    jogo->turno = 0;
    jogador->energia = ENERGIA_INICIAL;
    jogador->cristais = 0;
    jogador->angulo = 180;
    determinarPosicao(jogador, mapa); // põe o jogador de volta no 'P'
}
