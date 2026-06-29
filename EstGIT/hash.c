#include <stdio.h>
#include <stdlib.h>

#include "hash.h"

void inicializarHash(HashTable *hash)
{
    int i;

    for(i = 0; i < TAMANHO_HASH; i++)
    {
        hash->tabela[i] = NULL;
    }
}

int funcaoHash(int id)
{
    return id % TAMANHO_HASH;
}

void inserirHash(HashTable *hash, Sensor sensor)
{
    int indice;

    indice = funcaoHash(sensor.id);

    NoHash *novo = (NoHash*) malloc(sizeof(NoHash));

    if(novo == NULL)
    {
        printf("Erro de memoria.\n");
        return;
    }

    novo->sensor = sensor;

    novo->proximo = hash->tabela[indice];

    hash->tabela[indice] = novo;
}

Sensor* buscarHash(HashTable *hash, int id)
{
    int indice = funcaoHash(id);

    NoHash *atual = hash->tabela[indice];

    while(atual != NULL)
    {
        if(atual->sensor.id == id)
        {
            return &atual->sensor;
        }

        atual = atual->proximo;
    }

    return NULL;
}

int removerHash(HashTable *hash, int id)
{
    int indice = funcaoHash(id);

    NoHash *atual = hash->tabela[indice];
    NoHash *anterior = NULL;

    while(atual != NULL)
    {
        if(atual->sensor.id == id)
        {
            if(anterior == NULL)
            {
                hash->tabela[indice] = atual->proximo;
            }
            else
            {
                anterior->proximo = atual->proximo;
            }

            free(atual);

            return 1;
        }

        anterior = atual;
        atual = atual->proximo;
    }

    return 0;
}

void liberarHash(HashTable *hash)
{
    int i;

    for(i = 0; i < TAMANHO_HASH; i++)
    {
        NoHash *atual = hash->tabela[i];

        while(atual != NULL)
        {
            NoHash *temp = atual;

            atual = atual->proximo;

            free(temp);
        }

        hash->tabela[i] = NULL;
    }
}
void carregarHash(HashTable *hash,
                  Sensor sensores[],
                  int tamanho)
{
    int i;

    inicializarHash(hash);

    for(i = 0; i < tamanho; i++)
    {
        inserirHash(hash, sensores[i]);
    }
}