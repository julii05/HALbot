#include "controladorLed.h"

//LLamar igual en MX
static LedInfo leds[LED_NUM_TOTAL] = {
    { LED_BUMP0_GPIO_Port, LED_BUMP0_Pin, false, 0U },
    { LED_BUMP1_GPIO_Port, LED_BUMP1_Pin, false, 0U },
    { LED_BUMP2_GPIO_Port, LED_BUMP2_Pin, false, 0U },
    { LED_CENTER_GPIO_Port, LED_CENTER_Pin, false, 0U },
    { GPIOD, GPIO_PIN_12, false, 0U },   // 4: LED_ESPERA   
    { GPIOD, GPIO_PIN_13, false, 0U },   // 5: LED_JUGANDO  
    { GPIOD, GPIO_PIN_14, false, 0U },   // 6: LED_BOLA_PERDIDA  
    { GPIOD, GPIO_PIN_15, false, 0U }    // 7: LED_GAME_OVER 
};
/*Cada LED tiene su puerto, pin, estado de encendido y tiempo de apagado programado
Tods empiezan apagados y sin tiempo de apagado programado.*/

void ControladorLed_Init(void) {
    ControladorLed_ApagarTodos();
}
//Inicializa todos los LEDs apagados y sin tiempo de apagado programado.

void ControladorLed_Encender(uint8_t idx) {
    if (idx >= LED_NUM_TOTAL) { return; }
    HAL_GPIO_WritePin(leds[idx].puerto, leds[idx].pin, GPIO_PIN_SET); 
    //Puerto y pin del LED a nivel alto para encenderlo
    leds[idx].encendido = true;
    leds[idx].tiempo_apagado = 0U; // 0 = encendido fijo
}
//Usar esta función en modo B para apagar el LED cuando queramos.

void ControladorLed_Apagar(uint8_t idx) {
    if (idx >= LED_NUM_TOTAL) { return; }
    HAL_GPIO_WritePin(leds[idx].puerto, leds[idx].pin, GPIO_PIN_RESET);
    //Puerto y pin del LED a nivel bajo para apagarlo
    leds[idx].encendido = false;
    leds[idx].tiempo_apagado = 0U;
}

void ControladorLed_ApagarTodos(void) {
    for (uint8_t i = 0U; i < LED_NUM_TOTAL; i++) {
        ControladorLed_Apagar(i);
    }
}
//Apaga todos los LEDs recorriendolos en el bucle

void ControladorLed_Flash(uint8_t idx, uint32_t duracion_ms) {
    if (idx >= LED_NUM_TOTAL) { return; }
    HAL_GPIO_WritePin(leds[idx].puerto, leds[idx].pin, GPIO_PIN_SET);
    leds[idx].encendido = true;
    leds[idx].tiempo_apagado = HAL_GetTick() + duracion_ms; 
    /*HAL es contador interno, si por ejemplo es 1000ms 
    y quiero que el LED este encendido 15s se apagará cuando el contador interno
    llegue a 16s, es decir habran pasado 15s. Aunque esta función indica cuando
    hay que apagarlo, no lo apaga.*/
}

//Para apagar los LEDs temporales sin bloquear
void ControladorLed_Actualizar(void) {
    uint32_t ahora = HAL_GetTick();
    for (uint8_t i = 0U; i < LED_NUM_TOTAL; i++) {
        if (leds[i].encendido && leds[i].tiempo_apagado != 0U) {
            if ((int32_t)(ahora - leds[i].tiempo_apagado) >= 0) {
                ControladorLed_Apagar(i);
            }
        }
    }
}
/*Esta función ve si hay que apagar o no el LED, si ahora es mayor que el tiempo de
apagado hay que apagar el LED. Ahora es el tiempo actual del contador interno.
verifica esto si el led está encendido (!0) y si hay tiempo de apagado programado(!0)*/