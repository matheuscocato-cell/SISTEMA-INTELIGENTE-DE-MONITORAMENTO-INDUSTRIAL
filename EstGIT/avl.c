#include <stdlib.h>

#include "avl.h"

NoAVL* criarNo(Sensor sensor)
{
    NoAVL *novo;

    novo = (NoAVL*) malloc(sizeof(NoAVL));

    if(novo == NULL)
        return NULL;

    novo->sensor = sensor;

    novo->esquerda = NULL;
    novo->direita = NULL;

    novo->altura = 1;

    return novo;
}

int altura(NoAVL *no)
{
    if(no == NULL)
        return 0;

    return no->altura;
}

int maximo(int a, int b)
{
    if(a > b)
        return a;

    return b;
}

int fatorBalanceamento(NoAVL *no)
{
    if(no == NULL)
        return 0;

    return altura(no->esquerda) - altura(no->direita);
}NoAVL* rotacaoDireita(NoAVL *y)
{
    NoAVL *x = y->esquerda;
    NoAVL *temp = x->direita;

    x->direita = y;
    y->esquerda = temp;

    y->altura = maximo(altura(y->esquerda), altura(y->direita)) + 1;
    x->altura = maximo(altura(x->esquerda), altura(x->direita)) + 1;

    return x;
}

NoAVL* rotacaoEsquerda(NoAVL *x)
{
    NoAVL *y = x->direita;
    NoAVL *temp = y->esquerda;

    y->esquerda = x;
    x->direita = temp;

    x->altura = maximo(altura(x->esquerda), altura(x->direita)) + 1;
    y->altura = maximo(altura(y->esquerda), altura(y->direita)) + 1;

    return y;
}

NoAVL* inserirAVL(NoAVL *raiz, Sensor sensor)
{
    int balanceamento;

    if(raiz == NULL)
        return criarNo(sensor);

    if(sensor.id < raiz->sensor.id)
        raiz->esquerda = inserirAVL(raiz->esquerda, sensor);
    else if(sensor.id > raiz->sensor.id)
        raiz->direita = inserirAVL(raiz->direita, sensor);
    else
        return raiz;

    raiz->altura = 1 + maximo(altura(raiz->esquerda), altura(raiz->direita));

    balanceamento = fatorBalanceamento(raiz);

    if(balanceamento > 1 && sensor.id < raiz->esquerda->sensor.id)
        return rotacaoDireita(raiz);

    if(balanceamento < -1 && sensor.id > raiz->direita->sensor.id)
        return rotacaoEsquerda(raiz);

    if(balanceamento > 1 && sensor.id > raiz->esquerda->sensor.id)
    {
        raiz->esquerda = rotacaoEsquerda(raiz->esquerda);
        return rotacaoDireita(raiz);
    }

    if(balanceamento < -1 && sensor.id < raiz->direita->sensor.id)
    {
        raiz->direita = rotacaoDireita(raiz->direita);
        return rotacaoEsquerda(raiz);
    }

    return raiz;
}

Sensor* buscarAVL(NoAVL *raiz, int id)
{
    if(raiz == NULL)
        return NULL;

    if(id == raiz->sensor.id)
        return &raiz->sensor;

    if(id < raiz->sensor.id)
        return buscarAVL(raiz->esquerda, id);

    return buscarAVL(raiz->direita, id);
}

void liberarAVL(NoAVL *raiz)
{
    if(raiz != NULL)
    {
        liberarAVL(raiz->esquerda);
        liberarAVL(raiz->direita);
        free(raiz);
    }
}
NoAVL* carregarAVL(Sensor sensores[], int tamanho)
{
    NoAVL *raiz = NULL;

    int i;

    for(i = 0; i < tamanho; i++)
    {
        raiz = inserirAVL(raiz, sensores[i]);
    }

    return raiz;
}
NoAVL* menorValor(NoAVL *no)
{
    NoAVL *atual = no;

    while(atual->esquerda != NULL)
        atual = atual->esquerda;

    return atual;
}

NoAVL* removerAVL(NoAVL *raiz, int id)
{
    if(raiz == NULL)
        return raiz;

    if(id < raiz->sensor.id)
        raiz->esquerda = removerAVL(raiz->esquerda, id);
    else if(id > raiz->sensor.id)
        raiz->direita = removerAVL(raiz->direita, id);
    else
    {
        if(raiz->esquerda == NULL || raiz->direita == NULL)
        {
            NoAVL *temp;

            if(raiz->esquerda != NULL)
                temp = raiz->esquerda;
            else
                temp = raiz->direita;

            if(temp == NULL)
            {
                temp = raiz;
                raiz = NULL;
            }
            else
            {
                *raiz = *temp;
            }

            free(temp);
        }
        else
        {
            NoAVL *temp = menorValor(raiz->direita);

            raiz->sensor = temp->sensor;

            raiz->direita = removerAVL(raiz->direita, temp->sensor.id);
        }
    }

    if(raiz == NULL)
        return raiz;

    raiz->altura = 1 + maximo(altura(raiz->esquerda), altura(raiz->direita));

    int balanceamento = fatorBalanceamento(raiz);

    if(balanceamento > 1 && fatorBalanceamento(raiz->esquerda) >= 0)
        return rotacaoDireita(raiz);

    if(balanceamento > 1 && fatorBalanceamento(raiz->esquerda) < 0)
    {
        raiz->esquerda = rotacaoEsquerda(raiz->esquerda);
        return rotacaoDireita(raiz);
    }

    if(balanceamento < -1 && fatorBalanceamento(raiz->direita) <= 0)
        return rotacaoEsquerda(raiz);

    if(balanceamento < -1 && fatorBalanceamento(raiz->direita) > 0)
    {
        raiz->direita = rotacaoDireita(raiz->direita);
        return rotacaoEsquerda(raiz);
    }

    return raiz;
}