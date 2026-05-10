/**
 * @file    bsp_led.c
 * @brief   模板板级 LED 辅助接口
 * @details 提供最小的亮灭和翻转接口，保持默认演示路径简单直接。
 * @version 1.0.0
 * @author  yiyi
 * @date    2026-05-10
 */

#include "bsp_led.h"

void BSP_LED_Init(void)
{
	LED_ALL_OFF();
}

void BSP_LED_On(led_id_t led_id)
{
	switch (led_id) {
		case LED_RED:
			LED_R_ON();
			break;
		case LED_GREEN:
			LED_G_ON();
			break;
		case LED_BLUE:
			LED_B_ON();
			break;
		default:
			break;
	}
}

void BSP_LED_Off(led_id_t led_id)
{
	switch (led_id) {
		case LED_RED:
			LED_R_OFF();
			break;
		case LED_GREEN:
			LED_G_OFF();
			break;
		case LED_BLUE:
			LED_B_OFF();
			break;
		default:
			break;
	}
}

void BSP_LED_Toggle(led_id_t led_id)
{
	switch (led_id) {
		case LED_RED:
			LED_R_TOGGLE();
			break;
		case LED_GREEN:
			LED_G_TOGGLE();
			break;
		case LED_BLUE:
			LED_B_TOGGLE();
			break;
		default:
			break;
	}
}
