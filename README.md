# Expedição na ilha dos patos!
Você é um pato e deve salvar seus filhotes (ovos). \
Encontre a saída antes que o tubarão te pegue ou que você se afogue!

## Sobre:
Trata-se do trabalho final de Algorítmos e Programação (UFRGS) 2026/2. \

O jogo foi desenvolvido em dupla por: \
Bryan Fernandes (Turma D) - Cartão UFRGS: 618832 \
João Guilherme Palacio de Moraes (Turma C) - Cartão UFRGS: 613447 

### Interface escolhida: 
Raylib 

### Comando de compilação:
gcc -std=c11 -Wall -Wextra -o jogo *.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

### Teclas de comando:
W ou seta para cima: mover para cima \
A ou seta para direita: mover para esquerda \
S ou seta para baixo: mover para baixo \
D ou seta direita: mover para direita \
Q: desistir \
R: jogar novamente \
G: encerrar jogo 

### Efeito de cada evento: 
Peixe (recuperação, caractere 'R'): dobra a energia atual do jogador \
Tubarão (armadilha, caractere 'A'): reduz a energia atual do jogador pela metade \
Bola (evento da dupla, caractere 'E'): faz o jogador retornar à posição inicial

### Divisão de Responsabilidades: 
A divisão de responsabildidades inicialmente foi dividida da seguinte maneira: \
Ambos: jogo.h e main.c \
Bryan: mapa.c e jogo.c \
João Guilherme: jogador.c e eventos.c

Posteriormente, durante o trabalho, a divisão não foi tão respeitada, pois foi do entendendimento do grupo que ambos deveriam fazer algumas modificações e adições em todos os arquivos.\

Bryan fez as funções de leitura de arquivos, as funções do mapa, a exibição de mensagens e os estados do jogo.\
João fez as funções de interação com eventos, a funções do jogador a inclusão das texturas e a adição da música e dos efeitos sonoros.  

### Caminho para vitória:
Partindo da posição inicial: \
direita -> direita -> baixo -> baixo -> esquerda -> esquerda -> baixo -> baixo -> baixo \
-> direita -> direita -> direita -> direita -> direita -> direita -> cima -> cima -> cima \
-> cima -> cima -> direita -> direita -> direita -> direita -> direita -> direita \
-> direita -> baixo -> baixo -> baixo -> baixo -> baixo

### Testes realizados e resultados:
| Teste | Resultado |
|---|---|
| Carregamento do mapa | mapa do arquivo aparece corretamente na tela |
| Arquivo ausente | mensagem clara; programa encerra sem travar; terminal normal |
| Arquivo malformado | mensagem clara; programa encerra sem travar |
| Movimento bloqueado | posição, energia e turnos não mudam; mensagem aparece |
| Limite | posição, energia e turnos não mudam; mensagem aparece |
| Coleta | cristais aumentam; casa vira `.` |
| Evento positivo | energia dobra; mensagem aparece |
| Evento negativo | energia é reduzida pela metade, sem ficar negativa; mensagem aparece |
| Evento da dupla | jogador volta à posição inicial |
| Evento consumido | nenhum efeito novo |
| Saída sem requisito | partida continua; mínimo de cristais é informado |
| Vitória | tela de fim mostra vitória |
| Derrota | tela de fim mostra derrota |
| Desistência | tela de fim mostra desistência |
| Jogar novamente | nova partida com mapa, energia, cristais, turnos e posição reiniciados |
| Sair | programa encerra; janela fecha |
