#ifndef INC_DISPLAY_H_
#define INC_DISPLAY_H_


#include "main.h"
#include <stdint.h>

//Funciones para manejar el display
void display_init(void);                                    
void display_clear(void);                                   
void display_set_cursor(uint8_t fila, uint8_t col);        
void display_print(const char *str);                        


void display_mostrar_espera(char modo);                     
void display_mostrar_jugando_modoA(int32_t puntos, uint8_t vidas); 
void display_mostrar_jugando_modoB(int32_t puntos, uint8_t vidas); 
void display_mostrar_bola_perdida(uint8_t vidas);           
void display_mostrar_game_over(int32_t puntos, uint32_t record); 

#endif