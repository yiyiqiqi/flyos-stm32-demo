/**
 * @file    flyos_demo.h
 * @brief   模板默认 FlyOS 演示接口
 * @version 1.0.0
 * @author  yiyi
 * @date    2026-05-10
 */

#ifndef FLYOS_DEMO_H
#define FLYOS_DEMO_H

#ifdef __cplusplus
extern "C" {
#endif

const char *FlyOS_Demo_GetVersion(void);
void FlyOS_Demo_Start(void);

#ifdef __cplusplus
}
#endif

#endif /* FLYOS_DEMO_H */
