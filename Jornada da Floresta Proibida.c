#include <stdio.h>
#include <stdlib.h>
#include <time.h> 

void final_game(int vida, int vacina, int pontuacao, int passagem);

int main() {
    srand(time(NULL)); 

    int vida_do_jogador = 100;
    int energia = 50;
    int pontuacao = 0;
    int escolha;
    char nome_do_jogador[50]; 

    int item_vacina = 1;
    int item_faca = 0;
    int item_curativos = 0;
    int item_provisoes = 0;
    int item_passagem = 0; 

    printf("==============================================\n");
    printf("BEM-VINDO(A) A JORNADA DA FLORESTA PROIBIDA\n");
    printf("==============================================\n");
    printf("Premissa: Voce e o(a) unico(a) portador(a) da **Vacina** para salvar seu vilarejo.\n");
    printf("Seu objetivo e atravessar a perigosa Floresta Proibida com a Vacina intacta.\n");
    printf("Faca boas escolhas para manter sua **Vida** alta e sua **Energia** estavel.\n");
    printf("A cada decisao, voce molda seu destino!\n");
    printf("----------------------------------------------\n");
    
    printf("A jornada da Floresta Proibida\n");
    printf("Digite o nome do jogador:\n");
    scanf("%s", nome_do_jogador);

    printf("\n[DESISAO 1 : RIO]\n");
    printf("Vida: %d | Energia: %d | Curativos: %d\n", vida_do_jogador, energia, item_curativos);
    printf("Avancando na floresta, voce ve um rio caudaloso.\n");
    printf("Voce precisa atravessar. O que voce fara?\n"); 

    printf("1 - Tentar nadar pelo rio (Alto custo de energia)\n");
    printf("2 - Atravessar pela ponte de cordas velha (Risco de dano)\n");
    printf("3 - Procurar um atalho pela margem (Custo de energia e chance de item)\n");

    printf("Digite sua escolha (1, 2, 3):\n");
    scanf("%d", &escolha);


    if (escolha == 1) {
        energia -= 20;
        printf("\nVoce se joga na agua. E exaustivo, mas voce atravessa.\n");
        printf("Voce perde 20 de energia. Energia atual: %d\n", energia); 
    }
    else if (escolha == 2) { 
        printf("\nVoce sobe na ponte. As cordas rangem...\n");
        if (rand() % 2 == 0) {
            vida_do_jogador -= 15;
            printf("A ponte cede! Voce se machuca ao se segurar.\n");
            printf("Voce perde 15 de vida. Vida atual: %d\n", vida_do_jogador);
        } else {
            printf("Voce consegue atravessar a ponte com cautela e sem sofrer dano.\n");
        }
    }
    else if (escolha == 3) { 
        energia -= 5;
        item_faca = 1;
        pontuacao += 5;

        printf("\nVoce segue a margem e encontra um caminho de pedras.\n");
        printf("Voce encontra uma Faca enferrujada! (Faca adicionada - item_faca = 1)\n");
        printf("Voce perde 5 de Energia. Energia atual %d\n", energia);
    }
    else {
        vida_do_jogador -= 5;
        printf("\nVoce perde tempo e hesita. Uma picada de inseto de distrai.\n");
        printf("Voce perde 5 de vida. Vida atual %d\n", vida_do_jogador);
    }

    if (vida_do_jogador <= 0) { 
        printf("\nSeu corpo nao aguenta mais. Voce sucumbe aos ferimentos. FIM DE JOGO \n");
        return 0;
    }
    
    printf("\n\n-------------------------------------------------\n");
    printf("=== BATALHA CONTRA GOBLINS (Decisao 2) ===\n");
    printf("Ao atravessar a floresta, voce ve um grupo de goblins armados.\n");
    printf("1 - Se esconder e esperar eles irem embora (+ Energia, + Pontuacao)\n");
    printf("2 - Atacar para pegar provisoes (Risco de Dano, Chance de Curativos/Provisoes)\n");
    printf("Escolha: ");
    scanf("%d", &escolha);

   if (escolha == 1) {
    energia += 5;
    pontuacao += 5;
    printf("\nVoce segue em seguranca. Energia +5 | Pontuacao +5.\n");
} 
else if (escolha == 2) {
    printf("\nVoce decide atacar!\n");
    // Reduzi um pouco a vida base dos goblins para facilitar
    int vida_inimigo = 20 + rand() % 10; 
    int dano_jogador; 
    int dano_inimigo; 
    int rodada = 1;

    // O loop garante que a luta continue até alguem chegar a 0 de vida
    while (vida_inimigo > 0 && vida_do_jogador > 0) {
        printf("\n--- Rodada %d ---\n", rodada);
        printf("Sua vida: %d | Vida dos goblins: %d | Curativos: %d\n", vida_do_jogador, vida_inimigo, item_curativos);
        printf("1 - Atacar\n2 - Defender\n3 - Usar Curativo\nEscolha sua acao: ");
        scanf("%d", &escolha);

        if (escolha == 1) {
            // Aumentei o dano mínimo para o jogador ganhar mais rápido
            dano_jogador = (item_faca) ? 15 + rand() % 10 : 10 + rand() % 5;
            vida_inimigo -= dano_jogador;
            printf("Voce ataca, causando %d de dano!\n", dano_jogador);
        } 
        else if (escolha == 2) {
            dano_inimigo = (5 + rand() % 6) / 2; 
            vida_do_jogador -= dano_inimigo;
            printf("Voce se defende! Sofre apenas %d de dano.\n", dano_inimigo);
        } 
        else if (escolha == 3) {
            if (item_curativos > 0) {
                vida_do_jogador += 25; // Aumentei a cura para 25
                item_curativos--;
                printf("Voce usa um curativo. +25 Vida. (Restantes: %d)\n", item_curativos);
            } else {
                printf("Sem curativos! Voce perde o turno procurando.\n");
            }
        }

        // Contra-ataque dos Goblins (só se eles não morreram e voce nao defendeu)
        if (vida_inimigo > 0 && escolha != 2) { 
            dano_inimigo = 4 + rand() % 5; // Reduzi um pouco o dano deles
            vida_do_jogador -= dano_inimigo;
            printf("Os goblins contra-atacam: %d de dano!\n", dano_inimigo);
        }
        
        rodada++;
    }

    // Resultados finais da batalha
    if (vida_do_jogador <= 0) {
        printf("\nVoce foi derrotado em combate! FIM DE JOGO.\n");
        return 0;
    } else {
        printf("\nVICTORIA! Voce derrotou os goblins e saqueou o acampamento!\n");
        item_provisoes += 2; // Recompensa maior
        item_curativos++;
        pontuacao += 30;
        printf("Ganhou 2 Provisoes e 1 Curativo! Pontuacao +30\n");
    }
}

    printf("\n\n-------------------------------------------------\n");
    printf("=== OBSTACULO: LOBO FERIDO (Decisao 3) ===\n");
    printf("Vida: %d | Energia: %d | Curativos: %d\n", vida_do_jogador, energia, item_curativos);
    printf("Voce encontra um lobo ferido bloqueando um atalho.\n");
    printf("1 - Curar o lobo com um curativo (Ganha Item de Passagem, + Pontuacao)\n");
    printf("2 - Matar o lobo e pegar provisoes proximas (Ganha Provisoes, - Pontuacao)\n");
    printf("Escolha: ");
    scanf("%d", &escolha);

    if (escolha == 1) {
        if (item_curativos > 0) {
            item_curativos--;
            item_passagem = 1; 
            pontuacao += 20;
            printf("\nO lobo te da o Medalhao de Passagem em gratidao. Curativo -1 | Pontuacao +20.\n");
        } else {
            pontuacao -= 5;
            printf("\nVoce nao tem curativos. O lobo se afasta. Pontuacao -5.\n");
        }
    } 
    else if (escolha == 2) {
        item_provisoes += 2;
        vida_do_jogador += 10; 
        pontuacao -= 15;
        printf("\nVoce mata o lobo. Ganhou 2 Provisoes | Vida +10 | Pontuacao -15.\n");
    } 
    else {
        energia -= 10;
        pontuacao -= 5;
        printf("\nVoce hesita. Energia -10 | Pontuacao -5.\n");
    }
    
    printf("\n\n--- FIM DA JORNADA ---\n");
    printf("Status final: Vida %d | Energia %d | Pontuacao %d | Curativos %d\n",
             vida_do_jogador, energia, pontuacao, item_curativos);
    
    final_game(vida_do_jogador, item_vacina, pontuacao, item_passagem); 
    
    return 0;
}

void final_game(int vida, int vacina, int pontuacao, int passagem) {
    printf("\n\n==============================================\n");
    printf("         FIM DA JORNADA AVENTUREIRO\n");
    printf("==============================================\n");

    if (passagem == 1 && vacina == 1 && vida > 70 && pontuacao >= 50) {
        printf("VOCE NAO APENAS SALVOU SEU POVO, MAS TAMBEM TROUXE PAZ A FLORESTA!\n");
        printf("Com o medalhao de passagem, voce sela uma alianca com a natureza.\n");
        printf("[FINAL LENDARIO E PACIFICADOR]\n");
    }
    else if (vacina == 1 && vida > 50 && pontuacao >= 30) {
        printf("VOCE CHEGOU AO VILAREJO!!, COM A VACINA E AINDA TEM ENERGIA PARA AJUDAR\n");
        printf("Voce e aclamado como heroi(ina) e o seu nome sera lembrado entre as Lendas\n");
        printf("[FINAL VITORIOSO E HEROICO]\n");
    }
    else if (vacina == 1 && vida > 0) {
        printf("VOCE CHEGOU AO VILAREJO!!, exausto(a) e ferido(a), mas trouxe a vacina intacta\n");
        printf("A missao foi cumprida, mas a jornada foi custosa, voce chega e descansa para se recuperar\n");
        printf("[FINAL VITORIOSO, MAS CANSATIVO]\n");
    } 
    else if (vacina == 0 && vida > 0) {
        printf("VOCE CHEGA AO VILAREJO!!, mas o desespero toma conta voce perdeu a vacina em sua jornada.\n");
        printf("VOCE SE TORNA A VERGONHA DO SEU POVO!!, a floresta tirou a unica chance de salvar seu povo.\n");
        printf("[FINAL AMARGO/NEUTRO]\n");
    }
    else {
        printf("VOCE CAMBALEIA E CAI A POUCOS METROS DO VILAREJO!!, sua vida se esvazia\n");
        printf("Voce chegou perto mas a floresta venceu!!\n");
        printf("[FINAL DERROTA ]\n");
    }

    printf("Pontuacao final: %d\n", pontuacao);
}