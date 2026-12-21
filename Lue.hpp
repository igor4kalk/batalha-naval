#ifndef LUE_HPP
#define LUE_HPP
#include <iostream>
#include <string>

using namespace std;

struct Posicao{
    int linha, coluna;
};

struct Embarcacao{
    string nome;
    int tamanho, vidas;
    bool afundada;
    char orientacao;
    Posicao* posicoes;
};

struct No{
    Embarcacao embarcacao;
    No* proximo;
};

struct Lista{
    No* inicio;
};

void inicializarLista(Lista* lista){
    lista->inicio = NULL;
}

bool listaVazia(Lista* lista){
    return lista->inicio == NULL;
}

void inserirEmbarcacao(Lista* lista, Embarcacao embarcacao){
    No* novo = new No;

    novo->embarcacao = embarcacao; // Armazena a embarcação no novo nó
    novo->proximo = NULL; // Como o novo nó será inicialmente o último, aponta para NULL

    if (lista->inicio == NULL){ // Vazia
        lista->inicio = novo;
    }
    else{
        No* atual = lista->inicio;

        while (atual->proximo != NULL){ // Percorre a lista até encontrar o último nó
            atual = atual->proximo;
        }

        atual->proximo = novo;
    }
}

No* buscarEmbarcacao(Lista* lista, string nome){
    No* atual = lista->inicio;

    while (atual != NULL){
        if (atual->embarcacao.nome == nome){// Verifica se a embarcação está neste endereço
            return atual;
        }

        atual = atual->proximo;
    }

    return NULL;
}

No* buscarEmbarcacaoPorPosicao(Lista* lista, int linha, int coluna){
    No* atual = lista->inicio;

    while (atual != NULL){
        for (int i = 0; i < atual->embarcacao.tamanho; i++){
            if (atual->embarcacao.posicoes[i].linha == linha && atual->embarcacao.posicoes[i].coluna == coluna){ // Verifica se tem algumar parte de uma embarcação, e se tiver, retorna o endereço desta posição (linha, coluna)
                return atual;
            }
        }

        atual = atual->proximo;
    }

    return NULL;
}

bool todasAfundadas(Lista* lista){
    No* atual = lista->inicio;

    while (atual != NULL){
        if (!atual->embarcacao.afundada){ // Verifica se a embarcação foi afundada
            return false;
        }

        atual = atual->proximo;
    }

    return true;
}

int quantidadeAtivas(Lista* lista){
    int quantidade = 0;

    No* atual = lista->inicio;

    while (atual != NULL){
        if (!atual->embarcacao.afundada){ // Verifica quantas embarcações estão ativas/vivas
            quantidade++;
        }

        atual = atual->proximo;
    }

    return quantidade;
}

void mostrarLista(Lista* lista){
    No* atual = lista->inicio;

    cout << "=================================================" << endl;
    cout << "         STATUS DAS SUAS EMBARCACOES" << endl;
    cout << "=================================================" << endl;

    while (atual != NULL){
        cout << atual->embarcacao.nome << " - Tamanho: " << atual->embarcacao.tamanho << " - Vidas: " << atual->embarcacao.vidas;

        if (atual->embarcacao.afundada){
            cout << " - AFUNDADA";
        }
        else{
            cout << " - ATIVA";
        }

        cout << endl;

        atual = atual->proximo;
    }
}

void liberarLista(Lista* lista){
    No* atual = lista->inicio;

    while (atual != NULL)
    {
        No* proximo = atual->proximo;

        delete[] atual->embarcacao.posicoes; // Libera o vetor de posições da embarcação
        delete atual;

        atual = proximo;
    }

    lista->inicio = NULL;
}

#endif
