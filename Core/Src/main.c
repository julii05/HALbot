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
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef enum { E_REPOSO, E_ESPERA, E_MIDIENDO, E_RESULTADO, E_FALLO } estado_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define LED_VERDE GPIO_PIN_12
#define LED_NARANJA GPIO_PIN_13
#define LED_ROJO GPIO_PIN_14
#define LED_AZUL GPIO_PIN_15
#define LEDS_TODOS (LED_VERDE | LED_NARANJA | LED_ROJO | LED_AZUL)
#define T_MIN_MS 2000U /* espera aleatoria: 2..4 s */
#define T_MAX_MS 4000U
#define T_RESULTADO_MS 5000U /* tiempo mostrando el resultado */
#define T_PARPADEO_MS 150U /* periodo de conmutación en FALLO */
#define N_PARPADEOS 6U /* conmutaciones en FALLO */
#define T_ESTABLE_MS 30U /* botón suelto y estable */
#define UMBRAL_RAPIDO_MS 250U /* < 250 ms -> verde */
#define UMBRAL_MEDIO_MS 400U /* < 400 ms -> naranja; si no, rojo */
#define T_DEBOUNCE_MS 50U   /* umbral antirrebotes */


//nuestro
#define PULSADOR_MODO_A GPIO_PIN_9 //GPIOA9
#define PULSADOR_MODO_B GPIO_PIN_10 //GPIOA10


/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
volatile uint8_t  flag_boton = 0;   /* la activa la ISR, la borra el main     */
volatile uint32_t cont_irq   = 0;   /* todos los flancos (con rebotes)        */
volatile uint32_t cont_ok    = 0;   /* pulsaciones válidas                    */
volatile uint32_t t_ultimo   = 0;   /* instante del último flanco aceptado    */

volatile uint16_t flag_sensor = 0;

estado_t estado = E_REPOSO;
uint32_t contador = 0; /* vueltas del bucle en MIDIENDO */
uint32_t tiempo_ms = 0; /* tiempo de reacción */


Sensor sensor_test;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  if (GPIO_Pin == GPIO_PIN_0)
  {
    cont_irq++;
    uint32_t ahora = HAL_GetTick();

    if ((ahora - t_ultimo) >= T_DEBOUNCE_MS &&
        HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_SET)
    {
      flag_boton = 1;
      cont_ok++;
    }
    t_ultimo = ahora;
  }
}

static void mostrar_resultado(uint32_t ms)
{
  HAL_GPIO_WritePin(GPIOD, LEDS_TODOS, GPIO_PIN_RESET);

  if (ms < UMBRAL_RAPIDO_MS)
    HAL_GPIO_WritePin(GPIOD, LED_VERDE, GPIO_PIN_SET);
  else if (ms < UMBRAL_MEDIO_MS)
    HAL_GPIO_WritePin(GPIOD, LED_NARANJA, GPIO_PIN_SET);
  else
    HAL_GPIO_WritePin(GPIOD, LED_ROJO, GPIO_PIN_SET);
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

sensorContacto_Init(&sensor_test, GPIOD, PIN_SENSOR_CONTACTO_3);


  HAL_TIM_Base_Start(&htim2); /* arranca el timer para HAL_GetTick() */
GPIO_InitTypeDef g = {0};
g.Pin  = GPIO_PIN_0;
g.Mode = GPIO_MODE_IT_RISING_FALLING;
g.Pull = GPIO_NOPULL;
HAL_GPIO_Init(GPIOA, &g);

uint32_t t_inicio  = HAL_GetTick();  /* instante de entrada en el estado */
uint32_t t_espera  = 0;              /* duración de la espera aleatoria  */
//uint32_t t_led_on  = 0;              /* instante de encendido del LED    */
uint32_t n_toggles = 0;              /* conmutaciones hechas en FALLO    */
uint8_t  semilla_ok = 0;             /* ¿ya se ha llamado a srand()?     */

HAL_GPIO_WritePin(GPIOD, LEDS_TODOS, GPIO_PIN_RESET);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
while (1)
{

  flag_sensor = sensorActivado(&sensor_test);
  if (flag_sensor == 1)
{
  HAL_GPIO_WritePin(GPIOA, LED_AZUL, GPIO_PIN_SET);
}
else
{
  HAL_GPIO_WritePin(GPIOA, LED_AZUL, GPIO_PIN_RESET);
}

  uint32_t ahora = HAL_GetTick();

  switch (estado)
  {
    case E_REPOSO:
      if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_SET)
      {
        //t_inicio = ahora;                 /* sigue pulsado: esperar */
      }
      else if ((ahora - t_inicio) >= T_ESTABLE_MS)
      {
        if (!semilla_ok) { srand(ahora); semilla_ok = 1; }
        HAL_GPIO_WritePin(GPIOD, LEDS_TODOS, GPIO_PIN_RESET);
        flag_boton = 0;                   /* descartar restos */
        t_espera = T_MIN_MS + (uint32_t)rand() % (T_MAX_MS - T_MIN_MS + 1U);
        t_inicio = ahora;
        estado = E_ESPERA;
      }
      break;

    case E_ESPERA:
      if (flag_boton)                     /* pulsación anticipada */
      {
        flag_boton = 0;
        n_toggles = 0;
        t_inicio = ahora;
        estado = E_FALLO;
      }
      else if ((ahora - t_inicio) >= t_espera)
      {
        HAL_GPIO_WritePin(GPIOD, LED_AZUL, GPIO_PIN_SET);
        contador = 0;
        __HAL_TIM_SET_COUNTER(&htim2, 0); /* reinicia el contador */
        estado = E_MIDIENDO;
      }
      break;

    case E_MIDIENDO:
      if (flag_boton)
      {
        flag_boton = 0;
        uint32_t tiempo_us = __HAL_TIM_GET_COUNTER(&htim2);
        tiempo_ms = tiempo_us / 1000U;
        mostrar_resultado(tiempo_ms);
        t_inicio = ahora;
        estado = E_RESULTADO;
      }
      else
      {
        contador++;
      }
      break;

    case E_RESULTADO:
      if ((ahora - t_inicio) >= T_RESULTADO_MS)
      {
        t_inicio = ahora;
        estado = E_REPOSO;
      }
      break;

    case E_FALLO:
      if ((ahora - t_inicio) >= T_PARPADEO_MS)
      {
        HAL_GPIO_TogglePin(GPIOD, LEDS_TODOS);
        t_inicio = ahora;
        n_toggles++;
        if (n_toggles >= N_PARPADEOS)
        {
          HAL_GPIO_WritePin(GPIOD, LEDS_TODOS, GPIO_PIN_RESET);
          t_inicio = ahora;
          estado = E_REPOSO;
        }
      }
      break;

    default:
      estado = E_REPOSO;
      break;
  }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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
