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
W ou seta para cima: move para cima \
A ou seta para direita: move para esquerda \
S ou seta para baixo: move para baixo \
D ou seta direita: move para direita \
Q: desiste \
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
| Teste | Como testar | Resultado esperado |
|---|---|---|
| Carregamento do mapa | iniciar o jogo | mapa do arquivo aparece corretamente na tela |
| Arquivo ausente | remover ou renomear o arquivo | mensagem clara; programa encerra sem travar; terminal normal |
| Arquivo malformado | linha curta, símbolo inválido ou dois `P` | mensagem clara; programa encerra sem travar |
| Tela pequena (ncurses) | iniciar em um terminal menor que o necessário | mensagem clara com o tamanho necessário; programa encerra sem travar |
| Movimento bloqueado | tentar entrar em `#` | posição, energia e turnos não mudam; mensagem aparece |
| Limite | tentar sair do mapa | posição, energia e turnos não mudam; mensagem aparece |
| Coleta | entrar em `C` | cristais aumentam; casa vira `.` |
| Evento positivo | entrar em `R` | energia aumenta conforme a regra documentada; mensagem aparece |
| Evento negativo | entrar em `A` | energia diminui (sem ficar negativa); mensagem aparece |
| Evento consumido | voltar à casa de um evento | nenhum efeito novo |
| Saída sem requisito | entrar em `S` cedo demais | partida continua; mínimo de cristais é informado |
| Vitória | chegar a `S` com cristais suficientes | tela de fim mostra vitória |
| Derrota | gastar a energia até zero | tela de fim mostra derrota |
| Desistência | pressionar a tecla de desistir | tela de fim mostra desistência |
| Jogar novamente | escolher `R` (ou `r`) | nova partida com mapa, energia, cristais, turnos e posição reiniciados |
| Sair | escolher `Q` (ou `q`) | programa encerra; terminal ou janela fecha |
