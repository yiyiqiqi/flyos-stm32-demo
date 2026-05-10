/**
 * @file    syscalls.c
 * @brief   模板的 newlib 系统调用适配层
 * @details 提供 UART 控制台输出、基础堆增长和最小 POSIX 桩函数。
 * @version 1.0.0
 * @author  yiyi
 * @date    2026-05-10
 */

#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>

#include "flyos_port.h"
#include "stm32f4xx_hal.h"

#ifndef STDIN_FILENO
	#define STDIN_FILENO 0
#endif

#ifndef STDOUT_FILENO
	#define STDOUT_FILENO 1
#endif

#ifndef STDERR_FILENO
	#define STDERR_FILENO 2
#endif

#define UART_CONSOLE_TIMEOUT_MS 20U
#define HEAP_STACK_GUARD_BYTES  1024

extern UART_HandleTypeDef huart1;
extern char _end;
extern char _estack;

static char *heap_end;

/*===========================================================================*/
/* 私有函数                                                                   */
/*===========================================================================*/

static int uart_wait_flag(UART_HandleTypeDef *huart, uint32_t flag, uint32_t timeout_ms)
{
	uint32_t start = HAL_GetTick();

	while ((huart->Instance->SR & flag) == 0U) {
		if ((HAL_GetTick() - start) >= timeout_ms) {
			return -1;
		}
	}

	return 0;
}

static int uart_console_write(UART_HandleTypeDef *huart, const uint8_t *ptr, int len)
{
	int i;

	if (huart == NULL || huart->Instance == NULL || ptr == NULL || len <= 0) {
		return 0;
	}

	if ((huart->Instance->CR1 & (USART_CR1_UE | USART_CR1_TE)) !=
	    (USART_CR1_UE | USART_CR1_TE)) {
		return -1;
	}

	for (i = 0; i < len; i++) {
		if (uart_wait_flag(huart, USART_SR_TXE, UART_CONSOLE_TIMEOUT_MS) != 0) {
			return (i > 0) ? i : -1;
		}

		huart->Instance->DR = ptr[i];
	}

	if (uart_wait_flag(huart, USART_SR_TC, UART_CONSOLE_TIMEOUT_MS) != 0) {
		return len;
	}

	return len;
}

/*===========================================================================*/
/* FlyOS 调试接口                                                             */
/*===========================================================================*/

flyos_err_t flyos_port_debug_write(const char *data, flyos_u32_t len)
{
	int written;

	if (data == NULL || len == 0U) {
		return FLYOS_INVALID;
	}

	written = uart_console_write(&huart1, (const uint8_t *)data, (int)len);
	return (written >= 0) ? FLYOS_OK : FLYOS_ERROR;
}

/*===========================================================================*/
/* newlib 系统调用                                                            */
/*===========================================================================*/

int _write(int file, char *ptr, int len)
{
	if (file == STDOUT_FILENO || file == STDERR_FILENO) {
		return uart_console_write(&huart1, (const uint8_t *)ptr, len);
	}

	errno = EBADF;
	return -1;
}

int _read(int file, char *ptr, int len)
{
	(void)ptr;
	(void)len;

	if (file == STDIN_FILENO) {
		return 0;
	}

	errno = EBADF;
	return -1;
}

int _isatty(int file)
{
	if (file == STDIN_FILENO || file == STDOUT_FILENO || file == STDERR_FILENO) {
		return 1;
	}

	errno = EBADF;
	return 0;
}

int _close(int file)
{
	(void)file;
	errno = EBADF;
	return -1;
}

int _fstat(int file, struct stat *st)
{
	if (file == STDIN_FILENO || file == STDOUT_FILENO || file == STDERR_FILENO) {
		st->st_mode = S_IFCHR;
		return 0;
	}

	errno = EBADF;
	return -1;
}

int _lseek(int file, int offset, int whence)
{
	(void)offset;
	(void)whence;

	if (file == STDIN_FILENO || file == STDOUT_FILENO || file == STDERR_FILENO) {
		return 0;
	}

	errno = EBADF;
	return -1;
}

void *_sbrk(int incr)
{
	char *prev_heap_end;

	if (heap_end == NULL) {
		heap_end = &_end;
	}

	prev_heap_end = heap_end;
	if (heap_end + incr > (char *)&_estack - HEAP_STACK_GUARD_BYTES) {
		errno = ENOMEM;
		return (void *)-1;
	}

	heap_end += incr;
	return (void *)prev_heap_end;
}

int _getpid(void)
{
	return 1;
}

void _exit(int status)
{
	(void)status;

	while (1) {
	}
}

int _kill(int pid, int sig)
{
	(void)pid;
	(void)sig;

	errno = EINVAL;
	return -1;
}

uint32_t _times(void)
{
	return HAL_GetTick();
}
