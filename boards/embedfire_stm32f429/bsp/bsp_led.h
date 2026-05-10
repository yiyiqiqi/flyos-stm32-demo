/**
 * @file    bsp_led.h
 * @brief   模板板级 LED 辅助接口头文件
 * @version 1.0.0
 * @author  yiyi
 * @date    2026-05-10
 */

#ifndef __BSP_LED_H
#define __BSP_LED_H

#ifdef __cplusplus
extern "C" {
#endif

#include "board.h"

typedef enum {
	LED_RED = 0,
	LED_GREEN = 1,
	LED_BLUE = 2,
	LED_COUNT = 3
} led_id_t;

#define LED_R_PORT LED_R_GPIO_PORT
#define LED_R_PIN  LED_R_GPIO_PIN
#define LED_G_PORT LED_G_GPIO_PORT
#define LED_G_PIN  LED_G_GPIO_PIN
#define LED_B_PORT LED_B_GPIO_PORT
#define LED_B_PIN  LED_B_GPIO_PIN

#define LED_R_ON()     HAL_GPIO_WritePin(LED_R_PORT, LED_R_PIN, GPIO_PIN_RESET)
#define LED_R_OFF()    HAL_GPIO_WritePin(LED_R_PORT, LED_R_PIN, GPIO_PIN_SET)
#define LED_R_TOGGLE() HAL_GPIO_TogglePin(LED_R_PORT, LED_R_PIN)

#define LED_G_ON()     HAL_GPIO_WritePin(LED_G_PORT, LED_G_PIN, GPIO_PIN_RESET)
#define LED_G_OFF()    HAL_GPIO_WritePin(LED_G_PORT, LED_G_PIN, GPIO_PIN_SET)
#define LED_G_TOGGLE() HAL_GPIO_TogglePin(LED_G_PORT, LED_G_PIN)

#define LED_B_ON()     HAL_GPIO_WritePin(LED_B_PORT, LED_B_PIN, GPIO_PIN_RESET)
#define LED_B_OFF()    HAL_GPIO_WritePin(LED_B_PORT, LED_B_PIN, GPIO_PIN_SET)
#define LED_B_TOGGLE() HAL_GPIO_TogglePin(LED_B_PORT, LED_B_PIN)

#define LED_ALL_ON()  do { LED_R_ON(); LED_G_ON(); LED_B_ON(); } while (0)
#define LED_ALL_OFF() do { LED_R_OFF(); LED_G_OFF(); LED_B_OFF(); } while (0)

void BSP_LED_Init(void);
void BSP_LED_On(led_id_t led_id);
void BSP_LED_Off(led_id_t led_id);
void BSP_LED_Toggle(led_id_t led_id);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_LED_H */
