# Apostila de Estudo em C — Projeto `jogo-cli`

> **Base prévia:** você já traz do `os-cli` o domínio de compilação estrita, `int`/`long`, funções (`void` e com retorno), `do-while`, `switch` e limpeza de `stdin` com `getchar()`. Aqui vamos aplicar tudo isso em um motor de jogo e expandir para novos conceitos.

---

## Fase 1 — Week 1: O Motor de Combate 1v1

### Passo 1: Estado da partida e números aleatórios (`rand`, `srand`, `time`)

#### 1.1 O conceito de "Estado do Jogo" (Game State)
Um jogo em turnos é apenas um conjunto de variáveis que mudam ao longo do tempo dentro de um loop:
- `int hp_heroi = 100;`
- `int hp_monstro = 60;`
- `int pocoes = 3;`

O loop principal roda **enquanto os dois estiverem vivos** (`hp_heroi > 0 && hp_monstro > 0`).

#### 1.2 Como gerar números aleatórios em C (`<stdlib.h>` e `<time.h>`)
C não tem `random()` embutido no núcleo; trazemos duas bibliotecas novas:
- **`#include <stdlib.h>`**: traz `rand()` (gera um número pseudoaleatório de `0` até `RAND_MAX`) e `srand(semente)` (define o ponto de partida da sequência).
- **`#include <time.h>`**: traz `time(NULL)`, que devolve os segundos atuais do relógio do sistema (Unix timestamp).

**Por que precisamos do `srand(time(NULL))`?**
`rand()` é determinístico: sem `srand`, ele gera **exatamente a mesma sequência de números** toda vez que você abre o jogo! Chamando `srand(time(NULL))` **uma única vez** no início do `main`, cada execução usa o segundo atual como semente diferente.

#### 1.3 Como limitar `rand()` para uma faixa (ex.: dano de `8` a `15`)
Usamos o operador de resto (`%`) que você já conhece:
- `rand() % 8` gera um número de `0` até `7` (8 possibilidades).
- Somando o mínimo (`8`): `8 + (rand() % 8)` gera de **`8` até `15`**.
- **Fórmula geral para `[min, max]`:**
  ```c
  int dano = min + (rand() % (max - min + 1));
  ```

#### 1.4 Por que `getchar()` pausa o turno? (*Blocking I/O* e modo canônico)
- **Sem pausa:** a CPU executa milhões de instruções por segundo. O `while` rodaria todos os turnos em menos de 1 milissegundo e `desenhar_slime` apagaria a tela tão rápido que você só veria o último quadro.
- **Com `getchar()`:** quando o buffer `stdin` está vazio, `getchar()` faz uma chamada bloqueante ao sistema operacional: o Linux **suspende (dorme)** o processo `jogo-cli` até haver pelo menos 1 caractere disponível no `stdin`.
- **Por que só destrava no ENTER?** Por padrão, o terminal Linux opera em **modo canônico (*line-buffered*)**: ele segura as teclas digitadas localmente e só entrega a linha inteira + `'\n'` para o `stdin` do programa quando você pressiona ENTER.
- **Limitação de `getchar()` sozinho:** se o usuário digitar `xyz` + ENTER, um único `getchar()` consome apenas `'x'`, deixando `'y'`, `'z'` e `'\n'` sobrando na fila (e o próximo turno pularia sem pausar). Por isso, quando há menu com `ler_int_positivo`, a própria leitura da opção + limpeza de buffer já serve como pausa natural do turno.

---

### Passo 2: Turno Interativo do Jogador (Menu de Ações, Flags e `stdbool.h`)

Agora o combate deixa de ser automático e passa a ser **controlado por você**.

#### 2.1 Entrada segura do jogador (`ler_int_positivo`)
Para ler a escolha do menu (`1. Atacar`, `2. Defender`, `3. Usar Pocao`, `4. Fugir`), reutilizamos exatamente a técnica aprendida no `os-cli`:
- Ler com `scanf("%d", &valor)` (note `%d` para `int`, em vez de `%ld` para `long`).
- Limpar o restante do `stdin` com `while ((c = getchar()) != '\n' && c != EOF) {}`.
- Repetir com `do-while` se `lidos != 1 || valor < 0`.

#### 2.2 *Flags* de estado e `#include <stdbool.h>`
Em C, historicamente não existia tipo booleano: `0` significa **falso** e qualquer valor diferente de `0` (geralmente `1`) significa **verdadeiro**.
A partir do padrão C99 (estamos em C11), podemos incluir `#include <stdbool.h>` para usar **`bool`**, **`true`** e **`false`**, deixando a intenção muito mais clara:
```c
bool defendendo = false;
```
**Por que usar uma flag no combate?**
- Se no turno atual o jogador escolher **Defender**, você marca `defendendo = true;` (e também pode resetar `defendendo = false;` no início do próximo turno).
- Na hora do contra-ataque do monstro, você checa: se `defendendo` for `true`, reduz o dano pela metade (`dano_monstro / 2`)!

#### 2.3 Limites (*Clamping* de HP)
Em jogos, valores precisam de piso e teto:
- **Piso (`0`):** se o monstro tinha `5` de HP e levou `12` de dano, ficar com `-7` é feio na interface. Antes de exibir (ou logo após descontar), faça `if (monster_hp < 0) monster_hp = 0;`.
- **Teto (`max_hp`):** ao usar uma poção que cura `+25` de HP, garanta que não ultrapasse a vida máxima (`if (hero_hp > hero_max_hp) hero_hp = hero_max_hp;`).

#### 2.4 Saindo do combate com `break` (Opção "Fugir")
Dentro de um `while` ou `for`, a palavra-chave **`break;`** encerra o loop **imediatamente** e pula para a linha seguinte após o `}`.
*(Atenção: dentro de um `switch` que está dentro de um `while`, o `break;` do `case` sai apenas do `switch`, não do `while`! Para fugir da batalha a partir do `switch`, você pode usar uma flag `bool fugiu = false;` e colocá-la na condição do `while`: `while (hero_hp > 0 && monster_hp > 0 && !fugiu)`).*

#### 2.5 Operador `!` (NÃO lógico) vs `==` vs `=`
- **`=` (um igual):** **atribuição** — grava um novo valor na variável (`fugiu = true;`).
- **`==` (dois iguais):** **comparação** — pergunta se os valores são iguais (`fugiu == false`).
- **`!` (negação lógica / NOT):** inverte um booleano na hora de testar:
  - Se `fugiu` é `false`, `!fugiu` resulta em `true` ("não fugiu").
  - Se `fugiu` é `true`, `!fugiu` resulta em `false`.
  - Ou seja, `!fugiu` equivale a `fugiu == false`, mas nunca a `fugiu = false`!

#### 2.6 Erro de compilação `-Werror=implicit-fallthrough` no `switch`
Quando o `gcc` diz *"this statement may fall through"*, significa que um `case` terminou sem `break;` e vai "escorregar" executando o `case` de baixo automaticamente. Com `-Werror`, o compilador bloqueia isso na hora para evitar bugs silenciosos.

#### 2.7 Como funciona o esquema de limpar a tela (`\033[H\033[J`)
- **O emulador de terminal como interpretador:** o `printf` só envia bytes para o `stdout`. Quem lê esses bytes e desenha na tela é o emulador de terminal (padrão ANSI / VT100).
- **O caractere ESC (`\033`):** em C, `\033` é o número `27` em **octal** ($3 \times 8 + 3 = 27$), que na tabela ASCII é a tecla **ESC**. Quando o terminal recebe `ESC` seguido de `[`, ele entende que vem um **comando**, e não texto para imprimir.
- **`\033[H`** (*Cursor Home*): move o cursor para a linha 1, coluna 1 (topo esquerdo).
- **`\033[J`** (*Erase Display*): apaga tudo do cursor até o fim da tela.
- **Cores (`\033[1;32m` e `\033[0m`):** `1` = negrito/brilho, `32` = cor verde, `m` = comando de estilo. `\033[0m` reseta tudo para a cor padrão.
- **Por que não usar `system("clear")`?** `system("clear")` cria um novo processo de shell no Linux toda vez (lento e inseguro), enquanto `\033[H\033[J` envia 6 bytes direto ao terminal instantaneamente.

---

## 🏆 Milestone — Fase 1 (Week 1) Concluída!

Conceitos básicos dominados na prática dentro do `jogo-cli`:
- [x] **Estado do jogo (Game State):** variáveis de partida (`hero_hp`, `hero_max_hp`, `monster_hp`, `pocoes`) controlando o ciclo de combate.
- [x] **Aleatoriedade:** `<stdlib.h>` + `<time.h>`, `srand((unsigned int)time(NULL))` e `rand()` com fórmula de faixa `[min, max]`.
- [x] **Funções e composição:** funções com retorno (`rolar_dado`, `ler_int_positivo`), funções `void` (`desenhar_slime`, `desenhar_esqueleto`) e passagem de retorno direto como argumento (`desenhar_esqueleto(rolar_dado(0, 2))`).
- [x] **Booleanos e operadores lógicos:** `<stdbool.h>` (`bool`, `true`, `false`), negação (`!fugiu`) vs comparação (`==`) vs atribuição (`=`), e condição composta (`&&`).
- [x] **Controle de fluxo:** `while`, `do-while`, `switch / case / break / default` (e o erro `-Werror=implicit-fallthrough`).
- [x] **Limites (*Clamping*):** piso `0` para HP e teto `hero_max_hp` ao curar com poções.
- [x] **Terminal e I/O:** *blocking I/O* com `getchar()`, limpeza de buffer `stdin` até `'\n'`/`EOF`, sequências de escape ANSI (`\033[H\033[J`, cores) e `fflush(stdout)`.

---

# Fase 2 — Week 2: Arrays, Strings e `argc`/`argv`

> **Objetivo da Fase 2:** Transformar o combate único em uma **campanha com múltiplos monstros** (usando arrays), dar **identidade ao herói** (lendo e tratando strings com segurança) e aceitar **opções direto do terminal** (`./jogo-cli --hard`).

### Passo 1: Arrays na memória e Strings (`char[]`, `'\0'`, `fgets`)

#### 1.1 Como um Array funciona na memória RAM
Um array reserva vários espaços **vizinhos (contíguos)** na memória para variáveis do mesmo tipo:
```c
int monstros_hp[3] = {60, 80, 120};
```
- **Índice começa em `0`:** `monstros_hp[0]` é `60`, `monstros_hp[1]` é `80`, `monstros_hp[2]` é `120`.
- **Perigo clássico em C:** C **não** checa se você acessou `monstros_hp[3]` ou `monstros_hp[10]`! Ele lê ou escreve na memória vizinha silenciosamente (*Undefined Behavior*). Por isso usamos `make sanitize` para pegar esses erros na hora.
- **Arrays paralelos:** enquanto ainda não usamos `struct` (Week 3), podemos usar dois arrays com os mesmos índices — ex.: `monstros_hp[i]` e `monstros_dano_max[i]`.

#### 1.2 Strings em C não existem como tipo — são arrays de `char` + `'\0'`
Em C, um texto como `"Slime"` é guardado assim na memória:
```
['S', 'l', 'i', 'm', 'e', '\0']
```
- O **`'\0'`** (*null terminator*, byte `0`) marca onde o texto acaba.
- Se você esquecer espaço para o `'\0'`, funções como `printf("%s", nome)` continuam lendo lixo da memória até achar um byte `0` por acaso!
- Por isso, `char nome[32];` comporta no máximo **31 caracteres** úteis + `1` byte para o `'\0'`.

#### 1.3 Por que evitar `scanf("%s", nome)` e usar `fgets`?
- `scanf("%s", nome)` tem dois problemas:
  1. Para no primeiro espaço (`"Rei Arthur"` lê só `"Rei"`).
  2. Se o usuário digitar 50 letras num array de 32, ele **invade memória alheia** (*buffer overflow*).
- **Jeito seguro:** `fgets(nome, sizeof(nome), stdin);`
  - `sizeof(nome)` informa o tamanho máximo do buffer, impedindo estouro.
  - **Detalhe do `fgets`:** ele inclui o `'\n'` (Enter) dentro da string antes do `'\0'`! Para remover esse `'\n'`, usamos `#include <string.h>`:
    ```c
    nome[strcspn(nome, "\n")] = '\0';
    ```
    (`strcspn` procura em que índice está o `'\n'` e troca por `'\0'`).

#### 1.4 `<ctype.h>` para validar e transformar caracteres
Incluindo `#include <ctype.h>`, ganhamos funções que operam em **1 `char` por vez** (ótimo para usar dentro de um `for` percorrendo `nome[i]` até `nome[i] != '\0'`):
- `toupper((unsigned char)c)` → converte letra para maiúscula **e devolve o resultado** (não altera a variável sozinha: é preciso fazer `hero_name[i] = (char)toupper((unsigned char)hero_name[i]);`).
- `isalpha((unsigned char)c)` / `isdigit((unsigned char)c)` → testa se é letra ou dígito.
*(O cast `(unsigned char)` evita comportamento indefinido com letras acentuadas em C).*

---

### Mapa de Consulta — Livro *Linguagem C: Completa e Descomplicada* (André Backes)
*(Páginas referentes ao arquivo PDF)*
- **Cap. 6 — Arrays (Vetores e Matrizes):** PDF p. **112** (`6.1` em diante) → *Fase 2*
- **Cap. 7 — Strings (`char[]`, `fgets`, `<string.h>`):** PDF p. **133** (`7.1` Definição), p. **135** (`7.2` Trabalhando com strings), p. **139** (`7.3` Funções de string) → *Fase 2*
- **Cap. 8 — `struct`:** PDF p. **144** → *Fase 3*
- **Cap. 10 — Ponteiros:** PDF p. **199** → *Fase 4*
- **Cap. 11 — Alocação Dinâmica (`malloc`, `realloc`, `free`):** PDF p. **219** → *Fase 4*
- **Cap. 12 — Arquivos (`FILE *`):** PDF p. **239** → *Fase 4*

---

### Passo 2: Sequência de Monstros com Arrays e Loop `for`
*(Referência no livro PDF: Cap. 5 para `for` e Cap. 6, pág. **112**, para vetores/arrays).*

#### 2.1 O loop `for` para percorrer arrays
Enquanto o `while` é ideal quando não sabemos quantas voltas o jogo vai dar, o **`for`** é o padrão para percorrer um número conhecido de elementos (como os índices `0, 1, 2...` de um array):
```c
for (int i = 0; i < total_monstros; i++)
{
    // Na 1ª volta: i vale 0 (Slime)
    // Na 2ª volta: i vale 1 (Esqueleto)
}
```
- **Inicialização (`int i = 0`):** executa uma vez antes de começar.
- **Condição (`i < total_monstros`):** testada antes de cada volta (note `<` e não `<=`, pois o último índice de um array de tamanho `2` é `1`!).
- **Incremento (`i++`):** soma `1` em `i` ao final de cada volta.

#### 2.2 Arrays paralelos de monstros
Podemos guardar as características de cada monstro usando o mesmo índice `i` em arrays separados:
```c
int total_monstros = 2;
const char *monstros_nome[] = {"Slime", "Esqueleto"};
int monstros_hp[] = {60, 80};
int monstros_dano_max[] = {10, 14};
```
- `monstros_nome[0]` é `"Slime"`, `monstros_hp[0]` é `60`, `monstros_dano_max[0]` é `10`.
- `monstros_nome[1]` é `"Esqueleto"`, `monstros_hp[1]` é `80`, `monstros_dano_max[1]` é `14`.

#### 2.3 Loop aninhado (`while` dentro de `for`) e `break` no `for`
- O **`for`** controla a **fase/monstro atual** (`i = 0`, depois `i = 1`).
- O **`while`** dentro dele controla os **turnos** contra o monstro `i`.
- **Cuidado importante:** se o herói **morrer** (`hero_hp <= 0`) ou **fugir** (`fugiu == true`) contra a Slime (`i = 0`), precisamos dar **`break;`** para sair também do `for` — caso contrário o jogo chamaria o Esqueleto (`i = 1`) mesmo após o Game Over!

---

### Passo 3: Argumentos de Linha de Comando (`argc`, `argv`) e `strcmp`
*(Referência no livro PDF: Cap. 13, págs. **304–306** para `argc`/`argv`; Cap. 7, pág. **140** para `strcmp`).*

#### 3.1 `int main(int argc, char *argv[])`
Até agora usamos `int main(void)`. Quando queremos ler opções direto do terminal (ex.: `./jogo-cli --hard`), trocamos a assinatura do `main` para:
```c
int main(int argc, char *argv[])
```
- **`argc`** (*argument count*): quantidade total de palavras passadas no comando (sempre `>= 1`).
- **`argv`** (*argument vector*): array de strings contendo cada palavra:
  - `argv[0]` é sempre o nome do programa (`"./jogo-cli"`).
  - `argv[1]`, `argv[2]`, ... são os argumentos extras (só existem se `argc > 1`).

#### 3.2 Armadilha clássica: por que NÃO usar `==` para comparar strings?
Em C, `argv[1] == "--hard"` compara os **endereços de memória** dos dois textos, e não as letras dentro deles — o resultado quase sempre dá falso!
Para comparar o conteúdo de duas strings, usamos **`strcmp(s1, s2)`** (da `<string.h>`):
- Retorna **`0`** quando as duas strings são **exatamente iguais**.
- Retorna `< 0` ou `> 0` conforme a ordem alfabética (usaremos muito na Fase 3 para ordenar!).

```c
for (int i = 1; i < argc; i++)
{
    if (strcmp(argv[i], "--hard") == 0)
    {
        // ativa modo difícil!
    }
}
```

---

## 🏆 Milestone — Fase 2 (Week 2) Concluída!

Conceitos dominados na prática dentro do `jogo-cli`:
- [x] **Arrays e memória contígua:** índices a partir do `0`, arrays paralelos (`monstros_nome`, `monster_hp`, `dano_monstro_max`, `monstro_drop_pocao`) e cuidado contra acesso fora dos limites.
- [x] **Strings em C:** arrays de `char` terminados em `'\0'`, diferença de `fgets` vs `scanf("%s")`, `sizeof(hero_name)` e remoção de `'\n'` com `strcspn`.
- [x] **Manipulação de caracteres e strings:** `<string.h>` (`strlen`, `strcspn`, `strcmp`) e `<ctype.h>` (`toupper((unsigned char)...)` com reatribuição).
- [x] **Loops `for` simples e aninhados:** percorrer sequências de monstros e evitar colisão de índices (`i` vs `j`).
- [x] **Argumentos de linha de comando:** `int main(int argc, char *argv[])`, `argv[0]` como nome do programa, flags `--help` e `--hard` usando `strcmp(...) == 0`.

---

# Fase 3 — Week 3: `struct`, Busca e Ordenação

> **Objetivo da Fase 3:** Eliminar a bagunça de 4 arrays paralelos usando **`typedef struct`** (criando os tipos `Heroi` e `Monstro`), e aplicar **algoritmos de busca e ordenação** (ex.: catálogo/bestiário ordenável e busca de monstros/itens).

---

### Boas Práticas de Organização de Código em C

Quando o `main.c` passa de ~200 linhas, organizar a estrutura evita se perder no próprio projeto:

1. **Protótipos no topo + `main` visível:**
   Em vez de empurrar o `main` lá para a linha 200 por causa dos sprites, declare só a **assinatura** (protótipo) das funções no topo:
   ```c
   int rolar_dado(int min, int max);
   void desenhar_slime(int frame);
   ```
   Assim o `main` pode ficar logo no início do arquivo e os corpos das funções vão para baixo.
2. **Múltiplos arquivos (`.h` e `.c`):**
   Mais adiante, podemos mover os sprites para `src/sprites.c` + `src/sprites.h`, deixando `src/main.c` focado só na lógica do jogo.
3. **Regra *DRY* (*Don't Repeat Yourself*):**
   Se o mesmo bloco (como o contra-ataque do monstro) aparece em 3 `case`s diferentes, extraia para uma função ou mova para **depois** do `switch` controlado por flags (`bool defendendo`, `bool acao_valida`).
4. **Constantes nomeadas (`#define`):**
   Evite "números mágicos" soltos no meio do código:
   ```c
   #define CURA_POCAO 25
   #define BONUS_HP_HARD 30
   ```

---

### Lista de Exercícios de Reforço (DIY — Fases 1 e 2)

Implemente no seu ritmo (fazendo 1 commit no Git para cada exercício concluído!):

1. **[Organização] Protótipos e limpeza:** declare os protótipos das funções no topo de `src/main.c`, suba o `main` para logo abaixo deles, remova o `#include <stdio.h>` duplicado e crie `#define CURA_POCAO 25`.
2. **[Refatoração *DRY*] Contra-ataque único:** crie `bool defendendo = false;` e `bool acao_valida = true;` dentro do `while` de combate e deixe o contra-ataque do monstro **uma única vez depois do `switch`** (só roda se `monster_hp[i] > 0 && !fugiu && acao_valida`). Garanta também `if (hero_hp < 0) hero_hp = 0;`.
3. **[Lógica + ANSI] Golpe Crítico:** no `case 1`, role `rolar_dado(1, 20)`. Se sair `>= 18`, dobre o dano do herói e imprima `"GOLPE CRITICO!"` em amarelo (`\033[1;33m` ... `\033[0m`).
4. **[CLI / `argc`/`argv`] Modo `--easy` e flag inválida:** adicione `--easy` (`pocoes = 5;` e `-15` de HP nos monstros) e trate argumentos desconhecidos no `else` do `for` de `argv` avisando `"Opcao desconhecida: %s\n"`.
5. **[Estatísticas] Relatório final da run:** crie contadores (`turnos`, `dano_total`, `monstros_derrotados`) e exiba um resumo completo da aventura ao encerrar o programa (vitória, fuga ou derrota).

#### 2.8 Por que `if (acao_valida)` dispensa `== true`?
Em C, todo `if (expressao)` testa uma única regra: **"o valor é diferente de `0`?"**.
- Como um `bool` já vale `1` (`true`) ou `0` (`false`), escrever `if (acao_valida == true)` é redundante (equivale a perguntar *"é verdade que `acao_valida` é verdade?"*).
- Escrever `if (acao_valida)` já testa se ela é verdadeira (`!= 0`).
- Escrever `if (!acao_valida)` inverte o teste e verifica se ela é falsa (`== 0`).

---

### Tabela Rápida de Cores ANSI (para usar no `jogo-cli`)

O modelo funciona exatamente como um **interruptor**:
1. Liga a cor: `printf("\033[1;33m");`
2. Tudo que for impresso depois sai colorido.
3. Desliga/reseta: `printf("\033[0m");`

*(Dica com `#define`: você pode criar `#define COR_VERMELHO "\033[1;31m"` e `#define COR_RESET "\033[0m"` e usar `printf(COR_VERMELHO "Game Over\n" COR_RESET);` — em C, duas strings literais seguidas são coladas automaticamente!)*

| Código (Normal) | Código (Brilhante/Negrito) | Cor |
| :--- | :--- | :--- |
| `\033[0;30m` | `\033[1;30m` | Preto / Cinza escuro |
| `\033[0;31m` | `\033[1;31m` | Vermelho *(dano, Game Over)* |
| `\033[0;32m` | `\033[1;32m` | Verde *(cura, Slime)* |
| `\033[0;33m` | `\033[1;33m` | Amarelo *(crítico, ouro)* |
| `\033[0;34m` | `\033[1;34m` | Azul *(defesa, mana)* |
| `\033[0;35m` | `\033[1;35m` | Magenta *(Beholder, magia)* |
| `\033[0;36m` | `\033[1;36m` | Ciano *(informação, HUD)* |
| `\033[0;37m` | `\033[1;37m` | Branco *(Esqueleto)* |
| `\033[0m` | — | **Reset (volta ao padrão)** |
