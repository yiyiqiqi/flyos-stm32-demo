/**
 * @file    usart.h
 * @brief   模板板级 USART1 初始化头文件
 * @version 1.0.0
 * @author  yiyi
 * @date    2026-05-10
 */

#ifndef __USART_H
#define __USART_H

#ifdef __cplusplus
extern "C" {
#endif

#include "board.h"

extern UART_HandleTypeDef huart1;

void MX_USART1_UART_Init(void);

#ifdef __cplusplus
}
#endif

#endif /* __USART_H */
