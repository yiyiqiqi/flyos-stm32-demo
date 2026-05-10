/**
 * @file    board.h
 * @brief   FlyOS STM32 模板板级支持头文件
 * @version 1.0.0
 * @author  yiyi
 * @date    2026-05-10
 */

#ifndef __BOARD_H
#define __BOARD_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

#include "stm32f4xx_hal.h"

typedef enum {
	BOARD_OK = 0,
	BOARD_ERROR = 1
} board_status_t;

#define LED_R_GPIO_PORT         GPIOH
#define LED_R_GPIO_PIN          GPIO_PIN_10
#define LED_R_GPIO_CLK_ENABLE() __HAL_RCC_GPIOH_CLK_ENABLE()

#define LED_G_GPIO_PORT         GPIOH
#define LED_G_GPIO_PIN          GPIO_PIN_11
#define LED_G_GPIO_CLK_ENABLE() __HAL_RCC_GPIOH_CLK_ENABLE()

#define LED_B_GPIO_PORT         GPIOH
#define LED_B_GPIO_PIN          GPIO_PIN_12
#define LED_B_GPIO_CLK_ENABLE() __HAL_RCC_GPIOH_CLK_ENABLE()

#define SYSTEM_CLOCK_FREQ 180000000UL

board_status_t Board_Init(void);
void SystemClock_Config(void);
void Debug_Init(void);
void Error_Handler(const char *file, uint32_t line);

#define ERROR_HANDLER() Error_Handler(__FILE__, __LINE__)

#ifdef __cplusplus
}
#endif

#endif /* __BOARD_H */
