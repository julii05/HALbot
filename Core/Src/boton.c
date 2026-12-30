#include "boton.h"

void boton_init(boton_t *boton, GPIO_TypeDef *puerto, uint16_t pin, GPIO_PinState nivel_activo, uint32_t t_antirrebote_ms) {
    boton->puerto = puerto;
    boton->pin = pin;
    boton->nivel_activo = nivel_activo;
    boton->t_antirrebote_ms = t_antirrebote_ms;
    boton->t_ultimo_flanco_ms = 0;
    boton->pendiente = 0;
    boton->cont_pulsaciones = 0;
    boton->cont_flancos = 0;
}


void boton_isr(boton_t *boton, uint16_t pin) {
    uint32_t ahora;

    if (pin != boton->pin) {
        return; // No es el pin del botón
    }

    boton->cont_flancos++;
    ahora = HAL_GetTick();
}