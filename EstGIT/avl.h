#ifndef AVL_H
#define AVL_H

#include "sensor.h"

typedef struct NoAVL
{
    Sensor sensor;

    struct NoAVL *esquerda;
    struct NoAVL *direita;

    int altura;

} NoAVL;

NoAVL* criarNo(Sensor sensor);

int altura(NoAVL *no);

int maximo(int a, int b);

int fatorBalanceamento(NoAVL *no);
NoAVL* rotacaoDireita(NoAVL *y);
NoAVL* rotacaoEsquerda(NoAVL *x);
NoAVL* inserirAVL(NoAVL *raiz, Sensor sensor);
Sensor* buscarAVL(NoAVL *raiz, int id);
void liberarAVL(NoAVL *raiz);
NoAVL* carregarAVL(Sensor sensores[], int tamanho);
NoAVL* removerAVL(NoAVL *raiz, int id);
NoAVL* menorValor(NoAVL *no);

#endif