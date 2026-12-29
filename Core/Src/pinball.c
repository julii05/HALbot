#include "pinball.h"

static void fsm_salidas(const Estado actual) {
    // Salidas de Moore: dependen solo de fsm->actual
    switch (actual) {
        case ESTADO_ESPERA:
            // Flippers OFF, pantalla "PRESS START"
            break;
        case ESTADO_JUGANDO:
            // Flippers ON
            break;
        case ESTADO_BOLA_PERDIDA:
            // Flippers OFF, aviso bola perdida
            break;
        case ESTADO_GAME_OVER:
            // Flippers OFF, pantalla "GAME OVER"
            break;
    }
}

void fsm_init(FSM *fsm){
    fsm->estado_actual = ESPERA;
    fsm->vidas = MAX_VIDAS;
    fsm->flag_sinVidas = false;
}

void fsm_update(FSM *fsm, bool start, bool sensor_drain){
    switch(fsm->estado_actual){
        case ESPERA:
            if (start && !sensor_drain && !fsm->flag_sinVidas){
                fsm->estado_actual = JUGANDO;
            }
            break;

        case JUGANDO:
            if (sensor_drain && !fsm->flag_sinVidas){
                fsm->estado_actual = BOLA_PERDIDA;
            }
            break;
        
        case BOLA_PERDIDA:
            if (!start && !sensor_drain && !fsm->flag_sinVidas){
                fsm->estado_actual = JUGANDO;
            }
            else if (start){
                fsm->estado_actual = ESPERA;
            }
            else if (!start && fsm->flag_sinVidas){
                fsm->estado_actual = GAME_OVER;
            }
            break;
        
        case GAME_OVER:
            if (start){
                fsm->estado_actual = ESPERANDO;
            }
            break;
    }

    fsm_salidas(fsm->estado_actual);
}
