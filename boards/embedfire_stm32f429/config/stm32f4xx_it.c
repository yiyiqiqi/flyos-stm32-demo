/**
 * @file    stm32f4xx_it.c
 * @brief   模板最小中断处理实现
 * @details 保留 SysTick 与最基本的异常处理路径，SVC/PendSV 由内核端口层提供。
 * @version 1.0.0
 * @author  yiyi
 * @date    2026-05-10
 */

#include "stm32f4xx_hal.h"
#include "stm32f4xx_it.h"

void flyos_systick_handler(void);

void NMI_Handler(void)
{
}

void HardFault_Handler(void)
{
	while (1) {
	}
}

void MemManage_Handler(void)
{
	while (1) {
	}
}

void BusFault_Handler(void)
{
	while (1) {
	}
}

void UsageFault_Handler(void)
{
	while (1) {
	}
}

void DebugMon_Handler(void)
{
}

void SysTick_Handler(void)
{
	HAL_IncTick();
	flyos_systick_handler();
}
