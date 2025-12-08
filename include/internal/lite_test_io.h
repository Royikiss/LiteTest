#ifndef LITE_TEST_IO_H
#define LITE_TEST_IO_H

#include "../lite_test_config.h"
#include "lite_test_def.h"          // 需要用到全局状态 g_litetest_state

// 底层打印函数的声明 (将在 src/lite_test.c 中实现)
void LiteTest_PrintInt(int val);
void LiteTest_PrintUnknown(const void* val);

// C11 泛型选择器: 根据类型选择打印函数
#define LITE_FORMAT(x) _Generic((x), \
    int: LiteTest_PrintInt, \
    default: LiteTest_PrintUnknown \
)(x)

// 基础比较宏 EXPECT_EQ
#define EXPECT_EQ(expected, actual) do { \
    __typeof__(expected)   _val_exp = (expected); \
    __typeof__(actual)     _val_act = (actual); \
    if (_val_exp != _val_act) { \
        LITE_PRINT("[  FAIL    ] Expected "); \
        LITE_FORMAT(_val_exp); \
        LITE_PRINT(", but got "); \
        LITE_FORMAT(_val_act); \
        LITE_PRINT("\n"); \
        g_litetest_state.failed_tests++; \
    } \
} while(0)

#endif
