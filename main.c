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
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
extern UART_HandleTypeDef UartHandle;
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
#include "modbus.h"
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#ifdef __GNUC__
  /* With GCC, small printf (option LD Linker->Libraries->Small printf
     set to 'Yes') calls __io_putchar() */
  #define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
  #define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif /* __GNUC__ */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
#define _VERSION_ "v1.0"

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint32_t timertick = 0;
bool _1ms_tick = false;
bool _50ms_tick = false;
bool _1sec_tick = false;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void timertick_process(void);
void tracecmd_process(void);
void trchar_chk(uint8_t trchar, uint8_t* ptrcmd, uint8_t* plen , bool* pIsCplt);
void trcmd_chk(char* ptrcmd, bool* pIsCplt);
void modbus_process(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_USART2_UART_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_Base_Start_IT(&htim2);
  
  printf("\n");
  printf("VERSION : %s \n", _VERSION_);
  printf("Build Date : %s %s \n", __DATE__, __TIME__);
  printf("\n> "); fflush(stdout);

  init_ui_r_data();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  timertick_process(); /* processing some kinds of tick based on timer */
	  tracecmd_process(); /* processing trace commands for usart2 debug */
	  modbus_process(); /* processing modbus protocol */

	  // 포토 인터럽트 수정 부분
	  ui_r_data.cb_status_data.cb_status_bf.cb_photo_status = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13);
	  HAL_Delay(200);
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
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 4;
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
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM2)
	{
		timertick++; /* increase timertick per 1ms */

		_1ms_tick = true; /* every 1ms */
		__modbusBlankCheck++; /* increase for checking blank times after receiving one character */

		if ((timertick % 50) == 0) // every 50ms
	    {
			_50ms_tick = true;
	    }

		if ((timertick % 1000) == 0) // every 1000ms(1sec)
	    {
			_1sec_tick = true;
	    }
	}
}

void trchar_chk(uint8_t trchar, uint8_t* ptrcmd, uint8_t* plen, bool* pIsCplt)
{
	if(trchar == '\r')
	{
		if(*plen) /* if more than one character including 'enter' key*/
		{
			*pIsCplt = true; /* and then begin to check trace commands */
			ptrcmd[*plen] = '\0';
			*plen = 0; /* return to the first prompt status */
		}
		else /* only 'enter' key received */
		{
			printf("\n> "); fflush(stdout);
		}
	}
	else if(trchar == '\b')
	{
		if(*plen > 0)
		{
			printf("\b \b"); fflush(stdout);
			(*plen)--;
		}
	}
	else /* printable characters */
	{
		ptrcmd[*plen] = trchar; /* store received one trace character */
		(*plen)++; /* increase length, it's value means bytes(1 is one byte, 2 is two bytes, ..) */
		printf("%c", trchar); fflush(stdout);

	}
}

#include<string.h>
bool is_tron = false;
void trcmd_chk(char* ptrcmd, bool* pIsCplt)
{
	if (*pIsCplt)
	{
#if 0
		switch (*ptrcmd) {
		case '?':
			printf("\? : display trace commands\n");
			printf("v : display version\n");
			printf("q : display queue status\n");
			printf("t : display timer status\n");
			printf("u : display uart status\n");
			printf("o : trace turn on\n");
			printf("f : trace turn off\n");
			break;
		case 'v':
			printf("\n%s\n", _VERSION_);
			break;
		case 'q':
			bool isfull = usart2_IsFullQueue() ? true : false;
			bool isempty = usart2_IsEmptyQueue() ? true : false;
			if (isfull) printf("\n%s\n", "full");
			if (isempty) printf("\n%s\n", "empty");
			break;
		case 't':
			break;
		case 'u':
			break;
		case 'o':
			is_tron = true;
			break;
		case 'f':
			is_tron = false;
			break;
		default:
			printf("\ninvalid trace command\n");
			break;
		}
		*pIsCplt = false;
		printf("\n> "); fflush(stdout);
#else
		if(!strcmp(ptrcmd, "help"))
		{
			printf("\nhelp : display trace commands\n");
			printf("version : display version\n");
			printf("queue : display queue status\n");
			printf("timer : display timer status\n");
			printf("uart : display uart status\n");
			printf("troff : trace turn on\n");
			printf("tron : trace turn off\n");
		}
		else if(!strcmp(ptrcmd, "version"))
		{
			printf("\n%s\n", _VERSION_);
		}
		else if(!strcmp(ptrcmd, "queue"))
		{
			bool isfull = usart2_IsFullQueue() ? true : false;
			bool isempty = usart2_IsEmptyQueue() ? true : false;
			if(isfull) printf("\n%s\n", "full");
			if(isempty) printf("\n%s\n", "empty");
		}
		else if(!strcmp(ptrcmd, "timer"))
		{

		}
		else if(!strcmp(ptrcmd, "uart"))
		{

		}
		else if(!strcmp(ptrcmd, "troff"))
		{
			is_tron = false;
		}
		else if(!strcmp(ptrcmd, "tron"))
		{
			is_tron = true;
			// mb_ui_r_data_put();
		}
		else
		{
			printf("\ninvalid trace command\n");
		}
		*pIsCplt = false;
		printf("\n> "); fflush(stdout);
#endif
	}
}

void trchar_trcmd_chk(uint8_t ch)
{
	static uint8_t cmd[8] = {0};
	static uint8_t len = 0;
	static bool trcmd_cplt = false;

	trchar_chk(ch, cmd, &len, &trcmd_cplt);
	trcmd_chk((char*)cmd, &trcmd_cplt);

}
void tracecmd_process(void)
{
	uint8_t data = 0;

	if(usart2_DeQueue(&data) == UART_DEQUEUE_OK)
	{
		trchar_trcmd_chk(data);
	}
#if 0
	else /* queue empty */
	{
		if(is_tron)
			printf(" USART2 queue empty : file %s on line %d\n", __FILE__, __LINE__);
	}
#endif
}
void timertick_process(void)
{
	if (_1sec_tick) /* RUN LED */
	{
		_1sec_tick = false;
		HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
		ui_r_data.cb_status_data.cb_status_bf.cb_run_status = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5); // 현재 on/off 알수있게 구현
	}
}

void modbus_process(void)
{
	if(_1ms_tick) {
		_1ms_tick = false;
		proc_ui_mb_proto(); /* process ui modbus protocol's request & response) */
	}

	if(_50ms_tick) {
		_50ms_tick = false;
		proc_ui_mb_proto_ctrl_data(); /* process ui modbus protocol controlling data(write multiple register) */
	}
}

/**
  * @brief  Retargets the C library printf function to the USART2.
  * @param  None
  * @retval None
  */
PUTCHAR_PROTOTYPE
{
  /* Place your implementation of __io_putchar() here */
  /* e.g. write a character to the usart2 and Loop until the end of transmission */
  HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, 0xFFFF);

  return ch;
}

void Error_Handler1(char* file, int line)
{
	printf("Error_Handler1: file %s on line %d\n", file, line);
}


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
