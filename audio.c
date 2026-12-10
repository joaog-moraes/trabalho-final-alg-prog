#include "jogo.h"

void tocarMusica(Jogo *jogo, int *estado){
    if (*estado == ROLANDO){
        ResumeMusicStream(jogo->musica);
        UpdateMusicStream(jogo->musica);
    }
    else{
        PauseMusicStream(jogo->musica);
        SeekMusicStream(jogo->musica, 0.0f);
    }
}

void tocarEfeitos(Jogo *jogo, int *estado, int *n){
    if (*estado == ROLANDO){
        *n = TOCA;
    }
    if ((*estado == DERROTA || *estado == DESISTIR) && *n == TOCA){
        *n = NAO_TOCA;
        PlaySound(jogo->som_derrota);
    }
    if (*estado == VITORIA && *n == TOCA){
        *n = NAO_TOCA;
        PlaySound(jogo->som_vitoria);
    }
}

void carregarAudio(Jogo *jogo){
    jogo->musica = LoadMusicStream("assets/audio/musica-jogo.ogg");
    jogo->som_armadilha = LoadSound("assets/audio/som-armadilha.wav");
    jogo->som_derrota = LoadSound("assets/audio/som-derrota.wav");
    jogo->som_evento = LoadSound("assets/audio/som-evento.wav");
    jogo->som_vida = LoadSound("assets/audio/som-vida.wav");
    jogo->som_vitoria = LoadSound("assets/audio/som-vitoria.wav");
    PlayMusicStream(jogo->musica);
    SetSoundVolume(jogo->som_vitoria, 0.4f);
    SetSoundVolume(jogo->som_derrota, 0.8f);
}
