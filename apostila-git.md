# Apostila de Estudo em Git — Projeto `jogo-cli`

> **Objetivo:** Aprender Git na prática versionando cada avanço, refatoração e *milestone* do `jogo-cli`.

---

## Módulo 1: Os 3 Estados do Git e seu Primeiro Commit

### 1.1 Por que usar Git?
Sem Git, se você tentar uma feature grande e quebrar o código, precisa dar `Ctrl+Z` até perder a paciência. Com Git, você tira **fotos (snapshots)** exatas do projeto em momentos em que ele está compilando e funcionando — e pode voltar ou comparar mudanças a qualquer hora.

### 1.2 As 3 áreas do Git
1. **Working Directory (Diretório de Trabalho):** seus arquivos atuais na pasta (`src/main.c`, `Makefile`, etc.).
2. **Staging Area (Área de Preparação):** a "bandeja" onde você escolhe *quais* arquivos alterados vão entrar na próxima foto (`git add`).
3. **Repository / Histórico (`.git/`):** o banco de fotos permanentes já salvas (`git commit`).

### 1.3 Comandos essenciais do Módulo 1

| Comando | O que faz |
| :--- | :--- |
| `git init` | Transforma a pasta atual em um repositório Git (cria a pasta oculta `.git/`). |
| `git status` | Mostra o estado atual: arquivos modificados, novos (*untracked*) e o que está na bandeja (*staged*). |
| `git add <arquivo>` | Coloca um arquivo específico na bandeja (`git add .` coloca todos os não-ignorados pelo `.gitignore`). |
| `git commit -m "mensagem"` | Tira a foto permanente de tudo que está na bandeja, com uma mensagem curta explicando o porquê. |
| `git log --oneline` | Lista o histórico de commits de forma resumida. |
| `git diff` | Mostra linha por linha o que você alterou desde o último commit (antes do `git add`). |

### 1.4 O papel do `.gitignore`
Arquivos binários compilados (`jogo-cli`, `*.o`) e arquivos pesados (como PDFs) não devem ir para o histórico de código-fonte. O arquivo `.gitignore` diz ao `git status` e ao `git add` para ignorá-los automaticamente.
*(Dica: verifique se `*.pdf` está no `.gitignore` antes de rodar `git add .` para não versionar os 7 MB do livro!)*

---

### Tarefa Prática 1 (Mão na massa com Git)
Dentro da pasta `jogo-cli`, execute passo a passo:
1. `git init`
2. `git status` (observe o que aparece — e veja se o PDF está listado!)
3. Se quiser ignorar PDFs, adicione `*.pdf` ao `.gitignore`.
4. `git add Makefile README.md apostila.md apostila-git.md .gitignore src/main.c` (ou `git add .` após ajustar o `.gitignore`).
5. `git status` novamente (confira os arquivos em verde na bandeja!).
6. `git commit -m "feat: motor de combate com 3 monstros em sequencia"`
7. `git log --oneline`
