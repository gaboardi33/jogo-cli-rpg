#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#define CURA_POCAO 25
#define BONUS_HP_HARD 30
#define NERF_HP_EASY 15

//mecanicas do jogo
int rolar_dado(int min, int max);
int ler_int_positivo(const char *mensagem);

//sprites dos monstros
void desenhar_slime(int frame);
void desenhar_esqueleto(int frame);
void desenhar_beholder(int frame);


int main(int argc, char *argv[])
{
  printf("jogo-cli - Fase 1: Motor de Combate\n");

  int hero_hp = 100;
  int hero_max_hp = 100;
  int dano_heroi = 0;
  
  int opcao = 0;
  int pocoes = 3;
  bool fugiu = false;
  char hero_name[32];
  int total_monstros =3;

  //estatisticas da run
  int total_damage = 0;
  int turnos_totais = 0;
  int defeated_monsters = 0;

  const char *monstros_nome[] = {"Slime", "Esqueleto", "Beholder"};
  int monster_hp[] = {60, 80, 120};
  int dano_monstro = 0;
  int dano_monstro_max[] = {10, 14, 18};
  int monstro_drop_pocao[] = {1, 2, 0};

  srand((unsigned int)time(NULL));

  for (int i = 1; i < argc; i++)
  {
    if (strcmp(argv[i], "--hard") == 0)
    {
      for (int j = 0; j < total_monstros; j++){
        monster_hp[j] += BONUS_HP_HARD;
        pocoes = 1;
      }
    }
    else if (strcmp(argv[i], "--easy") == 0)
    {
      for (int j = 0; j < total_monstros; j++)
      {
        monster_hp[j] -= NERF_HP_EASY;
        pocoes = 5;
      }
    }
    else if (strcmp(argv[i], "--help") == 0)
    {
      printf("Uso: %s [opcoes]\n", argv[0]);
      printf("Opcoes:\n");
      printf("  --hard   Inicia no modo dificil (1 pocao, monstros +30 HP)\n");
      printf("  --easy   Inicia no modo facil (5 pocoes, monstros nerfados -15 HP)\n");
      printf("  --help   Exibe esta ajuda e sai\n");
      return 0;
    }
  }
  do
  {
    printf("Ah ouvi falar de voce, mas me falha a memoria, seu nome eh....\n");
    fgets(hero_name, sizeof(hero_name), stdin);
    hero_name[strcspn(hero_name, "\n")] ='\0';
    hero_name[0] = toupper((unsigned char)hero_name[0]);
  }
  while (strlen(hero_name) == 0);
  

  for (int i = 0; i < total_monstros; i++){
    while (hero_hp > 0 && monster_hp[i] > 0 && !fugiu)
    {
      switch(i)
      {
      case 0:
        desenhar_slime(rolar_dado(0,2));
        break;
      case 1:
        desenhar_esqueleto(rolar_dado(0,2));
        break;
      case 2:
        desenhar_beholder(rolar_dado(0,2));
        break;
      }
      
      printf("\n%s: %d | %s: %d | Pocoes: %d\n\n",hero_name, hero_hp, monstros_nome[i] ,monster_hp[i], pocoes);

      printf("\nEscolha uma opcao no menu:\n");
      printf("1. Atacar     2. Defender\n");
      printf("3. Pocao      4. Fugir\n");
      opcao = ler_int_positivo("Opção: ");

      bool defendendo = false;
      bool acao_valida = true;

      switch(opcao)
      {
      case 1:
        dano_heroi = rolar_dado(5, 15);
        if(rolar_dado(1,20) >= 18)
        {
          dano_heroi *= 2;
          printf("\033[1;33m");
          printf("GOLPE CRITICO!\n");
        }
        total_damage += dano_heroi;
        printf("Voce causou %d de dano\n", dano_heroi);
        printf("\033[0m");
        monster_hp[i] -= dano_heroi;
        
        if(monster_hp[i] < 0)
          monster_hp[i] = 0;
        break;
      case 2:
        printf("Voce tentou se defender\n");
        defendendo = true;
        break;
      case 3:
        if(pocoes > 0)
        {
          printf("Voce usou uma pocao\n");
          pocoes--;
          hero_hp += CURA_POCAO;
          printf("A pocao te curou %d HP!\n", CURA_POCAO);

          if(hero_hp > hero_max_hp)
            hero_hp = hero_max_hp;
          }
          else
          {
            printf("Voce nao tem mais pocoes\n");
          }
        break;
      case 4:
        fugiu = true;
        break;
      default:
        acao_valida = false;
        printf("Opcao Invalida\n");
        break;
      }

      


      //aqui vai ficar a parte que se repete em todos os cases
        if(monster_hp[i] > 0 && !fugiu && acao_valida)
        {
          dano_monstro = rolar_dado(5, dano_monstro_max[i]);
          if(defendendo)
            dano_monstro /= 2;
          hero_hp -= dano_monstro;
          printf("O monstro causou %d de dano\n", dano_monstro);
          if(hero_hp < 0)
          hero_hp = 0;
          turnos_totais++;
        }

      printf("Aperte ENTER para prosseguir\n");

      getchar();  
    }
    if (hero_hp <= 0 || fugiu)
      {
        break;
      }
    defeated_monsters++;
    pocoes += monstro_drop_pocao[i];
    printf("%s dropou %d pocoes", monstros_nome[i], monstro_drop_pocao[i]);
    getchar();
  }

  
  if(fugiu == true)
  {
    printf("Voce fugiu da batalha\n");
    return 0;
  }
  else if (hero_hp > 0)
  {
    printf("Vitoria!\n");
  }
  else
    printf("Game Over\n");

  printf("\nEstatisticas da partida:\n");
  printf("Total de dano Causado: %d pts\n", total_damage);
  printf("Monstros derrotados: %d \n", defeated_monsters);
  printf("Turnos: %d\n", turnos_totais);


  return 0;
}



//função que rola o dado do dano do monstro
int rolar_dado(int min, int max)
{
  return min + (rand() % (max - min + 1));
}

//Sprite de uma Slime
void desenhar_slime(int frame) {
  // Limpa o terminal e move o cursor para o topo (padrão ANSI)
  printf("\033[H\033[J");

  // Ativa a cor verde brilhante
  printf("\033[1;32m");

  if (frame == 0) {
      // Quadro 1: Repouso
      printf("                 \n");
      printf("      _____      \n");
      printf("    /       \\    \n");
      printf("   |  o   o  |   \n");
      printf("  |    ___    |  \n");
      printf("   \\_________/   \n");
  }
  else if (frame == 1) {
      // Quadro 2: Esticada (Início do pulo)
      printf("       ___       \n");
      printf("      /   \\      \n");
      printf("     | o o |     \n");
      printf("     |  _  |     \n");
      printf("     |     |     \n");
      printf("      \\___/      \n");
  }
  else if (frame == 2) {
      // Quadro 3: Achatada (Impacto no chão)
      printf("                 \n");
      printf("                 \n");
      printf("                 \n");
      printf("    _________    \n");
      printf("  /   o   o   \\  \n");
      printf(" |_____________| \n");
  }

  // Reseta a cor do terminal para o padrão
  printf("\033[0m");
  fflush(stdout); // Força a impressão imediata no buffer
}

//Sprite do esqueleto
void desenhar_esqueleto(int frame) {
    // Limpa o terminal e move o cursor para o topo
    printf("\033[H\033[J");

    // Ativa a cor branca brilhante (ossos)
    printf("\033[1;37m");

    if (frame == 0) {
        // Quadro 1: Repouso / Guarda (8 linhas x 19 colunas)
        printf("                   \n");
        printf("       .---.       \n");
        printf("      ( x x )      \n");
        printf("       \\ = /       \n");
        printf("      --|-|--   |  \n");
        printf("     /  | |  \\  |  \n");
        printf("        / \\    -+- \n");
        printf("      _/   \\_   |  \n");
    }
    else if (frame == 1) {
        // Quadro 2: Preparando ataque / Erguendo espada
        printf("                |  \n");
        printf("       .---.    |  \n");
        printf("      ( x x )  -+- \n");
        printf("       \\ = /   /   \n");
        printf("      --|-|-- /    \n");
        printf("     /  | |        \n");
        printf("        / \\        \n");
        printf("      _/   \\_      \n");
    }
    else if (frame == 2) {
        // Quadro 3: Golpe horizontal (Estocada/Corte)
        printf("                   \n");
        printf("                   \n");
        printf("        .---.      \n");
        printf("       ( x x )     \n");
        printf("        \\ = /      \n");
        printf("      ---|-|--+====\n");
        printf("     /   / \\       \n");
        printf("       _/   \\_     \n");
    }

    // Reseta a cor do terminal
    printf("\033[0m");
    fflush(stdout);
}

void desenhar_beholder(int frame) {
    // Limpa o terminal e move o cursor para o topo
    printf("\033[H\033[J");

    // Ativa a cor magenta brilhante (aberração arcana)
    printf("\033[1;35m");

    if (frame == 0) {
        // Quadro 1: Flutuando - Posição base (12 linhas x 25 colunas)
        printf("                         \n");
        printf("    (o)   (o)   (o)      \n");
        printf("      \\    |    /        \n");
        printf("   (o)--.-----.--(o)     \n");
        printf("       /  ___  \\         \n");
        printf("      |  / @ \\  |        \n");
        printf("      |  \\___/  |        \n");
        printf("       \\ VVVVV /         \n");
        printf("        \\^^^^^/          \n");
        printf("         '---'           \n");
        printf("                         \n");
        printf("                         \n");
    }
    else if (frame == 1) {
        // Quadro 2: Levitando para cima e tentáculos agitados
        printf("   (o)    (o)    (o)     \n");
        printf("     \\     |     /       \n");
        printf("  (o)---.-----.---(o)    \n");
        printf("       /  ___  \\         \n");
        printf("      |  / @ \\  |        \n");
        printf("      |  \\___/  |        \n");
        printf("       \\ VVVVV /         \n");
        printf("        \\^^^^^/          \n");
        printf("         '---'           \n");
        printf("                         \n");
        printf("                         \n");
        printf("                         \n");
    }
    else if (frame == 2) {
        // Quadro 3: Ataque - Disparo do olho central e boca aberta
        printf("                         \n");
        printf("    (o)   (o)   (o)      \n");
        printf("      \\    |    /        \n");
        printf("   (o)--.-----.--(o)     \n");
        printf("       /  ___  \\         \n");
        printf("      |  /(*)\\==+========\n");
        printf("      |  \\___/  |        \n");
        printf("       \\ VVVVV /         \n");
        printf("        |     |          \n");
        printf("        /^^^^^\\          \n");
        printf("         '---'           \n");
        printf("                         \n");
    }

    // Reseta a cor do terminal
    printf("\033[0m");
    fflush(stdout);
}

int ler_int_positivo(const char *mensagem)
{
  int valor = -1;
  int lidos = 0;

  do
  {
    printf("%s", mensagem);
    lidos = scanf("%d", &valor);

    int c;
    while((c = getchar()) != '\n' && c != EOF)
    {
    }

    if (lidos != 1 || valor < 0)
    {
      printf("Entrada invalida! Digite um numero entre as opções 1, 2, 3 ou 4.\n");
    }  
  }
  while (lidos != 1 || valor < 0);
  return valor;
}