#include "sensor_contacto.h"

void sensorContacto_Init(Sensor *s, GPIO_TypeDef *gpio, uint16_t pin)
{
    s->puerto = gpio;
    s->pin = pin;
    s->flagActivado = false;
    s->t_ultimo_flanco_ms = 0;
    s->counter = 0;
}

void sensor_isr(Sensor *s, uint16_t pin)
{
    if (pin != s->pin) return;

    uint32_t ahora = HAL_GetTick();
    if (s->counter == 0 || ahora - s->t_ultimo_flanco_ms >= TIEMPO_COOLDOWN) {
        s->flagActivado = true;
        s->counter++;
        s->t_ultimo_flanco_ms = ahora;   // solo con golpes aceptados
    }
}

bool sensor_hay_contacto(Sensor *s){
    bool hay = s->flagActivado;
    if (hay) {
        s->flagActivado = false;   
        HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
    }
    return hay;
}