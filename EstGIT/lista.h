#ifndef LISTA_H
#define LISTA_H

#include "sensor.h"


typedef struct NoLista {
    Sensor sensor;
    struct NoLista *proximo;
} NoLista;

typedef struct {
    NoLista *inicio;
    int tamanho;
} Lista;

void inicializarLista(Lista *lista);
void inserirLista(Lista *lista, Sensor sensor);
Sensor* buscarLista(Lista *lista, int id);
int removerLista(Lista *lista, int id);
void liberarLista(Lista *lista);
void imprimirResumoLista(Lista *lista);
void carregarLista(Lista *lista, Sensor sensores[], int tamanho);

#endif