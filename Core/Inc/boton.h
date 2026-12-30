#ifndef BOTON_H
#define BOTON_H

#include "main.h"

typedef struct {
    GPIO_TypeDef *puerto;
    uint16_t pin;
    GPIO_PinState nivel_activo;
    uint32_t t_antirrebote_ms;
    
    volatile uint32_t t_ultimo_flanco_ms;
    volatile uint8_t pendiente;
    volatile uint32_t cont_pulsaciones;
    volatile uint32_t cont_flancos;
} boton_t;

// Función para inicializar el botón, el pin debe estar en EZTI con flanco de subida y bajada
void boton_init(boton_t *boton, GPIO_TypeDef *puerto, uint16_t pin, GPIO_PinState nivel_activo, uint32_t t_antirrebote_ms);

// Llamar desde HAL_GPIO_EXTI_Callback()
void boton_isr(boton_t *boton, uint16_t pin);

// Devuelve 1 si hay una pulsación pendiente y la consume
uint8_t boton_hay_pulsacion(boton_t *boton);

// Descarta una pulsación pendiente
void boton_descartar(boton_t *boton);

// 1 si el botón está suelto y sin flancos durante t_estable_ms
uint8_t boton_suelto_estable(const boton_t *boton, uint32_t t_estable_ms);

#endif /* BOTON_H */