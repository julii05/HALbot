#ifndef INC_DISPLAY_H_
#define INC_DISPLAY_H_

// Incluye las etiquetas de los pines (RS, E, D4..D7) y funciones HAL
#include "main.h"
#include <stdint.h>

//Funciones para manejar el display
void display_init(void);                                    // Enciende y configura la pantalla
void display_clear(void);                                   // Borra todo el texto
void display_set_cursor(uint8_t fila, uint8_t col);         // Mueve el cursor (fila 0 o 1, col 0..15)
void display_print(const char *str);                        // Escribe un texto 


void display_mostrar_espera(char modo);                     // Muestra "PINBALL MODO A/B" y "PULSA START"
void display_mostrar_jugando_modoA(int32_t puntos, uint8_t vidas); // Muestra puntos y vidas (Modo A)
void display_mostrar_jugando_modoB(int32_t puntos, uint8_t vidas); // Modo B
void display_mostrar_bola_perdida(uint8_t vidas);           // Muestra "BOLA PERDIDA!" y vidas restantes
void display_mostrar_game_over(int32_t puntos, uint32_t record); // Muestra puntos finales y récord

#endif