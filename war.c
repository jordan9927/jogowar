#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Estrutura para representar um território no jogo
typedef struct {
    char nome[30];    // Nome do território
    char cor[10];     // Cor do jogador que controla
    int tropas;       // Número de tropas no território
} Territorio;

// Função para exibir todos os territórios do mapa
void exibirMapa(Territorio* mapa, int tamanho) {
    printf("\n========== MAPA DO JOGO WAR ==========\n");
    for (int i = 0; i < tamanho; i++) {
        printf("%d. %s | Cor: %s | Tropas: %d\n", 
               i + 1, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
    printf("======================================\n\n");
}

// Função para exibir a missão do jogador
void exibirMissao(char* missao) {
    printf("\n>>> SUA MISSAO: %s <<<\n\n", missao);
}

// Função para atribuir uma missão aleatória ao jogador
void atribuirMissao(char* destino, char* missoes[], int totalMissoes) {
    // Sorteia um índice aleatório
    int indice = rand() % totalMissoes;
    // Copia a missão sorteada para a variável de destino
    strcpy(destino, missoes[indice]);
}

// Função para verificar se a missão foi cumprida (lógica simplificada)
int verificarMissao(char* missao, Territorio* mapa, int tamanho, char* corJogador) {
    // Exemplo 1: Conquistar 3 territórios seguidos
    if (strstr(missao, "3 territorios seguidos") != NULL) {
        int consecutivos = 0;
        int maxConsecutivos = 0;
        
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0) {
                consecutivos++;
                if (consecutivos > maxConsecutivos) {
                    maxConsecutivos = consecutivos;
                }
            } else {
                consecutivos = 0;
            }
        }
        return maxConsecutivos >= 3;
    }
    
    // Exemplo 2: Eliminar todas as tropas de uma cor específica
    if (strstr(missao, "cor vermelha") != NULL) {
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, "Vermelho") == 0) {
                return 0; // Ainda existem territórios vermelhos
            }
        }
        return 1; // Todas as tropas vermelhas foram eliminadas
    }
    
    // Exemplo 3: Conquistar 5 territórios
    if (strstr(missao, "5 territorios") != NULL) {
        int contador = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0) {
                contador++;
            }
        }
        return contador >= 5;
    }
    
    // Exemplo 4: Ter 20 tropas no total
    if (strstr(missao, "20 tropas") != NULL) {
        int totalTropas = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0) {
                totalTropas += mapa[i].tropas;
            }
        }
        return totalTropas >= 20;
    }
    
    // Exemplo 5: Dominar territórios específicos
    if (strstr(missao, "Brasil e Argentina") != NULL) {
        int brasilDominado = 0;
        int argentinaDominada = 0;
        
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].nome, "Brasil") == 0 && 
                strcmp(mapa[i].cor, corJogador) == 0) {
                brasilDominado = 1;
            }
            if (strcmp(mapa[i].nome, "Argentina") == 0 && 
                strcmp(mapa[i].cor, corJogador) == 0) {
                argentinaDominada = 1;
            }
        }
        return brasilDominado && argentinaDominada;
    }
    
    return 0; // Missão não cumprida
}

// Função para simular um ataque entre territórios
void atacar(Territorio* atacante, Territorio* defensor) {
    printf("\n>>> ATAQUE: %s (%s) ataca %s (%s) <<<\n", 
           atacante->nome, atacante->cor, defensor->nome, defensor->cor);
    
    // Verifica se o ataque é válido
    if (strcmp(atacante->cor, defensor->cor) == 0) {
        printf("Erro: Nao pode atacar territorio da mesma cor!\n");
        return;
    }
    
    if (atacante->tropas < 2) {
        printf("Erro: Precisa ter pelo menos 2 tropas para atacar!\n");
        return;
    }
    
    // Simula rolagem de dados (1 a 6)
    int dadoAtacante = (rand() % 6) + 1;
    int dadoDefensor = (rand() % 6) + 1;
    
    printf("Dado do atacante: %d | Dado do defensor: %d\n", 
           dadoAtacante, dadoDefensor);
    
    // Determina o resultado do ataque
    if (dadoAtacante > dadoDefensor) {
        printf("Atacante VENCEU!\n");
        
        // Transfere metade das tropas do atacante para o defensor
        int tropasTranferidas = atacante->tropas / 2;
        atacante->tropas -= tropasTranferidas;
        defensor->tropas = tropasTranferidas;
        
        // Muda a cor do território conquistado
        strcpy(defensor->cor, atacante->cor);
        
        printf("Territorio %s agora pertence a %s com %d tropas.\n", 
               defensor->nome, defensor->cor, defensor->tropas);
    } else {
        printf("Defensor RESISTIU!\n");
        
        // Atacante perde uma tropa
        atacante->tropas--;
        printf("Atacante perdeu 1 tropa. Tropas restantes: %d\n", 
               atacante->tropas);
    }
}

// Função para liberar toda a memória alocada dinamicamente
void liberarMemoria(Territorio* mapa, char* missao1, char* missao2) {
    free(mapa);
    free(missao1);
    free(missao2);
    printf("\nMemoria liberada com sucesso!\n");
}

// Função principal
int main() {
    // Inicializa gerador de números aleatórios
    srand(time(NULL));
    
    // Define o número de territórios
    int numTerritorios = 8;
    
    // Aloca memória dinamicamente para os territórios
    Territorio* mapa = (Territorio*)calloc(numTerritorios, sizeof(Territorio));
    
    if (mapa == NULL) {
        printf("Erro ao alocar memoria para o mapa!\n");
        return 1;
    }
    
    // Inicializa os territórios com dados de exemplo
    strcpy(mapa[0].nome, "Brasil");
    strcpy(mapa[0].cor, "Azul");
    mapa[0].tropas = 5;
    
    strcpy(mapa[1].nome, "Argentina");
    strcpy(mapa[1].cor, "Vermelho");
    mapa[1].tropas = 4;
    
    strcpy(mapa[2].nome, "Peru");
    strcpy(mapa[2].cor, "Azul");
    mapa[2].tropas = 3;
    
    strcpy(mapa[3].nome, "Colombia");
    strcpy(mapa[3].cor, "Verde");
    mapa[3].tropas = 4;
    
    strcpy(mapa[4].nome, "Venezuela");
    strcpy(mapa[4].cor, "Vermelho");
    mapa[4].tropas = 3;
    
    strcpy(mapa[5].nome, "Chile");
    strcpy(mapa[5].cor, "Verde");
    mapa[5].tropas = 2;
    
    strcpy(mapa[6].nome, "Uruguai");
    strcpy(mapa[6].cor, "Azul");
    mapa[6].tropas = 3;
    
    strcpy(mapa[7].nome, "Bolivia");
    strcpy(mapa[7].cor, "Vermelho");
    mapa[7].tropas = 2;
    
    // Define as missões estratégicas disponíveis
    char* missoes[] = {
        "Conquistar 3 territorios seguidos",
        "Eliminar todas as tropas da cor vermelha",
        "Conquistar 5 territorios",
        "Acumular 20 tropas no total",
        "Dominar Brasil e Argentina"
    };
    int totalMissoes = 5;
    
    // Aloca memória para as missões dos jogadores
    char* missaoJogador1 = (char*)malloc(100 * sizeof(char));
    char* missaoJogador2 = (char*)malloc(100 * sizeof(char));
    
    if (missaoJogador1 == NULL || missaoJogador2 == NULL) {
        printf("Erro ao alocar memoria para missoes!\n");
        free(mapa);
        return 1;
    }
    
    // Atribui missões aleatórias aos jogadores
    atribuirMissao(missaoJogador1, missoes, totalMissoes);
    atribuirMissao(missaoJogador2, missoes, totalMissoes);
    
    // Exibe as missões dos jogadores
    printf("\n========== INICIO DO JOGO WAR ==========\n");
    printf("\n--- JOGADOR 1 (Azul) ---");
    exibirMissao(missaoJogador1);
    
    printf("--- JOGADOR 2 (Vermelho) ---");
    exibirMissao(missaoJogador2);
    
    // Exibe o mapa inicial
    exibirMapa(mapa, numTerritorios);
    
    // Simula alguns turnos de jogo
    printf("\n========== TURNO 1 ==========\n");
    atacar(&mapa[0], &mapa[1]); // Brasil ataca Argentina
    exibirMapa(mapa, numTerritorios);
    
    // Verifica se algum jogador cumpriu sua missão
    if (verificarMissao(missaoJogador1, mapa, numTerritorios, "Azul")) {
        printf("\n*** JOGADOR 1 (Azul) VENCEU! Missao cumprida! ***\n");
        liberarMemoria(mapa, missaoJogador1, missaoJogador2);
        return 0;
    }
    
    printf("\n========== TURNO 2 ==========\n");
    atacar(&mapa[4], &mapa[3]); // Venezuela ataca Colombia
    exibirMapa(mapa, numTerritorios);
    
    // Verifica novamente
    if (verificarMissao(missaoJogador2, mapa, numTerritorios, "Vermelho")) {
        printf("\n*** JOGADOR 2 (Vermelho) VENCEU! Missao cumprida! ***\n");
        liberarMemoria(mapa, missaoJogador1, missaoJogador2);
        return 0;
    }
    
    printf("\n========== TURNO 3 ==========\n");
    atacar(&mapa[2], &mapa[5]); // Peru ataca Chile
    exibirMapa(mapa, numTerritorios);
    
    // Verifica missões finais
    if (verificarMissao(missaoJogador1, mapa, numTerritorios, "Azul")) {
        printf("\n*** JOGADOR 1 (Azul) VENCEU! Missao cumprida! ***\n");
    } else if (verificarMissao(missaoJogador2, mapa, numTerritorios, "Vermelho")) {
        printf("\n*** JOGADOR 2 (Vermelho) VENCEU! Missao cumprida! ***\n");
    } else {
        printf("\n>>> Jogo continua... Nenhuma missao cumprida ainda. <<<\n");
    }
    
    // Libera toda a memória alocada
    liberarMemoria(mapa, missaoJogador1, missaoJogador2);
    
    return 0;
}
