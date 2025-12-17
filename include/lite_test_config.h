#ifndef LITE_TEST_CONFIG_H
#define LITE_TEST_CONFIG_H

#include "lite_test_port.h"

// ==========================================
// [必填] 核心适配层
// ==========================================

#define LITE_PRINT(fmt, ...)   LitePort_Printf(fmt, ##__VA_ARGS__)

// ==========================================
// [选填] 功能开关
// ==========================================

// 启用 ANSI 颜色输出 (1:启用, 0:禁用)
// 注意：嵌入式串口终端可能不支持颜色，建议设为 0
#define LITE_CONFIG_COLOR_ENABLE    1

#define LITE_CONFIG_VERBOSE_ENABLE  1
// 启用详细模式 (1:启用, 0:禁用)

// 启用测试耗时统计 (1:启用, 0:禁用)
// 需要实现 LitePort_GetTickMs()
#define LITE_CONFIG_TIMING_ENABLE   0

#endif // LITE_TEST_CONFIG_H
