#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "sensor.h"

Sensor criarSensor(int id)
{
    Sensor s;

    s.id = id;

    sprintf(s.nome, "Sensor_%05d", id);

    s.temperatura = 20 + (rand() % 7001) / 100.0;

    s.pressao = 1 + (rand() % 1901) / 100.0;

    s.vibracao = (rand() % 1001) / 100.0;

    s.timestamp = time(NULL);

    return s;
}

void imprimirSensor(Sensor s)
{
    printf("\n===== DADOS DO SENSOR =====\n");
    printf("ID: %d\n", s.id);
    printf("Nome: %s\n", s.nome);
    printf("Temperatura: %.2f °C\n", s.temperatura);
    printf("Pressao: %.2f bar\n", s.pressao);
    printf("Vibracao: %.2f mm/s\n", s.vibracao);
    printf("Timestamp: %ld\n", s.timestamp);
}

const char* classificarSensor(Sensor s)
{
    if(s.temperatura > 80 || s.pressao > 18 || s.vibracao > 8)
        return "CRITICO";

    if(s.temperatura > 60 || s.pressao > 14 || s.vibracao > 5)
        return "ALERTA";

    return "NORMAL";
}