#include <stdio.h>
#include "cuckoo.h"

void inicializarCuckoo(CuckooHash *cuckoo)
{
    int i;

    for(i = 0; i < TAMANHO_CUCKOO; i++)
    {
        cuckoo->tabela1[i].ocupado = 0;
        cuckoo->tabela2[i].ocupado = 0;
    }
}

int hash1(int id)
{
    return id % TAMANHO_CUCKOO;
}

int hash2(int id)
{
    return (id / TAMANHO_CUCKOO + id * 31) % TAMANHO_CUCKOO;
}

int inserirCuckoo(CuckooHash *cuckoo, Sensor sensor)
{
    int i;
    int pos;
    Sensor temp;

    for(i = 0; i < MAX_TENTATIVAS; i++)
    {
        pos = hash1(sensor.id);

        if(cuckoo->tabela1[pos].ocupado == 0)
        {
            cuckoo->tabela1[pos].sensor = sensor;
            cuckoo->tabela1[pos].ocupado = 1;
            return 1;
        }

        temp = cuckoo->tabela1[pos].sensor;
        cuckoo->tabela1[pos].sensor = sensor;
        sensor = temp;

        pos = hash2(sensor.id);

        if(cuckoo->tabela2[pos].ocupado == 0)
        {
            cuckoo->tabela2[pos].sensor = sensor;
            cuckoo->tabela2[pos].ocupado = 1;
            return 1;
        }

        temp = cuckoo->tabela2[pos].sensor;
        cuckoo->tabela2[pos].sensor = sensor;
        sensor = temp;
    }

    return 0;
}

Sensor* buscarCuckoo(CuckooHash *cuckoo, int id)
{
    int pos;

    pos = hash1(id);

    if(cuckoo->tabela1[pos].ocupado &&
       cuckoo->tabela1[pos].sensor.id == id)
    {
        return &cuckoo->tabela1[pos].sensor;
    }

    pos = hash2(id);

    if(cuckoo->tabela2[pos].ocupado &&
       cuckoo->tabela2[pos].sensor.id == id)
    {
        return &cuckoo->tabela2[pos].sensor;
    }

    return NULL;
}

int removerCuckoo(CuckooHash *cuckoo, int id)
{
    int pos;

    pos = hash1(id);

    if(cuckoo->tabela1[pos].ocupado &&
       cuckoo->tabela1[pos].sensor.id == id)
    {
        cuckoo->tabela1[pos].ocupado = 0;
        return 1;
    }

    pos = hash2(id);

    if(cuckoo->tabela2[pos].ocupado &&
       cuckoo->tabela2[pos].sensor.id == id)
    {
        cuckoo->tabela2[pos].ocupado = 0;
        return 1;
    }

    return 0;
}

void carregarCuckoo(CuckooHash *cuckoo, Sensor sensores[], int tamanho)
{
    int i;
    int falhas = 0;

    inicializarCuckoo(cuckoo);

    for(i = 0; i < tamanho; i++)
    {
        if(!inserirCuckoo(cuckoo, sensores[i]))
            falhas++;
    }

    if(falhas > 0)
    {
        printf("Aviso: %d sensores nao foram inseridos no Cuckoo Hash.\n", falhas);
    }
}