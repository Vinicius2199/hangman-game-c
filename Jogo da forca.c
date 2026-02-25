#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_TENTATIVAS 6
#define TAM_PALAVRA 50

void exibirForca(int erros) {
    const char *forca[] = {
        "  +---+\n      |   |\n          |\n          |\n          |\n          |\n=========\n",
        "  +---+\n      |   |\n      O   |\n          |\n          |\n          |\n=========\n",
        "  +---+\n      |   |\n      O   |\n      |   |\n          |\n          |\n=========\n",
        "  +---+\n      |   |\n      O   |\n     /|   |\n          |\n          |\n=========\n",
        "  +---+\n      |   |\n      O   |\n     /|\\  |\n          |\n          |\n=========\n",
        "  +---+\n      |   |\n      O   |\n     /|\\  |\n     /    |\n          |\n=========\n",
        "  +---+\n      |   |\n      O   |\n     /|\\  |\n     / \\  |\n          |\n=========\n"
    };
    printf("%s", forca[erros]);
}

void limparTela() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

int main() {
    char palavra[TAM_PALAVRA];
    char palavraOculta[TAM_PALAVRA];
    char tentativas[26] = {0};
    char letrasErradas[26] = {0}; 
    char tentativa;
    int erros = 0, acertos = 0, tamanho, i;


    printf("====================================\n");
    printf(" Equipe:\n");
    printf("Vinicius Costa\n");   
    printf("RA:2024203234\n");  
	printf("Carlos Henrique\n");   
    printf("RA:2024203300\n"); 
	printf("Eduardo Tonatto\n");   
    printf("RA:2024204241\n");        
    printf("====================================\n\n");

    printf("palavra a ser descoberta: ");
    scanf("%s", palavra);
    getchar(); 
    
    tamanho = strlen(palavra);
    for (i = 0; i < tamanho; i++) {
        palavraOculta[i] = '_';
    }
    palavraOculta[tamanho] = '\0';

    while (erros < MAX_TENTATIVAS && acertos < tamanho) {
        limparTela();
        exibirForca(erros);
        printf("\npalavra: %s\n", palavraOculta);
        printf("letras corretas: %s\n", tentativas);
       printf("letras erradas: ");
for (i = 0; letrasErradas[i] != '\0'; i++) {
    printf("%c ", letrasErradas[i]);
}
printf("\n");

        printf("tentativa: ");
        scanf(" %c", &tentativa);
        tentativa = tolower(tentativa);

        if (!isalpha(tentativa)) {
            printf("\nutilize apenas letras\n");
            continue;
        }
        
        if (strchr(tentativas, tentativa) || strchr(letrasErradas, tentativa)) {
            printf("\nessa letra ja foi utilizada\n");
            continue;
        }
        
        int acertou = 0;
        for (i = 0; i < tamanho; i++) {
            if (tolower(palavra[i]) == tentativa && palavraOculta[i] == '_') {
                palavraOculta[i] = palavra[i];
                acertos++;
                acertou = 1;
            }
        }
        
        if (acertou) {
            strncat(tentativas, &tentativa, 1);
        } else {
            strncat(letrasErradas, &tentativa, 1);
            erros++;
        }
    }
    
    limparTela();
    exibirForca(erros);
    if (acertos == tamanho) {
        printf("\npalavra descoberta: %s\n", palavra);
    } else {
        printf("\njogo encerrado, a palavra era: %s\n", palavra);
    }
    
    return 0;
}

