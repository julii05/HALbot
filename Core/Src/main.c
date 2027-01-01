/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.

  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdlib.h>
#include "sensor_contacto.h"
#include "pinball.h"
#include "boton.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define LED_VERDE   GPIO_PIN_12
#define LED_NARANJA GPIO_PIN_13
#define LED_ROJO    GPIO_PIN_14
#define LED_AZUL    GPIO_PIN_15
#define LEDS_TODOS (LED_VERDE | LED_NARANJA | LED_ROJO | LED_AZUL)

#define T_DEBOUNCE_MS 50U // umbral antirrebotes

#define PULSADOR_MODO_A GPIO_PIN_9  //GPIOA9
#define PULSADOR_MODO_B GPIO_PIN_10 //GPIOA10
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
boton_t b_reset;
PINBALL pinball;
Sensor sensor1;
Sensor sensor2;
Sensor sensor3;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static void debug_leds(Estado e);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  boton_isr(&b_reset, GPIO_Pin);
  sensor_isr(&sensor1, GPIO_Pin);
  sensor_isr(&sensor2, GPIO_Pin);
  sensor_isr(&sensor3, GPIO_Pin);

  if (GPIO_Pin == PIN_SENSOR_CONTACTO_1) {
      HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12);
  }
}
static void debug_leds(Estado e)
{
  uint16_t leds = 0;

  switch (e)
  {
    case ESPERA:
      leds = LED_VERDE;
      break;
    case JUGANDO:
      leds = LED_NARANJA;
      break;
    case BOLA_PERDIDA:
      leds = LED_ROJO;
      break;
    case GAME_OVER:
      leds = LED_AZUL;
      break;
  }
  HAL_GPIO_WritePin(GPIOD, LEDS_TODOS, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOD, leds, GPIO_PIN_SET);
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */

  // LLAMADAS A LAS FUNCIONES DE INICIALIZACIÓN
  //juego
  fsm_init(&pinball);

  //botones
  boton_init(&b_reset, GPIOA, GPIO_PIN_0, GPIO_PIN_SET, T_DEBOUNCE_MS);

  //sensores
  sensorContacto_Init(&sensor1, GPIOD, PIN_SENSOR_CONTACTO_1);
  sensorContacto_Init(&sensor2, GPIOD, PIN_SENSOR_CONTACTO_2);
  sensorContacto_Init(&sensor3, GPIOD, PIN_SENSOR_CONTACTO_3);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
while (1)
  {
  
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

    if(boton_hay_pulsacion(&b_reset)) {
      fsm_reset(&pinball);
    }

    // LLAMADAS A LAS FUNCIONES DE ACTUALIZACIÓN
    fsm_update(&pinball, false, false);
    //debug_leds(pinball.estado_actual);


    static uint32_t t_led = 0;

// Verde: golpe aceptado (medio segundo)
if (sensor_hay_contacto(&sensor1)) {
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, GPIO_PIN_SET);
    t_led = HAL_GetTick();
}
if (HAL_GetTick() - t_led >= 500) {
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, GPIO_PIN_RESET);
}

// Rojo: encendido mientras dura el cooldown
if (sensor1.counter > 0 &&
    HAL_GetTick() - sensor1.t_ultimo_flanco_ms < TIEMPO_COOLDOWN) {
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_SET);
} else {
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_RESET);
}
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 100;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 8;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
