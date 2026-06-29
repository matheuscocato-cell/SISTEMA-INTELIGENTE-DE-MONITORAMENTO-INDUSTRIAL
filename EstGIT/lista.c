#include <stdio.h>
#include <stdlib.h>
#include "lista.h"

void inicializarLista(Lista *lista)
{
    lista->inicio = NULL;
    lista->tamanho = 0;
}

void inserirLista(Lista *lista, Sensor sensor)
{
    NoLista *novo = (NoLista*) malloc(sizeof(NoLista));

    if(novo == NULL)
    {
        printf("Erro ao alocar memoria na lista.\n");
        return;
    }

    novo->sensor = sensor;
    novo->proximo = lista->inicio;
    lista->inicio = novo;
    lista->tamanho++;
}

Sensor* buscarLista(Lista *lista, int id)
{
    NoLista *atual = lista->inicio;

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

int removerLista(Lista *lista, int id)
{
    NoLista *atual = lista->inicio;
    NoLista *anterior = NULL;

    while(atual != NULL)
    {
        if(atual->sensor.id == id)
        {
            if(anterior == NULL)
            {
                lista->inicio = atual->proximo;
            }
            else
            {
                anterior->proximo = atual->proximo;
            }

            free(atual);
            lista->tamanho--;
            return 1;
        }

        anterior = atual;
        atual = atual->proximo;
    }

    return 0;
}

void liberarLista(Lista *lista)
{
    NoLista *atual = lista->inicio;
    NoLista *temp;

    while(atual != NULL)
    {
        temp = atual;
        atual = atual->proximo;
        free(temp);
    }

    lista->inicio = NULL;
    lista->tamanho = 0;
}

void imprimirResumoLista(Lista *lista)
{
    printf("\nResumo da Lista Encadeada\n");
    printf("Quantidade de sensores: %d\n", lista->tamanho);
}
void carregarLista(Lista *lista, Sensor sensores[], int tamanho)
{
    int i;

    inicializarLista(lista);

    for(i = 0; i < tamanho; i++)
    {
        inserirLista(lista, sensores[i]);
    }
}