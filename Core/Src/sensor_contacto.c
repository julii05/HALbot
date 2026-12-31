#include "sensor_contacto.h"

void sensorContacto_Init(Sensor *s, GPIO_TypeDef *gpio, uint16_t pin){
    s->puerto = gpio;
    s->pin = pin;
    s->flagActivado = false;
    s->counter = 0;
}

bool sensorActivado(Sensor *s){
    s->flagActivado = (HAL_GPIO_ReadPin(s->puerto, s->pin) == GPIO_PIN_SET);
    return s->flagActivado;
}