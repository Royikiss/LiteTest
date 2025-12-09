#ifndef LITE_TEST_CONFIG_H
#define LITE_TEST_CONFIG_H

#include <stdio.h>

// ==========================================
// [必填] 核心适配层
// ==========================================

// 定义底层打印接口，PC 上直接映射到标准库 printf
#define LITE_PRINT(fmt, ...)   printf(fmt, ##__VA_ARGS__)

// ==========================================
// [选填] 功能开关
// ==========================================

// 启用 ANSI 颜色输出 (1:启用, 0:禁用)
#define LITE_CONFIG_COLOR_ENABLE    1

#define LITE_CONFIG_VERBOSE_ENABLE  1

#endif // LITE_TEST_CONFIG_H
