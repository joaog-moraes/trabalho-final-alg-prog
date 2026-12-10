#include <stdio.h>
#include "jogo.h"
#include "raylib.h"

int leitura_arq(char mapa[][COLUNAS], const char *nome_arquivo, Jogo *jogo, Jogador *jogador)
{
    FILE *arq;
    char texto[64]; // guarda uma linha do arquivo por vez
    int i, j;

    arq = fopen(nome_arquivo, "r");
    if (arq == NULL)
    {
        printf("Nao foi possivel abrir o arquivo %s.\n", nome_arquivo);
        return 0;
    }

    // le as dimensoes do mapa (1a linha do arquivo)
    if (fscanf(arq, "%d %d", &jogo->linhas, &jogo->colunas) != 2)
    {
        printf("Arquivo %s: primeira linha invalida (esperado: linhas colunas).\n", nome_arquivo);
        fclose(arq);
        return 0;
    }

    if (jogo->linhas != LINHAS || jogo->colunas != COLUNAS)
    {
        printf("Arquivo %s: tamanho %dx%d, mas o jogo espera %dx%d.\n",
               nome_arquivo, jogo->linhas, jogo->colunas, LINHAS, COLUNAS);
        fclose(arq);
        return 0;
    }

    // descarta o resto da primeira linha (o '\n' que sobrou depois do fscanf)
    fgets(texto, sizeof(texto), arq);

    // pega a energia e o numero minimo de cristais (2a linha do arquivo)
    if (fscanf(arq, "%d"
                    "%d",
               &jogador->energia, &jogo->min_cristais) != 2)
    {
        printf("As informações de energia e cristais são inválidas. Esperado: energiaInicial cristaisMinimos");
        fclose(arq);
        return 0;
    }

    if (jogador->energia != ENERGIA_INICIAL)
    {
        printf("Energia inicial não corresponde com a energia necessária para iniciar o jogo");
        fclose(arq);
        return 0;
    }

    if (jogo->min_cristais > CRISTAIS_INICIAL)
    {
        printf("Quantidade mínima de cristais do arquivo é superior à quantidade máxima de cristais do jogo");
        fclose(arq);
        return 0;
    }

    // descarta o resto da segunda linha (o '\n' que sobrou depois do fscanf)
    fgets(texto, sizeof(texto), arq);

    // le o mapa: uma linha do arquivo para cada linha da matriz
    for (i = 0; i < LINHAS; i++)
    {
        if (fgets(texto, sizeof(texto), arq) == NULL) // le a linha e indica erro se houver
        {
            printf("Arquivo %s: faltam linhas do mapa (li %d de %d).\n", nome_arquivo, i, LINHAS);
            fclose(arq);
            return 0;
        }

        for (j = 0; j < COLUNAS; j++)
        {
            // se a linha acabar antes do esperado, o arquivo esta errado
            if (texto[j] == '\0' || texto[j] == '\n' || texto[j] == '\r')
            {
                printf("Arquivo %s: a linha %d do mapa tem menos de %d caracteres.\n",
                       nome_arquivo, i + 1, COLUNAS);
                fclose(arq);
                return 0;
            }
            mapa[i][j] = texto[j]; // passa pra matriz o mapa linha por linha
        }
    }

    fclose(arq);
    return 1;
}

int carregar_mapa(char mapa[][COLUNAS], Jogo *jogo, Jogador *jogador)
{
    leitura_arq(mapa, ARQUIVO_MAPA, jogo, jogador);
    return verificar_mapa(mapa);
}

int verificar_mapa(char mapa[][COLUNAS])
{
    int i, j;
    int contador_saida = 0;
    int contador_player = 0;

    for (i = 0; i < LINHAS; i++)
    {
        for (j = 0; j < COLUNAS; j++)
        {
            char tile = mapa[i][j];

            // Verifica se o tile é válido
            if (tile != '#' && tile != '.' && tile != 'C' && tile != 'R' &&
                tile != 'A' && tile != 'E' && tile != 'S' && tile != 'P')
            {
                printf("Mapa invalido: tile '%c' na posicao (%d, %d) nao e valido.\n", tile, i, j);
                return 0;
            }

            // Conta o número de saídas
            if (tile == 'S')
            {
                contador_saida++;
            }

            if (tile == 'P')
            {
                contador_player++;
            }
        }
    }

    // Verifica se há exatamente uma saída
    if (contador_saida != 1)
    {
        printf("Mapa invalido: deve haver exatamente uma saida, mas foram encontradas %d.\n", contador_saida);
        return 0;
    }

    // Verifica se há exatamente um jogador
    if (contador_player != 1)
    {
        printf("Mapa invalido: deve haver exatamente um jogador, mas foram encontrados %d.\n", contador_player);
        return 0;
    }

    return 1; // Mapa válido
}
// consulta posicao

char consulta_tile(char mapa[][COLUNAS], int linha, int coluna)
{

    // Verifica se a posição está dentro dos limites do mapa
    if (linha < 0 || linha >= LINHAS ||
        coluna < 0 || coluna >= COLUNAS)
    {
        return '\0';
    }

    // Retorna o conteúdo da posição consultada
    return mapa[linha][coluna];
}

// Desenha o mapa na tela utilizando a matriz

void desenha_mapa(char mapa[][COLUNAS], Textura *textura)
{
    int i, j;
    int tamanho = TILE;

    for (i = 0; i < LINHAS; i++)
    {
        for (j = 0; j < COLUNAS; j++)
        {

            int x = j * tamanho;
            int y = i * tamanho;

            // Define o desenho de cada tile

            // DrawTexturePro(textura, origem, destino, origemRotacao, rotacao, cor)

            switch (mapa[i][j])
            {

            case '#':
                // Obstáculo
                DrawTexturePro(textura->texturaParede, (Rectangle){0, 0, textura->texturaParede.width, textura->texturaParede.height}, (Rectangle){x, y, TILE, TILE}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                break;

            case '.':
                // Caminho livre
                DrawTexturePro(textura->texturaChao, (Rectangle){0, 0, textura->texturaChao.width, textura->texturaChao.height}, (Rectangle){x, y, TILE, TILE}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                break;

            case 'C':
                // Desenha o piso e depois o cristal
                DrawTexturePro(textura->texturaChao, (Rectangle){0, 0, textura->texturaChao.width, textura->texturaCristal.height}, (Rectangle){x, y, TILE, TILE}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                DrawTexturePro(textura->texturaCristal, (Rectangle){0, 0, textura->texturaCristal.width, textura->texturaCristal.height}, (Rectangle){x, y, TILE, TILE}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                break;

            case 'R':
                // Recuperação (+energia)
                DrawTexturePro(textura->texturaEnergia, (Rectangle){0, 0, textura->texturaEnergia.width, textura->texturaEnergia.height}, (Rectangle){x, y, TILE, TILE}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                break;

            case 'A':
                // Armadilha (-energia)
                DrawTexturePro(textura->texturaArmadilha, (Rectangle){0, 0, textura->texturaArmadilha.width, textura->texturaArmadilha.height}, (Rectangle){x, y, TILE, TILE}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                break;

            case 'E':
                // Evento aleatório (definido pela dupla)
                DrawTexturePro(textura->texturaEvento, (Rectangle){0, 0, textura->texturaEvento.width, textura->texturaEvento.height}, (Rectangle){x, y, TILE, TILE}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                break;

            case 'S':
                // Saída
                DrawTexturePro(textura->texturaSaida, (Rectangle){0, 0, textura->texturaSaida.width, textura->texturaSaida.height}, (Rectangle){x, y, TILE, TILE}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                break;

            default:
                DrawTexturePro(textura->texturaChao, (Rectangle){0, 0, textura->texturaChao.width, textura->texturaChao.height}, (Rectangle){x, y, TILE, TILE}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                break;
            }
        }
    }
}


void carregarTexturas(Textura *textura){
    textura->imagemFundo = LoadTexture("assets/sprites/praia-hud.png");
    textura->texturaJogador = LoadTexture("assets/sprites/pato-jogador.png");
    textura->texturaChao = LoadTexture("assets/sprites/agua-chao.png");
    textura->texturaParede = LoadTexture("assets/sprites/areia-parede.png");
    textura->texturaCristal = LoadTexture("assets/sprites/ovo-cristal-transparente.png");
    textura->texturaEvento = LoadTexture("assets/sprites/bola-evento.png");
    textura->texturaArmadilha = LoadTexture("assets/sprites/barbatana-armadilha.png");
    textura->texturaEnergia = LoadTexture("assets/sprites/peixe-energia.png");
    textura->texturaSaida = LoadTexture("assets/sprites/boia-saida.png");
}

void descarregarTexturas(Textura *textura){
    UnloadTexture(textura->imagemFundo);
    UnloadTexture(textura->texturaJogador);
    UnloadTexture(textura->texturaChao);
    UnloadTexture(textura->texturaParede);
    UnloadTexture(textura->texturaCristal);
    UnloadTexture(textura->texturaEvento);
    UnloadTexture(textura->texturaArmadilha);
    UnloadTexture(textura->texturaSaida);
}