#ifndef SENSOR_H
#define SENSOR_H

#include <time.h>

typedef struct{
    int id;
    char nome[30];
    float temperatura;
    float pressao;
    float vibracao;
    long timestamp;
} Sensor;

Sensor criarSensor(int id);

void imprimirSensor(Sensor s);

const char* classificarSensor(Sensor s);

#endif