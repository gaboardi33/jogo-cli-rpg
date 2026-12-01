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

### 1.5 Configuração inicial de identidade (1ª vez na máquina)
Se o Git exibir `Author identity unknown`, configure seu nome e e-mail uma única vez com `--global`:
```bash
git config --global user.name "Seu Nome"
git config --global user.email "seu@email.com"
```
Depois, repita o comando `git commit -m "..."`.

---

## Módulo 2: GitHub (Repositório Remoto, SSH e `push`)

### 2.1 Git vs GitHub
- **Git:** é o programa local na sua máquina que guarda o histórico (`.git/`). Funciona até sem internet.
- **GitHub:** é o servidor na nuvem onde você hospeda uma cópia do seu repositório para backup, portfólio e colaboração.

### 2.2 Autenticação via SSH (sem digitar senha toda hora)
Você já possui uma chave pública SSH em `~/.ssh/id_ed25519.pub`.
1. Para ver a chave no terminal:
   ```bash
   cat ~/.ssh/id_ed25519.pub
   ```
2. Se ainda não cadastrou no GitHub: vá em **GitHub → Settings → SSH and GPG keys → New SSH key**, cole o texto e salve.
3. Teste a conexão:
   ```bash
   ssh -T git@github.com
   ```
   *(Deve responder `Hi SEU_USUARIO! You've successfully authenticated...`).*

### 2.3 Conectando o repositório local ao GitHub
1. Crie um repositório vazio no GitHub chamado **`jogo-cli`** (sem marcar README/gitignore, pois você já tem os seus localmente).
2. No terminal, dentro da pasta `jogo-cli`, conecte o remoto (apelidado de **`origin`**) e envie seu primeiro commit:
   ```bash
   git branch -M main
   git remote add origin git@github.com:SEU_USUARIO/jogo-cli.git
   git push -u origin main
   ```
   - `origin`: apelido padrão do repositório remoto.
   - `-u` (*upstream*): vincula sua branch `main` local à `main` do GitHub. Da próxima vez, basta rodar `git push`.

### 2.4 Fluxo diário após cada passo do `jogo-cli`
1. Codou e testou com `make run`?
2. Confira o que mudou: `git status` e `git diff`
3. Coloque na bandeja: `git add <arquivo>`
4. Salve a foto local: `git commit -m "mensagem"`
5. Envie para a nuvem: `git push`
