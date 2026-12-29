#ifndef PINBALL_H
#define PINBALL_H

#include <stdbool.h>
#define MAX_VIDAS 3


enum Estado{
    ESPERA,
    JUGANDO,
    BOLA_PERDIDA,
    GAME_OVER
};

typedef struct{
    Estado estado_actual;
    int vidas;
    bool flag_sinVidas;
} FSM;

void fsm_init(FSM *fsm);
void fsm_update(FSM *fsm, bool start, bool sensor_drain);

#endif