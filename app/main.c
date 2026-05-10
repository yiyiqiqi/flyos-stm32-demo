/**
 * @file    main.c
 * @brief   FlyOS STM32 模板应用入口
 * @details 完成板级初始化后启动默认的 LED/UART 演示。
 * @version 1.0.0
 * @author  yiyi
 * @date    2026-05-10
 */

#include <stdint.h>
#include <stdio.h>

#include "board.h"
#include "flyos_demo.h"
#include "stm32f4xx_hal.h"

/*===========================================================================*/
/* 私有函数                                                                   */
/*===========================================================================*/

static void display_banner(void)
{
	printf("\r\n");
	printf("========================================\r\n");
	printf("FlyOS STM32 Template\r\n");
	printf("========================================\r\n");
	printf("System Clock: %lu MHz\r\n", SystemCoreClock / 1000000U);
	printf("Runtime: FlyOS Kernel Demo\r\n");
	printf("Version: %s\r\n", FlyOS_Demo_GetVersion());
	printf("Demo: static infrastructure + dynamic workflow\r\n");
	printf("Focus: task scheduling, IPC, static create, dynamic create\r\n");
	printf("========================================\r\n");
}

/*===========================================================================*/
/* 公共函数                                                                   */
/*===========================================================================*/

int main(void)
{
	if (Board_Init() != BOARD_OK) {
		Error_Handler(__FILE__, __LINE__);
	}

	display_banner();
	FlyOS_Demo_Start();

	while (1) {
	}
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
	printf("Assert failed: file %s on line %lu\r\n", file, (unsigned long)line);
	Error_Handler((const char *)file, line);
}
#endif
