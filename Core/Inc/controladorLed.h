#ifndef CONTROLADORLED_H_
#define CONTROLADORLED_H_

#include "main.h"
#include <stdint.h>
#include <stdbool.h>

#define LED_NUM_TOTAL       8U      
#define LED_CENTRAL_IDX     3U      // Índice del LED del centro
#define LED_TIEMPO_FLASH_MS 200U    // Duración del destello al golpear un bumper
#define LED_ESPERA   4U      // PD12 Verde
#define LED_JUGANDO  5U      // PD13 Naranja
#define LED_BOLA_PERDIDA  6U      // PD14 Rojo
#define LED_GAME_OVER 7U      // PD15 Azul

//Estructura de control para cada LED
typedef struct {
    GPIO_TypeDef *puerto;
    uint16_t pin;
    bool encendido;
    uint32_t tiempo_apagado;
} LedInfo;


void ControladorLed_Init(void);
void ControladorLed_Encender(uint8_t idx);
void ControladorLed_Apagar(uint8_t idx);
void ControladorLed_ApagarTodos(void);
void ControladorLed_Flash(uint8_t idx, uint32_t duracion_ms);
void ControladorLed_Actualizar(void); 

#endif