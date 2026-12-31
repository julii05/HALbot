#ifndef PINBALL_H
#define PINBALL_H

#include <stdbool.h>
#include <stdint.h>
#define MAX_VIDAS 3
#define NUM_BUMPERS 3
#define TIEMPO_LED_MODO_B 10000U //tiempo que, en el modo b de juego, se va a mantener encendido un led antes de cambiar 
#define PUNTOS_BUMPER_BAJO 10
#define PUNTOS_BUMPER_ALTO 20
#define PUNTOS_MODO_B 30
#define PENALIZACION_MODO_B 15

typedef enum {
    ESPERA,
    JUGANDO,
    BOLA_PERDIDA,
    GAME_OVER
}Estado;

typedef enum {
    MODO_A, 
    /*
    modo normal: el jugador tiene que darle a los bumbers para ganar puntos, darle a los bumbers más altos 
    gana más puntos (PUNTOS_BUMPER_ALTO y PUNTOS_BUMPER_BAJO), la partida dura hasta que el jugador se quede 
    con 0 vidas, perdiendo 1 cada vez que se le cae la bola entre los flippers
    */

    MODO_B
    /*
    el jugador también tiene MAX_VIDAS vidas. ahora no vale darle a cualquier bumper, se iluminará 1 de los 3 al azar,
    y le tiene que dar a ese para ganar PUNTOS_MODO_B puntos. el led elegido se iluminará durante TIEMPO_LED_MODO_B y 
    si el jugador no le da durante ese tiempo, se cambiará a otro led, perdiendo PENALIZACION_MODO_B puntos. 
    */
}ModoJuego;

typedef enum {
    MODO_A, 
    /*
    modo normal: el jugador tiene que darle a los bumbers para ganar puntos, darle a los bumbers más altos 
    gana más puntos (PUNTOS_BUMPER_ALTO y PUNTOS_BUMPER_BAJO), la partida dura hasta que el jugador se quede 
    con 0 vidas, perdiendo 1 cada vez que se le cae la bola entre los flippers
    */

    MODO_B
    /*
    el jugador también tiene MAX_VIDAS vidas. ahora no vale darle a cualquier bumper, se iluminará 1 de los 3 al azar,
    y le tiene que dar a ese para ganar PUNTOS_MODO_B puntos. el led elegido se iluminará durante TIEMPO_LED_MODO_B y 
    si el jugador no le da durante ese tiempo, se cambiará a otro led, perdiendo PENALIZACION_MODO_B puntos. 
    */
}ModoJuego;

typedef struct{
    ModoJuego modo;
    Estado estado_actual;
    int vidas;
    bool flag_sinVidas;
    uint16_t puntos; //es un display de 4 digitos
} PINBALL;

void fsm_reset(PINBALL *fsm);
void fsm_init(PINBALL *fsm);
void fsm_update(PINBALL *fsm, bool start, bool sensor_drain);


Estado fsm_get_estado(const PINBALL *fsm);
ModoJuego fsm_get_modo(const PINBALL *fsm);
int fsm_get_vidas(const PINBALL *fsm);
uint32_t fsm_get_puntos(const PINBALL *fsm);
int fsm_get_led_objetivo(const PINBALL *fsm);
#endif