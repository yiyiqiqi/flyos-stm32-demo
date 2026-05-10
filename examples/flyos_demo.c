/**
 * @file    flyos_demo.c
 * @brief   模板默认 FlyOS LED/UART 演示
 * @details 演示一条自然的混合模型：
 *          - 静态创建系统基础设施对象；
 *          - 动态创建业务工作流对象。
 * @version 1.0.0
 * @author  yiyi
 * @date    2026-05-10
 */

#include <stdarg.h>
#include <stdio.h>

#include "bsp_led.h"
#include "flyos_demo.h"
#include "flyos_ipc.h"
#include "flyos_kernel.h"

#define DEMO_LED_PERIOD_TICKS       500U
#define DEMO_HEARTBEAT_PERIOD_TICKS 1000U
#define DEMO_MESSAGE_PERIOD_TICKS   2000U
#define DEMO_QUEUE_DEPTH            8U
#define DEMO_STACK_SIZE             1024U

#define FLYOS_DEMO_STR_INNER(x) #x
#define FLYOS_DEMO_STR(x)       FLYOS_DEMO_STR_INNER(x)

typedef struct {
	flyos_u32_t  sequence;
	flyos_tick_t produced_at;
} demo_message_t;

/*===========================================================================*/
/* 演示状态                                                                   */
/*===========================================================================*/

static flyos_mutex_t *g_uart_mutex;
static flyos_queue_t *g_message_queue;

static flyos_tcb_t *g_producer_task;
static flyos_tcb_t *g_consumer_task;

static flyos_mutex_t g_uart_mutex_buffer;

static flyos_tcb_t g_led_tcb;
static flyos_tcb_t g_heartbeat_tcb;

static uint8_t g_led_stack[DEMO_STACK_SIZE]       FLYOS_ALIGNED(8);
static uint8_t g_heartbeat_stack[DEMO_STACK_SIZE] FLYOS_ALIGNED(8);

static const char g_demo_version[] =
	FLYOS_DEMO_STR(FLYOS_VERSION_MAJOR) "."
	FLYOS_DEMO_STR(FLYOS_VERSION_MINOR) "."
	FLYOS_DEMO_STR(FLYOS_VERSION_PATCH);

/*===========================================================================*/
/* 私有函数                                                                   */
/*===========================================================================*/

static void demo_log(const char *fmt, ...)
{
	va_list args;

	if (g_uart_mutex != NULL) {
		(void)flyos_mutex_lock(g_uart_mutex, FLYOS_WAIT_FOREVER);
	}

	va_start(args, fmt);
	(void)vprintf(fmt, args);
	va_end(args);

	if (g_uart_mutex != NULL) {
		(void)flyos_mutex_unlock(g_uart_mutex);
	}
}

static void log_demo_overview(void)
{
	demo_log("[demo] overview:\r\n");
	demo_log("[demo]   static  -> uart_mutex + led_task + heartbeat_task\r\n");
	demo_log("[demo]   dynamic -> queue + producer_task + consumer_task\r\n");
	demo_log("[demo] expected:\r\n");
	demo_log("[demo]   1) green LED toggles periodically\r\n");
	demo_log("[demo]   2) heartbeat logs show the scheduler is alive\r\n");
	demo_log("[demo]   3) queue send/recv logs show dynamic workflow traffic\r\n");
}

static void led_task(void *arg)
{
	flyos_tick_t wake_tick = flyos_kernel_get_tick_count();
	flyos_u32_t  blink_count = 0U;

	FLYOS_UNUSED(arg);

	while (1) {
		LED_G_TOGGLE();
		blink_count++;

		if ((blink_count % 4U) == 0U) {
			demo_log("[static task] led pulse=%lu tick=%lu\r\n",
			         (unsigned long)blink_count,
			         (unsigned long)flyos_kernel_get_tick_count());
		}

		(void)flyos_task_delay_until(&wake_tick, DEMO_LED_PERIOD_TICKS);
	}
}

static void heartbeat_task(void *arg)
{
	flyos_tick_t wake_tick = flyos_kernel_get_tick_count();

	FLYOS_UNUSED(arg);

	while (1) {
		demo_log("[static task] heartbeat tick=%lu queue=%lu dyn(producer=%p consumer=%p)\r\n",
		         (unsigned long)flyos_kernel_get_tick_count(),
		         (unsigned long)flyos_queue_get_count(g_message_queue),
		         (void *)g_producer_task,
		         (void *)g_consumer_task);

		(void)flyos_task_delay_until(&wake_tick, DEMO_HEARTBEAT_PERIOD_TICKS);
	}
}

static void producer_task(void *arg)
{
	flyos_tick_t   wake_tick = flyos_kernel_get_tick_count();
	flyos_u32_t    sequence = 0U;
	demo_message_t message;

	FLYOS_UNUSED(arg);

	while (1) {
		sequence++;
		message.sequence = sequence;
		message.produced_at = flyos_kernel_get_tick_count();

		if (flyos_queue_send(g_message_queue, &message, FLYOS_WAIT_FOREVER) == FLYOS_OK) {
			demo_log("[dynamic task] queue send seq=%lu at tick=%lu\r\n",
			         (unsigned long)message.sequence,
			         (unsigned long)message.produced_at);
		}

		(void)flyos_task_delay_until(&wake_tick, DEMO_MESSAGE_PERIOD_TICKS);
	}
}

static void consumer_task(void *arg)
{
	demo_message_t message;

	FLYOS_UNUSED(arg);

	while (1) {
		if (flyos_queue_receive(g_message_queue, &message, FLYOS_WAIT_FOREVER) == FLYOS_OK) {
			demo_log("[dynamic task] queue recv seq=%lu latency=%lu tick=%lu\r\n",
			         (unsigned long)message.sequence,
			         (unsigned long)(flyos_kernel_get_tick_count() - message.produced_at),
			         (unsigned long)flyos_kernel_get_tick_count());
		}
	}
}

static int create_static_task(flyos_tcb_t *tcb,
                              uint8_t *stack,
                              const char *name,
                              flyos_task_proc_t proc,
                              flyos_u8_t priority)
{
	flyos_task_config_t config = {
		.name = name,
		.proc = proc,
		.param = NULL,
		.stack_buffer = stack,
		.stack_size = DEMO_STACK_SIZE,
		.priority = priority,
		.time_slice = 0U
	};

	return (flyos_task_create(tcb, &config) != NULL) ? 0 : -1;
}

static int create_dynamic_task(flyos_tcb_t **task_out,
                               const char *name,
                               flyos_task_proc_t proc,
                               flyos_u8_t priority)
{
	flyos_task_config_t config = {
		.name = name,
		.proc = proc,
		.param = NULL,
		.stack_buffer = NULL,
		.stack_size = DEMO_STACK_SIZE,
		.priority = priority,
		.time_slice = 0U
	};

	*task_out = flyos_task_create(NULL, &config);
	return (*task_out != NULL) ? 0 : -1;
}

/*===========================================================================*/
/* 公共接口                                                                   */
/*===========================================================================*/

const char *FlyOS_Demo_GetVersion(void)
{
	return g_demo_version;
}

void FlyOS_Demo_Start(void)
{
	if (flyos_kernel_init() != FLYOS_OK) {
		printf("[demo] flyos_kernel_init failed\r\n");
		return;
	}

	g_uart_mutex = flyos_mutex_create(&g_uart_mutex_buffer);
	g_message_queue = flyos_queue_create(NULL,
	                                     NULL,
	                                     sizeof(demo_message_t),
	                                     DEMO_QUEUE_DEPTH);

	if (g_uart_mutex == NULL || g_message_queue == NULL) {
		printf("[demo] object creation failed\r\n");
		return;
	}

	if (create_static_task(&g_led_tcb, g_led_stack, "led_static", led_task, 4U) != 0 ||
	    create_static_task(&g_heartbeat_tcb,
	                       g_heartbeat_stack,
	                       "hb_static",
	                       heartbeat_task,
	                       6U) != 0 ||
	    create_dynamic_task(&g_producer_task, "producer_dyn", producer_task, 8U) != 0 ||
	    create_dynamic_task(&g_consumer_task, "consumer_dyn", consumer_task, 8U) != 0) {
		printf("[demo] task creation failed\r\n");
		return;
	}

	log_demo_overview();
	demo_log("[demo] static objects : uart_mutex=%p led_task=%p heartbeat_task=%p\r\n",
	         (void *)g_uart_mutex,
	         (void *)&g_led_tcb,
	         (void *)&g_heartbeat_tcb);
	demo_log("[demo] dynamic objects: queue=%p producer=%p consumer=%p\r\n",
	         (void *)g_message_queue,
	         (void *)g_producer_task,
	         (void *)g_consumer_task);
	demo_log("[demo] scheduler start\r\n");

	if (flyos_kernel_start() != FLYOS_OK) {
		printf("[demo] scheduler returned unexpectedly\r\n");
	}
}
