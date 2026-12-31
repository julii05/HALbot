#include "display.h"
// Necesario para usar snprintf()
#include <stdio.h>

// Saca 4 bits (un nibble) por los pines D4, D5, D6 y D7. Para comprobar si el bit 0,1,2,3 son ceros.
// Si es 1 SET(Nivel alto), si es 0 RESET(nivel bajo)
static void display_send_nibble(uint8_t nibble) {
    // Bit 0 (0001) -> pin D4
    HAL_GPIO_WritePin(D4_GPIO_Port, D4_Pin, (nibble & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    // Bit 1 (0010) -> pin D5
    HAL_GPIO_WritePin(D5_GPIO_Port, D5_Pin, (nibble & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    // Bit 2 (0100) -> pin D6
    HAL_GPIO_WritePin(D6_GPIO_Port, D6_Pin, (nibble & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    // Bit 3 (1000) -> pin D7
    HAL_GPIO_WritePin(D7_GPIO_Port, D7_Pin, (nibble & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);

    // Sube el pin Enable (E) a 1 para avisar al display
    HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, GPIO_PIN_SET);
    // Pausa corta para que el display detecte el pulso
    for (volatile uint32_t i = 0; i < 100; i++) { }
    // Baja E a 0: en este instante el display lee los 4 bits
    HAL_GPIO_WritePin(E_GPIO_Port, E_Pin, GPIO_PIN_RESET);
    // Pausa corta antes del siguiente envío
    for (volatile uint32_t i = 0; i < 100; i++) { }
    //Sirve para que el display lea el nibble
}

// Envía 1 byte completo (8 bits) partido en 2 mitades. rs=0 comando, rs=1 letra
static void display_send_byte(uint8_t data, uint8_t rs) {
    // RS a 0 para comandos, a 1 para escribir letras/números
    //si rs=1->PIN RS nivel alto, si rs=0->PIN RS nivel bajo
    HAL_GPIO_WritePin(RS_GPIO_Port, RS_Pin, rs ? GPIO_PIN_SET : GPIO_PIN_RESET);
    // Envía primero los 4 bits altos (desplazando a la derecha)
    display_send_nibble(data >> 4);
    // Envía después los 4 bits bajos (filtrando con 00001111)
    display_send_nibble(data & 0x0F);
}

// Funciones del display

// Secuencia de arranque del display 
void display_init(void) {
    HAL_Delay(50);          // Espera a que el voltaje de 5V se estabilice
    display_send_nibble(0x03);  // Reset paso 1
    HAL_Delay(5);           // Espera 5 ms
    display_send_nibble(0x03);  // Reset paso 2
    HAL_Delay(1);           // Espera 1 ms
    display_send_nibble(0x03);  // Reset paso 3
    HAL_Delay(1);           // Espera 1 ms
    display_send_nibble(0x02);  // Activa el modo de 4 bits

    display_send_byte(0x28, 0); // 4 bits, 2 filas, fuente 5x8
    display_send_byte(0x0C, 0); // Pantalla encendida, cursor apagado
    display_send_byte(0x06, 0); // El cursor avanza solo a la derecha
    display_clear();            // Limpia cualquier basura inicial
}

// Borra toda la pantalla
void display_clear(void) {
    display_send_byte(0x01, 0); // Comando de borrado
    HAL_Delay(2);           // Espera 2 ms a que el display termine de borrar
}

// Coloca el cursor en la fila (0 o 1) y columna (0 a 15)
void display_set_cursor(uint8_t fila, uint8_t col) {
    // La fila 0 empieza en la dirección 0x80; la fila 1 en la 0xC0
    uint8_t addr = (fila == 0) ? (0x80 + col) : (0xC0 + col);
    display_send_byte(addr, 0); // Envía la dirección como comando
}

// Escribe un texto letra a letra hasta encontrar el final ('\0')
void display_print(const char *str) {
    while (*str) {                         // Mientras queden letras
        display_send_byte((uint8_t)*str++, 1); // Envía la letra (rs=1) y avanza al siguiente carácter
    }
}

// Funciones con los mensajes del Pinball

// Pantalla 0: ESPERA ('modo' debe ser 'A' o 'B')
void display_mostrar_espera(char modo) {
    char linea1[17]; // 16 caracteres + '\0'
    snprintf(linea1, sizeof(linea1), "  PINBALL MODO%c ", modo);

    display_set_cursor(0, 0);
    display_print(linea1);
    display_set_cursor(1, 0);
    display_print("  PULSA START   ");
}

// Pantalla 1A: JUGANDO en Modo A
void display_mostrar_jugando_modoA(int32_t puntos, uint8_t vidas) {
    char linea1[17];
    char linea2[17];

    // %06ld rellena con ceros hasta 6 cifras (ej: 000120)
    snprintf(linea1, sizeof(linea1), "PTS: %06ld  ", (long)puntos);
    // %u imprime un número entero sin signo (las vidas)
    snprintf(linea2, sizeof(linea2), "VIDAS: %u  MODO A", vidas);

    display_set_cursor(0, 0);
    display_print(linea1);
    display_set_cursor(1, 0);
    display_print(linea2);
}

// Pantalla 1B: JUGANDO en Modo B
void display_mostrar_jugando_modoB(int32_t puntos, uint8_t vidas) {
    char linea1[17];
    char linea2[17];

    snprintf(linea1, sizeof(linea1), "PTS: %06ld  ", (long)puntos);
    snprintf(linea2, sizeof(linea2), "VIDAS:%u  MODO B", vidas);

    display_set_cursor(0, 0);
    display_print(linea1);
    display_set_cursor(1, 0);
    display_print(linea2);
}

// Pantalla 2: BOLA PERDIDA
void display_mostrar_bola_perdida(uint8_t vidas) {
    char linea2[17];

    snprintf(linea2, sizeof(linea2), "VIDAS: %u        ", vidas);

    display_set_cursor(0, 0);
    display_print(" BOLA PERDIDA!  ");
    display_set_cursor(1, 0);
    display_print(linea2);
}

// Pantalla 3: GAME OVER
void display_mostrar_game_over(int32_t puntos, uint32_t record) {
    char linea2[17];

    snprintf(linea2, sizeof(linea2), "PTS:%ld R:%lu ", (long)puntos, (unsigned long)record);

    display_set_cursor(0, 0);
    display_print("   GAME OVER    ");
    display_set_cursor(1, 0);
    display_print(linea2);
}