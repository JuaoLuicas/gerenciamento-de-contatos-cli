#ifndef FUNCOES_CONSOLE_H
#define FUNCOES_CONSOLE_H

#ifdef _WIN32 // Define a biblioteca por sistema operacional
#include <windows.h>
#else
#include <unistd.h>
#endif

// Funções de Console
void limparConsole();
void limparBuffer();
void removerQuebraLinha(char *string);
void intervalo(int segundos);

#endif