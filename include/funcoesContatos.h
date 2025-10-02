#ifndef FUNCOES_CONTATOS_H
#define FUNCOES_CONTATOS_H

#include <stdbool.h>

// Assume que o struct Contato está definido aqui ou em outro cabeçalho
typedef struct {
    int id;
    char nome[100];
    char telefone[20];
    bool influenciador;
} Contato;

// Protótipos das funções
void listarContatos(Contato *listaContatos, int *tamanhoLista);
void inserirContato(Contato **listaContatos, Contato *listaContatosTemp, int *tamanhoLista, int *quantidadeIds);
void removerContatoPorId(Contato **listaContatos, Contato *listaContatosTemp, int *tamanhoLista);
void buscarContatoPorNome(Contato *listaContatos, int *tamanhoLista);
void priorizarInfluenciadores(Contato *listaContatos, Contato *listaContatosTemp, int *tamanhoLista);

#endif