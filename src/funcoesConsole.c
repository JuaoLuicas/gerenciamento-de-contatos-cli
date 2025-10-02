#include "../include/funcoesConsole.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void limparConsole()
{ // Define o tipo de limpeza de buffer pelo sistema operacional
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void intervalo(int segundos)
{
#ifdef _WIN32
    Sleep(segundos * 1000);
#else
    sleep(segundos);
#endif
}

void limparBuffer() {
    int c;
    // Lê cada caractere do buffer de entrada (stdin)
    // e descarta-o até encontrar o caractere de nova linha ('\n')
    // ou o fim do arquivo (EOF).
    while ((c = getchar()) != '\n' && c != EOF) {
        // Não faz nada, apenas descarta o caractere
    }
}

void removerQuebraLinha(char *string) {
    // 1. Encontra o comprimento atual da string
    size_t len = strlen(string);

    // 2. Verifica se o último caractere é '\n' e se a string não está vazia
    if (len > 0 && string[len - 1] == '\n') {
        // 3. Substitui o '\n' pelo terminador de string ('\0')
        string[len - 1] = '\0';
    }
}