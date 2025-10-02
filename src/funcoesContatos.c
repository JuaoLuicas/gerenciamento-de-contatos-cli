#include "../include/funcoesContatos.h"
#include "../include/funcoesConsole.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Funções principais
void listarContatos(Contato *listaContatos, int *tamanhoLista) {
    limparConsole();

    printf("=== LISTAR CONTATOS ===\n");

    if (listaContatos == NULL) {
        printf("Nenhum contato adicionado na lista.\nAdicione um novo contato para listar todos os contatos disponíveis.\n");
        intervalo(2);
        limparConsole();
        return;
    }

    printf("---");
    for (int i = 0; i < *tamanhoLista; i++)
    {
        printf("\n");
        printf("CONTATO %d | ", i + 1);
        printf("ID: %d | ", listaContatos[i].id);
        printf("Nome: %s | ", listaContatos[i].nome);
        printf("Telefone: %s | ", listaContatos[i].telefone);
        if (listaContatos[i].influenciador)
        {
            printf("★ Influenciador ★");
        }
    }
    printf("\n---\n\n");

    limparBuffer();
    printf("Aperte ENTER para retornar\n");
    getchar();
    
    limparConsole();
}

void inserirContato(Contato **listaContatos, Contato *listaContatosTemp, int *tamanhoLista, int *quantidadeIds) {
    limparConsole();

    printf("=== INSERIR CONTATO ===\n");

    (*tamanhoLista)++;
    
    // Tenta realocar, usando o valor atual do ponteiro (*listaContatos)
    listaContatosTemp =  (Contato*)realloc(*listaContatos, *tamanhoLista * sizeof(Contato));

    if (listaContatosTemp == NULL) {
            printf("ERRO - Erro ao alocar memória para esse contato, tente novamente mais tarde.");
            limparConsole();
            (*tamanhoLista)--;
            return;
    }

    // Atualiza o ponteiro principal na função chamadora
    *listaContatos = listaContatosTemp;

    printf("Alocando memória necessária...\n");
    intervalo(1);

    printf("Memória para novo contato alocada.\n");

    printf("\n=== CADASTRO DE CONTATO ===\n");

    // Incrementa o ID e o usa (passado por ponteiro)
    (*quantidadeIds)++;
    (*listaContatos)[*tamanhoLista - 1].id = *quantidadeIds;

    printf("Nome do Contato: ");
    limparBuffer();
    fgets((*listaContatos)[*tamanhoLista - 1].nome, 100, stdin);
    removerQuebraLinha((*listaContatos)[*tamanhoLista - 1].nome);

    printf("Número de Telefone: ");
    fgets((*listaContatos)[*tamanhoLista - 1].telefone, 20, stdin);
    removerQuebraLinha((*listaContatos)[*tamanhoLista - 1].telefone);

    printf("O seu contato é um influenciador?\n");
    printf("1 - Sim\n");
    printf("2 - Não\n");

    int escolha;
    bool perguntaAtiva = true;
    do
    {
    printf("Escolha uma opção: ");
    scanf("%d", &escolha);
    
    switch (escolha)
    {
    case 1:
        (*listaContatos)[*tamanhoLista - 1].influenciador = true;
        perguntaAtiva = false;
        break;

    case 2:
        (*listaContatos)[*tamanhoLista - 1].influenciador = false;
        perguntaAtiva = false;
        break;
    
    default:
        printf("Opção inválida, escolha uma opção válida para continuar\n");
        break;
    }
    } while (perguntaAtiva);

    printf("\nContato salvo com sucesso.\n");
    printf("Retornando ao menu...");
    intervalo(2);
    limparConsole();
}

void removerContatoPorId(Contato **listaContatos, Contato *listaContatosTemp, int *tamanhoLista) {
    limparConsole();

    printf("=== REMOVER CONTATO POR ID ===\n");

    if (*listaContatos == NULL) {
        printf("Nenhum contato adicionado na lista.\nAdicione um novo contato para listar todos os contatos disponíveis.\n");
        intervalo(2);
        limparConsole();
        return;
    }

    int escolhaId;

    printf("Digite um ID para remover o contato: ");
    scanf("%d", &escolhaId);

    // Aloca uma nova lista temporária com o tamanho reduzido
    listaContatosTemp = (Contato*)malloc((*tamanhoLista - 1) * sizeof(Contato));

    if (listaContatosTemp == NULL)
    {
        printf("ERRO - Erro ao realocar memória para esse contato, tente novamente mais tarde.");
        limparConsole();
        return;
    } 

    int contagem = 0;
    bool itemRemovido = false;
    for (int i = 0; i < *tamanhoLista; i++)
    {
        if ((*listaContatos)[i].id == escolhaId) {
            itemRemovido = true;
            continue;
        }

        listaContatosTemp[contagem] = (*listaContatos)[i];
        contagem++;
    }

    if (!itemRemovido) {
        printf("ERRO - ID de contato não encontrado.\nVerifique se o ID está presente na lista de contatos.");
        free(listaContatosTemp);
        limparConsole();
        return;
    }

    printf("Contato de ID %d removido com sucesso.\n\n", escolhaId);
    printf("Aperte ENTER para continuar\n");
    limparBuffer();
    getchar();

    // 1. Libera o bloco de memória antigo
    free(*listaContatos);
    
    // 2. Decrementa o tamanho
    (*tamanhoLista)--;
    
    // 3. O ponteiro principal (*listaContatos) recebe o endereço do novo bloco (listaContatosTemp)
    *listaContatos = listaContatosTemp;

    // 4. Se a lista ficou vazia, o ponteiro principal aponta para NULL
    if (*tamanhoLista == 0) {
        // Não é necessário free() novamente, apenas garantir que o ponteiro principal é NULL.
        *listaContatos = NULL;
    }

    limparConsole();
}

void buscarContatoPorNome(Contato *listaContatos, int *tamanhoLista) {
    limparConsole();

    printf("=== BUSCAR CONTATO POR NOME ===\n");

    if (listaContatos == NULL) {
        printf("Nenhum contato adicionado na lista.\nAdicione um novo contato para listar todos os contatos disponíveis.\n");
        intervalo(2);
        limparConsole();
        return;
    }

    char pesquisa[100];

    printf("Digite o nome do contato para pesquisar: ");
    limparBuffer();
    fgets(pesquisa, 100, stdin);
    removerQuebraLinha(pesquisa);

    printf("Procurando contatos...\n");
    intervalo(1);

    printf("\nContatos encontrados com o nome de %s:\n", pesquisa);

    bool contatoEncontrado = false;

    printf("---");
    for (int i = 0; i < *tamanhoLista; i++)
    {
        if (strcmp(pesquisa, listaContatos[i].nome) == 0) {
            contatoEncontrado = true;

            printf("\n");
            printf("CONTATO %d | ", i + 1);
            printf("ID: %d | ", listaContatos[i].id);
            printf("Nome: %s | ", listaContatos[i].nome);
            printf("Telefone: %s | ", listaContatos[i].telefone);
            if (listaContatos[i].influenciador)
            {
                printf("★ Influenciador ★");
            }

        }
    }
    printf("\n---\n\n");

    if (!contatoEncontrado) {
        printf("Nenhum contato encontrado.\n\n");
    }

    printf("Aperte ENTER para continuar\n");
    getchar();

    limparConsole();
}

void priorizarInfluenciadores(Contato *listaContatos, Contato *listaContatosTemp, int *tamanhoLista) {
    limparConsole();

    printf("=== REORGANIZAR AGENDA POR ORDEM DE INFLUENCIADORES ===\n");

    if (listaContatos == NULL) {
        printf("Nenhum contato adicionado na lista.\nAdicione um novo contato para listar todos os contatos disponíveis.\n");
        intervalo(2);
        limparConsole();
        return;
    }

    printf("Reorganizando agenda...\n\n");
    intervalo(2);

    int i, j;
    Contato temp;
    // O algoritmo de ordenação (Bubble Sort) foi mantido
    for (i = 0; i < *tamanhoLista - 1; i++) {
        for (j = 0; j < *tamanhoLista - i - 1; j++) {
            // Compara (true > false), priorizando true (influenciadores)
            if (listaContatos[j].influenciador < listaContatos[j + 1].influenciador) {
                temp = listaContatos[j];
                listaContatos[j] = listaContatos[j + 1];
                listaContatos[j + 1] = temp;
            }
        }
    }

    printf("PROCESSO CONCLUÍDO.\nVerifique sua agenda.\n");

    printf("Aperte ENTER para continuar.");
    limparBuffer();
    getchar();

    limparConsole();
}