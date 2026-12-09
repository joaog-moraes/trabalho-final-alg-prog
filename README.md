                       Trabalho final Alg. Prog (2026/2)
                                 Grupo - B
```text
=============================================================================
                       ARQUITETURA E DIVISÃO DE MÓDULOS
=============================================================================

                     +---------------------------------+
                     |              main.c             |
                     |   Ponto de integração (A + B)   |
                     +---------------------------------+
                                      |
                     +---------------------------------+
                     |              jogo.h             |
                     |   Constantes, enum de estados   |
                     |     e structs comuns (A + B)    |
                     +---------------------------------+
                                      |
               +----------------------+----------------------+
               |                                             |
               v                                             v
+-----------------------------+               +-----------------------------+
|      INTEGRANTE A: JOÃO     |               |     INTEGRANTE B: BRYAN     |
|      (Jogador e Regras)     |               |    (Mundo e Experiência)    |
|                             |               |                             |
| *      player.c             |               | *         map.c             |
|   - struct Player           |[Tiles e sons] |   - Leitura do mapa.txt     |
|   - Movimento e física      |==============>|   - Renderização da fase    |
|   - Colisão Jogador x Mapa  |  (A chama B)  |   - Consulta de tiles       |
|   - Animação de sprites     |               |                             |
|                             | B não conhece | *        game.c             |
| *        events.c           |   o Player    |   - Máquina de estados      |
|   - Colisão: itens/eventos  |               |   - Menu, HUD e placar      |
|   - Cristais obtidos        |               |                             |
|   - Turnos                  |               |                             |
|   - Vitória / Derrota       |               |                             |
|                             |               |                             |
+-----------------------------+               +-----------------------------+
               |                                             |
               +----------------------+----------------------+
                                      v
                     +---------------------------------+
                     |             assets/             |
                     |    fonts/  maps/  sprites/      |
                     +---------------------------------+
=============================================================================
                        ESTRUTURA DE PASTAS E MÓDULOS
=============================================================================
jogo-raylib/
├── assets/
│   ├── fonts/          <-- Fontes do jogo (.ttf)                    [A + B]
│   ├── maps/           <-- Mapa em texto (.txt)                       [B]
│   └── sprites/        <-- Imagens e animações (.png)                 [A]
│   └── audio/          <-- Audios do jogo (.mp3)                      [A]
│
├── .gitignore          <-- Regras do Git
├── Makefile            <-- Compilação
├── README.md           <-- Documentação
│
├── main.c              <-- Loop principal e integração              [A + B]
├── game.h              <-- Constantes, estados e structs            [A + B]
│
├── INTEGRANTE A: JOÃO (Jogador e Regras)
│   ├──        player.c
│   │    - struct Jogador, Jogo
│   │    - Colisão Jogador x Mapa (usa consultaTile)
│   │    - Animação de sprites
│   └──        events.c
│        - Colisão com cristais e eventos
│        - Energia e cristais
│        - Regras de vitória / derrota
│
└── INTEGRANTE B: BRYAN (Mundo e Experiência)
    ├──           map.c
    │    - Leitura dos mapas .txt
    │    - Renderização da fase
    │    - Função consultaTile()
    ├── game.c
    │    - Máquina de estados
    │    - HUD (cristais, energia, turnos)
    |    - Avisos (bater em obstáculo, desistência, vitória, derrota)
