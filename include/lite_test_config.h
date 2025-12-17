/**
 * @file lite_test_config.h
 * @brief LiteTest 框架配置文件
 * 
 * 用户可以在此文件中修改配置选项以适配不同平台
 */

#ifndef LITE_TEST_CONFIG_H
#define LITE_TEST_CONFIG_H

#include "lite_test_port.h"

// ===================================================
//  核心适配层 [必填]
// ===================================================

/**
 * @brief 底层打印接口，映射到移植层函数
 */
#define LITE_PRINT(fmt, ...)   LitePort_Printf(fmt, ##__VA_ARGS__)

// ===================================================
//  功能开关 [选填]
// ===================================================

/**
 * @brief 启用 ANSI 颜色输出
 * @note  嵌入式串口终端可能不支持颜色，建议设为 0
 */
#define LITE_CONFIG_COLOR_ENABLE    1

/**
 * @brief 启用详细模式（显示每个测试的断言统计）
 */
#define LITE_CONFIG_VERBOSE_ENABLE  1

/**
 * @brief 启用测试耗时统计
 * @note  需要实现 LitePort_GetTickMs()
 */
#define LITE_CONFIG_TIMING_ENABLE   0

#endif // LITE_TEST_CONFIG_H
