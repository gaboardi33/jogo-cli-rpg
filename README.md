# jogo-cli — RPG / Roguelike de Terminal (CS50x Week 1 a Week 5+)

Um jogo de terminal escalável em C, projetado para evoluir do básico absoluto (Week 1) até estruturas de dados avançadas (Week 5) e além.

## Como compilar e rodar

```bash
make          # compila com flags estritas (-Wall -Wextra -Werror -std=c11)
make run      # compila e executa ./jogo-cli
make sanitize # compila com AddressSanitizer e UBSan
make clean    # remove binário compilado
```

---

## Roadmap Evolutivo

### Fase 1: O Motor de Combate 1v1 (Week 1 — C Básico)
- **Foco:** variáveis, condicionais, loops (`do-while`, `while`), `switch`, funções e aleatoriedade (`rand`, `srand`, `time`).
- **O que construir:** Batalha por turnos entre Herói e Monstro (Atacar, Defender, Usar Poção, Fugir), com dano variável e validação de entrada.

### Fase 2: Herói, Inventário e Flags de Terminal (Week 2 — Arrays, Strings e `argc`/`argv`)
- **Foco:** arrays, strings (`\0`, `fgets`, `<string.h>`, `<ctype.h>`), `argc`/`argv`.
- **O que construir:** Nome do herói formatado, inventário com arrays paralelos, log de eventos e modos via terminal (`./jogo-cli --hard --seed 42`).

### Fase 3: Structs, Bestiário e Ranking (Week 3 — Algoritmos)
- **Foco:** `typedef struct`, Selection/Bubble/Merge Sort, Linear e Binary Search, Big O.
- **O que construir:** `struct Entidade` e `struct Item`, ordenação de inventário por poder/raridade, busca de itens e placar de pontuação ordenado.

### Fase 4: Mapa Dinâmico, Ponteiros e Save/Load (Week 4 — Memória)
- **Foco:** ponteiros (`Entidade *`), `malloc`/`calloc`/`realloc`/`free`, `FILE *` (`fwrite`/`fread`).
- **O que construir:** Combate alterando HP via ponteiros, salas/mapa dinâmico na Heap e sistema de Save/Load em arquivo (`save.dat`) com 0 vazamentos.

### Fase 5: Mundo Escalável em O(1) (Week 5 — Estruturas de Dados)
- **Foco:** Hash Table + Linked Lists (`node *next`).
- **O que construir:** Enciclopédia/Catálogo de monstros e itens em Hash Table ($O(1)$) e fila/lista encadeada de efeitos ativos por turno (veneno, escudo, regeneração).

### Expansão Indefinida (Pós-CS50x)
- Geração procedural de masmorra (matriz 2D + BFS/DFS), múltiplas classes, sistema de quests, TUI colorida/em tempo real com `ncurses`.
