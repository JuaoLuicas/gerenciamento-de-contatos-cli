// Feito por: João Lucas Raposo Martins

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "./include/funcoesContatos.h"
#include "./include/funcoesConsole.h"

// Definição de Variáveis
Contato *listaContatos = NULL;
Contato *listaContatosTemp = NULL;
int quantidadeContatos = 0;
int quantidadeIds = 0;
bool encerrarSistema = false;


int main()
{
    int escolha;
    do
    {
        printf("\nGERENCIAMENTO DE CONTATOS\n\n");
        printf("=== MENU ===\n");
        printf("1 - Listar Contato na Agenda\n");
        printf("2 - Inserir Contato na Agenda\n");
        printf("3 - Remover Contato da Agenda\n");
        printf("4 - Buscar Contato na Agenda\n");
        printf("5 - Organizar por Influenciadores\n");
        printf("0 - Encerrar Aplicação\n");

        printf("Selecione uma opção: ");
        scanf("%d", &escolha);

        switch (escolha)
        {
        case 1:
            listarContatos(listaContatos, &quantidadeContatos);
            break;

        case 2:
            inserirContato(&listaContatos, listaContatosTemp, &quantidadeContatos, &quantidadeIds);
            break;

        case 3:
            removerContatoPorId(&listaContatos, listaContatosTemp, &quantidadeContatos);
            break;

        case 4:
            buscarContatoPorNome(listaContatos, &quantidadeContatos);
            break;

        case 5:
            priorizarInfluenciadores(listaContatos, listaContatosTemp, &quantidadeContatos);
            break;

        case 0:
            printf("\nEncerrando agenda...");
            encerrarSistema = true;
            free(listaContatos);
            break;
        
        default:
            printf("Opção inválida, escolha uma opção válida para continuar\n");
            intervalo(2);
            limparConsole();
            break;
        }


    } while (encerrarSistema != true);
    return 0;
    
}