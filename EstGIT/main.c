#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "sensor.h"
#include "dataset.h"
#include "menu.h"

int main()
{
    srand(time(NULL));

    Sensor *sensores;

    sensores = (Sensor*) malloc(TAMANHO_DATASET * sizeof(Sensor));

    if(sensores == NULL)
    {
        printf("Erro ao alocar memoria.\n");
        return 1;
    }

    printf("Gerando dataset com %d sensores...\n", TAMANHO_DATASET);

    gerarDataset(sensores, TAMANHO_DATASET);

    printf("Dataset gerado com sucesso!\n");

    menuPrincipal(sensores, TAMANHO_DATASET);

    free(sensores);

    return 0;
}