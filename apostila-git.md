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

---

## Módulo 3: Padrão de Mercado — *Conventional Commits*

O mercado usa o padrão **Conventional Commits** para deixar o histórico legível e até automatizar geração de *changelogs* e versões.

### 3.1 Estrutura padrão
```text
<tipo>(<escopo opcional>): <descrição curta no imperativo>
```
- **Regras de ouro:**
  - Tudo em minúsculo após os dois pontos (`:`), **sem ponto final**.
  - Use o **verbo no imperativo/presente** (*"adiciona"*, *"corrige"*, *"remove"*), como uma ordem do que o commit faz ao código.
  - Tente manter em até ~50–72 caracteres.
  - **Escopo (opcional):** indica a área afetada, ex.: `feat(combate): ...`, `fix(stdin): ...`.

### 3.2 Principais tipos

| Tipo | Significado | Exemplo prático no `jogo-cli` |
| :--- | :--- | :--- |
| **`feat`** | *Feature* — nova funcionalidade visível para o usuário/jogador. | `feat: adiciona drop de pocoes ao derrotar monstros` |
| **`fix`** | Correção de um bug ou comportamento errado. | `fix: impede loop de continuar apos fuga` |
| **`refactor`** | Reorganização interna do código **sem mudar o comportamento** (ex.: extrair função, migrar para `struct`). | `refactor(combate): extrai contra-ataque do switch` |
| **`docs`** | Alterações apenas em documentação (`README.md`, `apostila.md`, comentários). | `docs: atualiza apostila com modulo de github` |
| **`style`** | Formatação visual do código (espaços, indentação, chaves) sem alterar lógica. | `style: alinha indentacao do switch no main` |
| **`chore`** | Tarefas de manutenção/infraestrutura que não são código de produto (`.gitignore`, limpeza de arquivos). | `chore: ignora arquivos temporarios e pdf no gitignore` |
| **`build`** | Mudanças no processo de compilação ou dependências (`Makefile`, flags do `gcc`). | `build: adiciona flag sanitize no Makefile` |
| **`perf`** | Melhoria de performance/complexidade (ex.: trocar busca linear por Hash Table na Fase 5). | `perf(itens): substitui busca linear por hash table` |
| **`test`** | Adição ou ajuste de testes automatizados. | `test: adiciona script de teste de combate` |

### 2.5 Por trás dos panos: SSH e cada comando de publicação

1. **O que é SSH (*Secure Shell*) e Chave Pública vs Privada?**
   - É um protocolo de comunicação criptografada pela rede. Em vez de usar senha, ele usa um **par de chaves**:
     - **Chave Privada (`~/.ssh/id_ed25519`):** fica guardada **só no seu PC** e nunca deve ser compartilhada.
     - **Chave Pública (`~/.ssh/id_ed25519.pub`):** funciona como um "cadeado" que você cola no GitHub.
   - Na conexão, o GitHub envia um desafio criptografado que só a sua chave privada consegue assinar — provando quem você é sem trafegar senha nenhuma.
2. **`ssh -T git@github.com`:** testa a autenticação SSH sem tentar abrir um shell interativo no servidor (`-T` desativa alocação de terminal).
3. **`git branch -M main`:nomedousuario/nomedorepositorio** renomeia a branch principal local (que nasceu como `master`) para `main` (padrão atual do GitHub). `-M` significa *move/rename*.
4. **`git remote add origin <url>`:** salva a URL do repositório remoto dentro de `.git/config` com o apelido **`origin`**.
5. **`git push -u origin main`:** envia seus commits locais para a branch `main` do remoto `origin`. A flag **`-u`** (*--set-upstream*) grava o vínculo entre a `main` local e a `main` remota — nas próximas vezes, basta digitar `git push`.

### 2.6 Listando commits e ritmo de `commit` vs `push`
- **Listar histórico:**
  - `git log --oneline`: 1 linha por commit (hash curto + mensagem).
  - `git log`: histórico completo (autor, data e hora).
  - `git log -n 5 --oneline`: apenas os últimos 5 commits.
- **Commits locais vs `git push`:**
  - O Git é distribuído: você pode fazer quantos commits locais quiser (10, 20, 50), inclusive sem internet.
  - Quando rodar **`git push`**, todos os commits locais pendentes são enviados de uma vez para o GitHub **na sequência exata** em que foram criados.
  - **Boa prática:** faça **commits locais pequenos e frequentes** (cada vez que algo compila e funciona) e faça **`git push`** ao concluir uma etapa, no fim do dia, ou quando quiser backup na nuvem.

### 2.7 Como o Git sabe para qual repositório enviar (`git remote -v`)
- Cada pasta onde você roda `git init` ganha sua própria pasta oculta **`.git/`**.
- O comando `git remote add origin <URL>` grava a URL **apenas dentro de `.git/config` daquele projeto específico**.
- Em outro projeto (outra pasta), o `origin` aponta para outro repositório do GitHub — eles nunca se misturam.
- Para conferir a qualquer momento para onde o diretório atual está apontando, rode:
  ```bash
  git remote -v
  ```

---

## Módulo 4: Fluxo Completo — Da Configuração Inicial até o `git push`

```text
=====================================================================
 1) UMA VEZ NA MÁQUINA (vale para todos os seus projetos)
=====================================================================
   git config --global user.name "Seu Nome"
   git config --global user.email "seu@email.com"
   (garantir chave SSH ~/.ssh/id_ed25519.pub cadastrada no GitHub)
   Testar: ssh -T git@github.com


=====================================================================
 2) UMA VEZ POR PROJETO (na raiz da pasta, ex: jogo-cli/)
=====================================================================
   git init
   (criar/ajustar .gitignore antes do primeiro add!)
   git add -A
   git commit -m "feat: commit inicial"
   git branch -M main
   (criar repositório vazio no GitHub)
   git remote add origin git@github.com:USUARIO/jogo-cli.git
   git push -u origin main


=====================================================================
 3) CICLO DO DIA A DIA (sempre que avançar no código)
=====================================================================
   [ Editar código em src/main.c ]
               |
               v
   [ Testar: make run / make sanitize ]
               |
               v
   [ git status / git diff ]  <-- conferir o que mudou
               |
               v
   [ git add -A ]             <-- coloca na bandeja (Staging)
               |
               v
   [ git commit -m "tipo: descricao" ]  <-- foto local
               |
       (repete quantas vezes quiser localmente)
               |
               v
   [ git push ]               <-- sobe todos os commits pendentes
```

### Resumo rápido de frequência:
- **1x por PC:** `git config --global` + chave SSH no GitHub.
- **1x por projeto:** `git init` + `git branch -M main` + `git remote add origin` + `git push -u origin main`.
- **A cada feature/correção:** `git add` → `git commit`.
- **Ao fechar uma etapa/sessão:** `git push`.
