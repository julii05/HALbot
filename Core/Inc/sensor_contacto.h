#ifndef SENSOR_CONTACTO_H
#define SENSOR_CONTACTO_H

#include "main.h"
#include <stdbool.h>
#include <stdint.h>

#define PIN_SENSOR_CONTACTO_1 GPIO_PIN_7
#define PIN_SENSOR_CONTACTO_2 GPIO_PIN_8
#define PIN_SENSOR_CONTACTO_3 GPIO_PIN_9 //para interrupciones, importante no usar el mismo numero de pin para otras entradas

#define TIEMPO_COOLDOWN 4000U //para volver a poner el flag a 0


typedef struct {
    GPIO_TypeDef *puerto;
    uint16_t pin;
    volatile bool flagActivado;
    volatile uint32_t t_ultimo_flanco_ms;
    uint16_t counter;
} Sensor;

void sensorContacto_Init(Sensor *s, GPIO_TypeDef *gpio, uint16_t pin);
void sensor_isr(Sensor *s, uint16_t pin);
bool sensor_hay_contacto(Sensor *s);

#endif