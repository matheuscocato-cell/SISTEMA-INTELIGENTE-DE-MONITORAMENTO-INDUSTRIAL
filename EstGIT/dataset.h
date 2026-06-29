#ifndef DATASET_H
#define DATASET_H

#include "sensor.h"

#define TAMANHO_DATASET 100000

void gerarDataset(Sensor sensores[], int tamanho);
void imprimirAmostraDataset(Sensor sensores[], int quantidade);
float calcularMediaTemperatura(Sensor sensores[], int tamanho);
int contarSensoresCriticos(Sensor sensores[], int tamanho);

#endif