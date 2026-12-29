#ifndef PINBALL_H
#define PINBALL_H

#include <stdbool.h>
#define MAX_VIDAS 3


typedef enum Estado{
    ESPERA,
    JUGANDO,
    BOLA_PERDIDA,
    GAME_OVER
};

typedef struct{
    Estado estado_actual;
    int vidas;
    bool flag_sinVidas;
} PINBALL;

void fsm_init(PINBALL *fsm);
void fsm_update(PINBALL *fsm, bool start, bool sensor_drain);

#endif