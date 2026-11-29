// Colisão: itens/inimigos, Cristais e Energia, Vitória / Derrota
#include "jogo.h"


void coletarEnergia(Jogador *jogador)
{
    jogador->energia *= 2;
}

void coletarCristais(Jogador *jogador)
{
    jogador->cristais++;
}

void coletarArmadilha(Jogador *jogador)
{
    jogador->energia /=2;
}

void coletarEvento(Jogador *jogador)
{
    Vector2 posicao_inicial = {100,100};
    jogador->posicao = posicao_inicial;
}

void usarColetavel(Jogador *jogador, char mapa[][COLUNAS])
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
        coletarEnergia(jogador);
        mapa[linha_destino][coluna_destino] = '.';
        break;
    case 'C':
        coletarCristais(jogador);
        mapa[linha_destino][coluna_destino] = '.';
        break;
    case 'A':
        coletarArmadilha(jogador);
        mapa[linha_destino][coluna_destino] = '.';
        break;
    case 'P':
        mapa[linha_destino][coluna_destino] = '.';
        break;
    case 'E':
        coletarEvento(jogador);    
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

int verificarFim(Jogador *jogador, char mapa[][COLUNAS])
{
    
    if (encontraSaida(jogador, mapa))
    {
        if (jogador->cristais >= CRISTAIS_MIN && jogador->energia >= 0)
        {
            return VITORIA;
        }
        return DERROTA;
    }

    if (jogador->energia <= 0)
    {
        return DERROTA;
    }

    return ROLANDO;
}

void reiniciarJogo(Jogador *jogador, Jogo *jogo, char mapa[][COLUNAS])
{
    carregar_mapa(mapa);           // recarrega o mapa (do arquivo ou, se falhar, do criar_mapa)
    definirAviso(0.0f);            // apaga qualquer aviso de obstaculo que ainda estivesse na tela
    jogo->turno = 0;
    jogador->energia = ENERGIA_INICIAL;
    jogador->cristais = 0;
    jogador->angulo = 180;
    determinarPosicao(jogador, mapa); // põe o jogador de volta no 'P'
}
