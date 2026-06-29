#ifndef CUCKOO_H
#define CUCKOO_H

#include "sensor.h"

#define TAMANHO_CUCKOO 100003
#define MAX_TENTATIVAS 50

typedef struct
{
    Sensor sensor;
    int ocupado;

} EntradaCuckoo;

typedef struct
{
    EntradaCuckoo tabela1[TAMANHO_CUCKOO];
    EntradaCuckoo tabela2[TAMANHO_CUCKOO];

} CuckooHash;

void inicializarCuckoo(CuckooHash *cuckoo);
int hash1(int id);
int hash2(int id);
int inserirCuckoo(CuckooHash *cuckoo, Sensor sensor);
Sensor* buscarCuckoo(CuckooHash *cuckoo, int id);
int removerCuckoo(CuckooHash *cuckoo, int id);
void carregarCuckoo(CuckooHash *cuckoo, Sensor sensores[], int tamanho);

#endif