# Soul Harvest — Ghost Rider

Jogo de exploração em grade 2D desenvolvido em linguagem **C** com a biblioteca gráfica **Raylib**. O jogador controla o Motoqueiro Fantasma através de corredores do submundo, gerenciando seu combustível enquanto coleta almas perdidas para conseguir alcançar a saída antes que seu combustível acabe.

---

## Autores 

* **Guilherme Rodrigues Couto** — Cartão: 00615266
* **Rafael Porto D'avila** — Cartão: 00618831

---

## Interface Escolhida

* **Biblioteca gráfica:** Raylib 

---

## Comando de Compilação e Como Executar

```bash
gcc -std=c11 -Wall -Wextra -o jogo *.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

seguido de

./jogo
```
## Tamanho Mínimo de Janela
* **Tamanho da janela para o mapa incluído (`12 × 24`):** **960 × 550**.

## Teclas de Comando

O jogo aceita tanto as teclas WASD quanto as setas direcionais para movimentação, além das teclas de controle da partida:

| Tecla | Ação |
| :--- | :--- |
| `W` ou `Seta para cima` | Move o jogador uma casa para cima |
| `S` ou `Seta para baixo` | Move o jogador uma casa para baixo |
| `A` ou `Seta para esquerda` | Move o jogador uma casa para a esquerda |
| `D` ou `Seta para direita` | Move o jogador uma casa para a direita |
| `Q` | Desiste da partida em andamento / Sai do jogo na tela final |
| `R` | Reinicia a partida na tela de fim de jogo |

## Efeito de Cada Elemento e Evento

* **`P` (Posição Inicial):** Define onde o jogador inicia a partida.
* **`#` (Parede):** Obstáculo intransponível em condições normais.
* **`.` (Chão):** Chão livre transitável.
* **`C` (Alma):** Concede +1 alma coletada e transforma a casa em chão `.`.
* **`R` (Recuperação):** Restaura +8 de combustível e transforma a casa em chão `.`.
* **`A` (Armadilha):** Causa dano de -3 de combustível e transforma a casa em chão `.`.
* **`E` (Evento Aleatório):** Sorteia 1 entre 4 efeitos possíveis e transforma a casa em chão `.`:
  1. **Olhar da Penitência (Evento 1):** Concede +1 alma extra.
  2. **Pacto da Intangibilidade (Evento 2):** Permite que o jogador atravesse paredes (`#`) até o fim da partida.
  3. **Pacto de Mefisto (Evento 3):** Concede +1 alma, mas consome -3 de combustível.
  4. **Invocação de Armadilhas (Evento 4):** Espalha novas armadilhas (`A`) nas casas adjacentes ao redor do jogador.
* **`S` (Saída):** Conclui a fase com Vitória caso o jogador já tenha coletado o mínimo exigido de 5 almas, caso contrário, informa quantas almas ainda faltam para escapar.

 ## Divisão de Responsabilidades

* **Guilherme Couto:** Desenvolvimento do módulo `mapa.c` (leitura e validação do arquivo de mapa, cálculo das dimensões da janela, verificação de colisões/limites e renderização gráfica da grade e do HUD) e integração das texturas `.png` na estrutura `Jogo` em `jogo.h`.
* **Rafael D'avila:** Desenvolvimento do módulo `jogador.c` (lógica de movimentação do personagem e captura/filtragem de entrada do teclado) e criação da arte dos sprites `.png` utilizados no jogo.
* **Trabalho em conjunto:** Desenvolvimento e integração do fluxo principal em `main.c` (carregamento das texturas, loop de turnos e reinício da partida) e implementação das mecânicas, eventos aleatórios e tela de encerramento em `eventos.c`.

## Extensões

Além dos requisitos básicos do jogo de exploração em grade, foram implementadas as seguintes melhorias e funcionalidades extras:

* **Sprites personalizados em PNG:** Criação de arte própria para cada elemento do jogo (jogador, chão, paredes, almas, saída, recuperação, armadilha e evento), mantendo formas geométricas coloridas caso algum arquivo de textura não seja encontrado.
* **Eventos aleatórios baseados no horário do sistema (`srand(time(NULL))`):** Uso do relógio atual do sistema para inicializar a semente do gerador de números pseudoaleatórios a cada execução, garantindo que os efeitos sorteados nas casas de evento (`E`) variem de forma imprevisível entre diferentes partidas.
* **Alteração dinâmica de regras e mapa nos eventos (`E`):** Implementação de 4 eventos distintos, incluindo mecânicas avançadas como o *Pacto da Intangibilidade* (permite atravessar paredes até o final da partida) e a *Invocação de Armadilhas* (altera casas vizinhas do mapa em tempo real).
* **Controles duplos:** Suporte simultâneo às teclas `WASD` e às setas direcionais do teclado, com filtragem de teclas inválidas para evitar perda acidental de turnos.

## Limitações Conhecidas

* **Dependência do diretório de execução:** O executável `./jogo` espera encontrar o arquivo de mapa (`mapa1.txt`) e as texturas `.png` no mesmo diretório de onde o programa foi iniciado.
* **Mapa fixo na inicialização:** O jogo carrega sempre o arquivo `mapa1.txt` por padrão ao iniciar, não possuindo um menu interno para seleção de outras fases.
* **Ausência de acentuação nas mensagens:** Como a função `DrawText` padrão da Raylib utiliza apenas o conjunto básico de caracteres ASCII, as mensagens exibidas no painel superior e na tela final não utilizam acentos gráficos.

## Caminho da Vitória

Para demonstrar um caminho para a Vitória, siga a sequência de movimentos abaixo a partir da posição inicial até alcançar a saída com o mínimo de almas exigido:

* **Sequência de comandos:**
  ```text
  D, D, S, S, D, D, W, W, D, D, D, D, D, D, D, S, S, A, D, S, S, A, D, W, W, D, D, D, D, W, W, D, D, D, D, D, D, S, S, A, D, S, S, S, S, S, S, S
  ```
  * **Resumo da rota:**
  1. **Almas coletadas (`C`):** 5/5 almas
  2. **Combustível restante ao chegar na saída (`S`):** 9
  3. **Total de turnos:** 48
 
## Testes Realizados e Resultados Obtidos

Abaixo estão os testes de validação executados sobre o jogo **Soul Harvest**, acompanhado dos resultados:

| Caso de Teste | Procedimento Executado | Resultado Esperado | Resultado Obtido | Status |
| :--- | :--- | :--- | :--- | :--- |
| **1. Carregamento de mapa válido** | Execução do jogo com `mapa1.txt`. | Leitura correta das dimensões, combustível inicial e renderização completa do mapa e sprites. | Janela aberta com todos os sprites e HUD carregados corretamente. | **Ok** |
| **2. Movimentação básica e consumo** | Movimentação pelas casas livres (`.`) usando `W/A/S/D` e as setas direcionais. | Deslocamento de 1 casa por comando, `-1` de combustível e `+1` turno. | Movimentação fluida nos dois esquemas de teclas, descontando 1 de combustível e somando 1 turno a cada passo. | **Ok** |
| **3. Colisão com paredes e teclas inválidas** | Tentativa de andar contra `#` e pressionamento de teclas não mapeadas. | Bloqueio do movimento contra `#` e ignorar teclas inválidas sem gastar turno/combustível. | Exibida mensagem `"Movimento invalido!"` contra paredes; teclas não mapeadas ignoradas sem alterar turno ou energia. | **Ok** |
| **4. Coleta de almas (`C`)** | Passagem sobre casas marcadas com `C`. | Incremento de `+1` alma no HUD e conversão da casa em chão (`.`). | Contador de almas atualizado imediatamente e sprite da alma removido do mapa. | **Ok** |
| **5. Recuperação (`R`) e Armadilha (`A`)** | Passagem sobre `R` (com combustível abaixo e próximo do máximo) e sobre `A`. | `R` soma `+8` de combustível respeitando o teto inicial; `A` subtrai `-3`. | Combustível restaurado até o máximo permitido em `R` e reduzido em 3 unidades em `A`, convertendo ambas as casas em `.`. | **Ok** |
| **6. Eventos aleatórios (`E`)** | Ativação de casas `E` em múltiplas partidas. | Sorteio variado entre os 4 eventos. | Os 4 efeitos ocorreram conforme esperado, incluindo atravessar paredes (`#`) na intangibilidade e surgimento de `A` ao redor. | **Ok** |
| **7. Condição de saída antecipada (`S`)** | Chegada na casa `S` com menos de 5 almas coletadas. | Impedir a vitória e informar quantas almas ainda faltam. | O jogo exibiu aviso com a quantidade de almas restantes e permitiu continuar explorando o mapa. | **Ok** |
| **8. Condição de Vitória (`S`)** | Chegada na casa `S` com `5` ou mais almas coletadas. | Encerramento da partida com tela de Vitória e estatísticas finais. | Tela de Vitória exibida com total de almas, turnos e combustível restante, permitindo reiniciar (`R`) ou sair (`Q`). | **Ok** |
| **9. Condição de Derrota** | Movimentação até zerar o combustível (`0`) antes de vencer. | Encerramento imediato da partida com tela de Derrota. | Tela de Derrota exibida assim que o combustível chegou a `0`. | **Ok** |
| **10. Desistência e reinício (`Q` / `R`)** | Pressionar `Q` durante a partida e `R` na tela de encerramento. | `Q` encerra com tela de Desistência; `R` recarrega o mapa e reinicia o estado do jogo. | Fluxo de desistência e reinício funcionando. | **Aprovado** |
| **11. Validação de mapas inválidos** | Teste com mapa contendo menos `C` que o mínimo exigido no cabeçalho e mapa excedendo `20 × 40`. | Recusa do mapa com mensagem de erro clara no terminal antes de abrir o loop principal. | O jogo detectou a inconsistência na leitura do arquivo e encerrou de forma controlada informando o motivo. | **Ok** |
