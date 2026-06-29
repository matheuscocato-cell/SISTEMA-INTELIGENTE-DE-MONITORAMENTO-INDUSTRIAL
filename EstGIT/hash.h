#ifndef HASH_H
#define HASH_H

#include "sensor.h"

#define TAMANHO_HASH 100003

typedef struct NoHash
{
    Sensor sensor;
    struct NoHash *proximo;

} NoHash;

typedef struct
{
    NoHash *tabela[TAMANHO_HASH];

} HashTable;

void inicializarHash(HashTable *hash);

int funcaoHash(int id);

void inserirHash(HashTable *hash, Sensor sensor);

Sensor* buscarHash(HashTable *hash, int id);

int removerHash(HashTable *hash, int id);

void liberarHash(HashTable *hash);
void carregarHash(HashTable *hash,
                  Sensor sensores[],
                  int tamanho);

#endif