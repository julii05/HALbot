#include "boton.h"
#include "main.h"

void boton_init(boton_t *b, GPIO_TypeDef *puerto, uint16_t pin, GPIO_PinState nivel_activo, uint32_t t_antirrebote_ms) {
    b->puerto = puerto;
    b->pin = pin;
    b->nivel_activo = nivel_activo;
    b->t_antirrebote_ms = t_antirrebote_ms;
    b->t_ultimo_flanco_ms = 0;
    b->pendiente = 0;
    b->cont_pulsaciones = 0;
    b->cont_flancos = 0;
}

void boton_isr(boton_t *b, uint16_t pin) {
    uint32_t ahora;

    if (pin != b->pin) {

        return; // No es el pin del botón
    }

    b->cont_flancos++;
    ahora = HAL_GetTick();

    // Verifica si ha pasado el tiempo de antirrebote y si el pin está en el nivel activo
    if ((ahora - b->t_ultimo_flanco_ms) >= b->t_antirrebote_ms &&
        HAL_GPIO_ReadPin(b->puerto, b->pin) == b->nivel_activo) {
        b->pendiente = 1;
        b->cont_pulsaciones++;
    }
    b->t_ultimo_flanco_ms = ahora;
}

uint8_t boton_hay_pulsacion(boton_t *b) {
    uint8_t hay;
    uint32_t primask = __get_PRIMASK(); 

    __disable_irq(); // Deshabilita interrupciones para evitar condiciones de carrera
    hay = b->pendiente;
    b->pendiente = 0; // Consume la pulsación pendiente
    __set_PRIMASK(primask); // Restaura el estado de interrupciones
    
    return hay;
}

void boton_descartar(boton_t *b) {
    b->pendiente = 0;
}

uint8_t boton_suelto_estable(const boton_t *b, uint32_t t_estable_ms) {
    return (HAL_GPIO_ReadPin(b->puerto, b->pin) == GPIO_PIN_RESET) && 
           ((HAL_GetTick() - b->t_ultimo_flanco_ms) >= t_estable_ms);
}