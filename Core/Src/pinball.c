#include "pinball.h"

static void fsm_salidas(PINBALL *fsm) { //para gestionar que hace cada salida
    switch (fsm->estado_actual) {
        case ESPERA:
            fsm->vidas = MAX_VIDAS;
            fsm->flag_sinVidas = false;
            break;
        case JUGANDO:
            break;
        case BOLA_PERDIDA:
            break;
        case GAME_OVER:
            break;
    }
}

void fsm_reset(PINBALL *fsm) {
    fsm->estado_actual = ESPERA;
    fsm->vidas = MAX_VIDAS;
    fsm->flag_sinVidas = false;
    fsm->puntos = 0;
}

void fsm_init(PINBALL *fsm){
    fsm_reset(fsm);
    fsm->modo = MODO_A;
}

void fsm_update(PINBALL *fsm, bool start, bool sensor_drain){ //transiciones entre estados
    switch(fsm->estado_actual){
        case ESPERA:
            if (start && !sensor_drain && !fsm->flag_sinVidas){
                fsm->estado_actual = JUGANDO;
            }

            break;

        case JUGANDO:
            if (sensor_drain && !fsm->flag_sinVidas){
                fsm->vidas -= 1;
                if (fsm->vidas == 0) fsm->flag_sinVidas = true;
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
            if (start){ //la señal de start tiene que ser por flanco!!!!
                fsm->estado_actual = ESPERA;
            }
            break;
    }

    fsm_salidas(fsm);
}


void pinball_set_modo(PINBALL* fsm, ModoJuego modoDeseado){
    if (fsm->estado_actual == ESPERA){
        fsm->modo = modoDeseado;
    }
    return;
}

