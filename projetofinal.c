#include <stdio.h> 
#include <stdlib.h> //controle e n° aleatório
#include <time.h> 
#include <locale.h>


#ifdef _WIN32 //macro para limpar tela
    #define LIMPA_TELA() system("cls") 
#else 
    #define LIMPA_TELA() system("clear") 
#endif 
 
//funções
void menu(); 
void jogar(); 
int escolherOpcao(); 
int ehPar(int n); 
void mostrarResultado(int jogador, int computador, int soma, char escolha); //não retorna valor
void regras(); 
 

int main() { 
    int opcao; 
 
    setlocale(LC_ALL, "Portuguese");
    
    srand(time(NULL)); //inicializa números aleatórios 
 
    do { 
        menu(); 
        opcao = escolherOpcao(); 
 
        switch (opcao) { 
            case 1: 
                jogar(); 
                break; 
            case 2: 
                regras(); 
                break; 
            case 3: 
                printf("Saindo do jogo... Obrigado por jogar!\n"); 
                break; 
            default: 
                printf("Opcao invalida! Tente novamente.\n"); 
        } 
 
        if (opcao != 3) { 
            printf("\nPressione ENTER para voltar a jogar..."); 
            getchar(); 
        } 
 
    } while (opcao != 3); 
 
    return 0; 
} 
 
//função menu
void menu() { 
    LIMPA_TELA(); 
    printf("=======================================\n"); 
    printf("         JOGO PAR OU IMPAR\n"); 
    printf("=======================================\n"); 
    printf("1. Jogar\n"); 
    printf("2. Regras\n"); 
    printf("3. Sair\n"); 
    printf("=======================================\n"); 
} 
 
//função ler opção 
int escolherOpcao() { 
    int op; 
    printf("Escolha uma opcao: "); 
 
    if (scanf("%d", &op) != 1) { 
        // limpa caso o usuário insira letra 
        while (getchar() != '\n'); 
        return 0; 
    } 
 
    while (getchar() != '\n'); // limpa ENTER 
 
    return op; 
} 
 
//função jogo
void jogar() { 
    char escolha; 
    int numeroJogador; 
    int numeroComputador; 
    int soma; 
    int c;
 
    LIMPA_TELA(); 
 
    //validação da escolha (P ou I)
    do {
        printf("Voce quer Par (P) ou Impar (I)? "); 
        scanf(" %c", &escolha); 
        
        while ((c = getchar()) != '\n' && c != EOF); //limpa o buffer, pois acabou os dados
        
        //aceitar as letras minúsculas
        if (escolha == 'p') escolha = 'P';
        if (escolha == 'i') escolha = 'I';
        
        if (escolha != 'P' && escolha != 'I') {
            printf("Opcao invalida! Digite apenas P ou I.\n\n");
        }
    } while (escolha != 'P' && escolha != 'I'); 
 
    printf("Digite um numero entre 0 e 10: "); 
    
    while (scanf("%d", &numeroJogador) != 1 || numeroJogador < 0 || numeroJogador > 10) {
        
        while ((c = getchar()) != '\n' && c != EOF); //limpa o buffer
        
        printf("Numero invalido! Digite um numero entre 0 e 10: ");
    }
    
    while ((c = getchar()) != '\n' && c != EOF); 
 
    numeroComputador = rand() % 11; //computador escolhe numero aleatorio (0 a 10) 
 
    soma = numeroJogador + numeroComputador; 
 
    mostrarResultado(numeroJogador, numeroComputador, soma, escolha); 
} 
 

int ehPar(int n) { 
    return n % 2 == 0; 
} 
 
//função resultados
void mostrarResultado(int jogador, int computador, int soma, char escolha) { 
    LIMPA_TELA(); 
    printf("=======================================\n"); 
    printf("            RESULTADO\n"); 
    printf("=======================================\n"); 
    printf("Seu numero: %d\n", jogador); 
    printf("Numero do computador: %d\n", computador); 
    printf("Soma: %d --> %s\n", 
           soma, 
           ehPar(soma) ? "PAR" : "IMPAR"); 
 
    printf("---------------------------------------\n"); 
 
    //valida a escolha do jogador
    if (escolha == 'P') { 
        if (ehPar(soma)) 
            printf("VOCE VENCEU! A soma e PAR.\n"); 
        else 
            printf("VOCE PERDEU! A soma e IMPAR.\n"); 
    } else { 
        if (!ehPar(soma)) 
            printf("VOCE VENCEU! A soma e IMPAR.\n"); 
        else 
            printf("VOCE PERDEU! A soma e PAR.\n"); 
    } 
 
    printf("=======================================\n"); 
} 
 
//função das regras do jogo 
void regras() { 
    LIMPA_TELA(); 
    printf("=============== REGRAS DO JOGO ===============\n"); 
    printf("- Voce escolhe PAR ou IMPAR.\n"); 
    printf("- Depois escolhe um numero entre 0 e 10.\n"); 
    printf("- O computador tambem escolhe um numero.\n"); 
    printf("- Soma-se os dois numeros.\n"); 
    printf("- Se a soma combinar com a sua escolha (par/impar), voce vence.\n"); 
    printf("- Caso contrario, o computador vence.\n"); 
    printf("===============================================\n"); 
}