#ifndef LITE_TEST_PORT_H
#define LITE_TEST_PORT_H

#include <stddef.h>
#include <stdint.h>

// ===================================================
//  硬件适配层接口 (HAL Interface)
//  用户必须在自己的项目中实现这些函数
// ===================================================

#ifdef __cplusplus
extern "C" {
#endif

// ---------------------------------------------------
//  必须实现的接口
// ---------------------------------------------------

/**
 * @brief 打印格式化字符串（类似 printf）
 * @param fmt 格式化字符串
 * @param ... 可变参数
 * 
 * 示例实现 (STM32 HAL):
 *   void LitePort_Printf(const char* fmt, ...) {
 *       char buf[256];
 *       va_list args;
 *       va_start(args, fmt);
 *       int len = vsnprintf(buf, sizeof(buf), fmt, args);
 *       va_end(args);
 *       HAL_UART_Transmit(&huart1, (uint8_t*)buf, len, HAL_MAX_DELAY);
 *   }
 */
void LitePort_Printf(const char* fmt, ...);

// ---------------------------------------------------
//  可选实现的接口（有默认弱定义）
// ---------------------------------------------------

/**
 * @brief 测试开始前的初始化钩子
 * @note  可用于初始化串口、LED 指示灯等
 */
void LitePort_Init(void);

/**
 * @brief 测试全部完成后的清理钩子
 * @param passed 通过的测试数
 * @param failed 失败的测试数
 * @note  可用于控制 LED 指示测试结果、进入低功耗等
 */
void LitePort_Finalize(int passed, int failed);

/**
 * @brief 测试失败时的断言处理钩子
 * @param file 失败所在的文件名
 * @param line 失败所在的行号
 * @param expr 失败的表达式
 * @note  可用于触发断点、蜂鸣器报警等
 */
void LitePort_OnAssertFail(const char* file, int line, const char* expr);

/**
 * @brief 获取当前时间戳（毫秒）
 * @return 当前时间戳，用于测试耗时统计
 * @note  返回 0 表示不支持计时功能
 * 
 * 示例实现 (STM32 HAL):
 *   uint32_t LitePort_GetTickMs(void) {
 *       return HAL_GetTick();
 *   }
 */
uint32_t LitePort_GetTickMs(void);

#ifdef __cplusplus
}
#endif

#endif // LITE_TEST_PORT_H