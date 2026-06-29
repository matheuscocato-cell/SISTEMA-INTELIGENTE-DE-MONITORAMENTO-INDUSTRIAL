#ifndef TRIE_H
#define TRIE_H

#include "sensor.h"

#define TAM_ALFABETO 128

typedef struct NoTrie
{
    struct NoTrie *filhos[TAM_ALFABETO];
    Sensor *sensor;
    int fimPalavra;

} NoTrie;

NoTrie* criarNoTrie();

void inserirTrie(NoTrie *raiz, Sensor *sensor);

Sensor* buscarTrie(NoTrie *raiz, char nome[]);

void liberarTrie(NoTrie *raiz);

NoTrie* carregarTrie(Sensor sensores[], int tamanho);

#endif