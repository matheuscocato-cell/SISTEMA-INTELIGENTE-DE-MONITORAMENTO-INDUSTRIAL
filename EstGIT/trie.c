#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "trie.h"

NoTrie* criarNoTrie()
{
    int i;

    NoTrie *novo = (NoTrie*) malloc(sizeof(NoTrie));

    if(novo == NULL)
        return NULL;

    for(i = 0; i < TAM_ALFABETO; i++)
    {
        novo->filhos[i] = NULL;
    }

    novo->sensor = NULL;
    novo->fimPalavra = 0;

    return novo;
}

void inserirTrie(NoTrie *raiz, Sensor *sensor)
{
    int i;
    int indice;

    NoTrie *atual = raiz;

    for(i = 0; sensor->nome[i] != '\0'; i++)
    {
        indice = (unsigned char) sensor->nome[i];

        if(atual->filhos[indice] == NULL)
        {
            atual->filhos[indice] = criarNoTrie();
        }

        atual = atual->filhos[indice];
    }

    atual->fimPalavra = 1;
    atual->sensor = sensor;
}

Sensor* buscarTrie(NoTrie *raiz, char nome[])
{
    int i;
    int indice;

    NoTrie *atual = raiz;

    for(i = 0; nome[i] != '\0'; i++)
    {
        indice = (unsigned char) nome[i];

        if(atual->filhos[indice] == NULL)
        {
            return NULL;
        }

        atual = atual->filhos[indice];
    }

    if(atual->fimPalavra)
        return atual->sensor;

    return NULL;
}

void liberarTrie(NoTrie *raiz)
{
    int i;

    if(raiz == NULL)
        return;

    for(i = 0; i < TAM_ALFABETO; i++)
    {
        liberarTrie(raiz->filhos[i]);
    }

    free(raiz);
}

NoTrie* carregarTrie(Sensor sensores[], int tamanho)
{
    int i;

    NoTrie *raiz = criarNoTrie();

    for(i = 0; i < tamanho; i++)
    {
        inserirTrie(raiz, &sensores[i]);
    }

    return raiz;
}