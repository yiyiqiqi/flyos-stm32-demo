/**
 * @file    board.c
 * @brief   FlyOS STM32 模板板级初始化
 * @details 初始化系统时钟、GPIO、串口和最小调试环境。
 * @version 1.0.0
 * @author  yiyi
 * @date    2026-05-10
 */

#include <stdio.h>

#include "board.h"
#include "bsp_led.h"
#include "gpio.h"
#include "usart.h"

/*===========================================================================*/
/* 私有函数                                                                   */
/*===========================================================================*/

static void Board_PrintResetCause(void)
{
	printf("[board] reset:");

	if (__HAL_RCC_GET_FLAG(RCC_FLAG_SFTRST) != RESET) {
		printf(" sw");
	}
	if (__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST) != RESET) {
		printf(" iwdg");
	}
	if (__HAL_RCC_GET_FLAG(RCC_FLAG_WWDGRST) != RESET) {
		printf(" wwdg");
	}
	if (__HAL_RCC_GET_FLAG(RCC_FLAG_PINRST) != RESET) {
		printf(" pin");
	}
	if (__HAL_RCC_GET_FLAG(RCC_FLAG_PORRST) != RESET) {
		printf(" por");
	}
	if (__HAL_RCC_GET_FLAG(RCC_FLAG_BORRST) != RESET) {
		printf(" bor");
	}

	printf("\r\n");
	__HAL_RCC_CLEAR_RESET_FLAGS();
}

/*===========================================================================*/
/* 公共函数                                                                   */
/*===========================================================================*/

board_status_t Board_Init(void)
{
	HAL_Init();
	SystemClock_Config();
	MX_GPIO_Init();
	MX_USART1_UART_Init();

	setvbuf(stdout, NULL, _IONBF, 0);
	setvbuf(stderr, NULL, _IONBF, 0);

	Debug_Init();
	BSP_LED_Init();
	LED_ALL_OFF();

	printf("\r\n========================================\r\n");
	printf("FlyOS STM32 Template BSP\r\n");
	printf("Board: EmbedFire STM32F429\r\n");
	printf("Clock: %lu MHz\r\n", SystemCoreClock / 1000000UL);
	Board_PrintResetCause();
	printf("Peripherals: LED + USART1\r\n");
	printf("========================================\r\n");

	return BOARD_OK;
}

void SystemClock_Config(void)
{
	RCC_OscInitTypeDef RCC_OscInitStruct = {0};
	RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

	__HAL_RCC_PWR_CLK_ENABLE();
	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	RCC_OscInitStruct.HSEState = RCC_HSE_ON;
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
	RCC_OscInitStruct.PLL.PLLM = 25;
	RCC_OscInitStruct.PLL.PLLN = 360;
	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
	RCC_OscInitStruct.PLL.PLLQ = 7;

	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
		Error_Handler(__FILE__, __LINE__);
	}

	if (HAL_PWREx_EnableOverDrive() != HAL_OK) {
		Error_Handler(__FILE__, __LINE__);
	}

	RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_SYSCLK |
	                              RCC_CLOCKTYPE_HCLK |
	                              RCC_CLOCKTYPE_PCLK1 |
	                              RCC_CLOCKTYPE_PCLK2;
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
	RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK) {
		Error_Handler(__FILE__, __LINE__);
	}
}

void Debug_Init(void)
{
#ifdef DEBUG
	DBGMCU->CR |= (DBGMCU_CR_DBG_SLEEP | DBGMCU_CR_DBG_STOP | DBGMCU_CR_DBG_STANDBY);
#endif
}

void Error_Handler(const char *file, uint32_t line)
{
	(void)file;
	(void)line;

	while (1) {
		LED_R_TOGGLE();
		for (volatile uint32_t delay = 0; delay < 500000U; delay++) {
			__NOP();
		}
	}
}
