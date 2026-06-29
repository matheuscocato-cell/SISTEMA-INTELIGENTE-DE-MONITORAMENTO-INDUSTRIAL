#include <stdio.h>
#include "dataset.h"

void gerarDataset(Sensor sensores[], int tamanho)
{
    int i;

    for(i = 0; i < tamanho; i++)
    {
        sensores[i] = criarSensor(i + 1);
    }
}

void imprimirAmostraDataset(Sensor sensores[], int quantidade)
{
    int i;

    for(i = 0; i < quantidade; i++)
    {
        imprimirSensor(sensores[i]);
        printf("Classificacao: %s\n", classificarSensor(sensores[i]));
    }
}

float calcularMediaTemperatura(Sensor sensores[], int tamanho)
{
    int i;
    float soma = 0;

    for(i = 0; i < tamanho; i++)
    {
        soma += sensores[i].temperatura;
    }

    return soma / tamanho;
}

int contarSensoresCriticos(Sensor sensores[], int tamanho)
{
    int i;
    int contador = 0;

    for(i = 0; i < tamanho; i++)
    {
        if(classificarSensor(sensores[i]) == "CRITICO")
        {
            contador++;
        }
    }

    return contador;
}