/**
 * @file lite_test_port.c
 * @brief 默认的 PC 平台实现（使用标准库）
 * 
 * 嵌入式用户应该：
 * 1. 复制 lite_test_port_template.c 到自己的项目
 * 2. 实现其中的函数
 * 3. 编译时不要链接此文件
 */

#include "lite_test_port.h"
#include <stdio.h>
#include <stdarg.h>

// ---------------------------------------------------
//  PC 平台默认实现
// ---------------------------------------------------

void LitePort_Printf(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
}

// ---------------------------------------------------
//  弱符号默认实现（可被用户覆盖）
// ---------------------------------------------------

#if defined(__GNUC__) || defined(__clang__)
    #define LITE_WEAK __attribute__((weak))
#elif defined(__ICCARM__)
    #define LITE_WEAK __weak
#else
    #define LITE_WEAK
#endif

LITE_WEAK void LitePort_Init(void) {
    // 默认空实现
}

LITE_WEAK void LitePort_Finalize(int passed, int failed) {
    (void)passed;
    (void)failed;
    // 默认空实现
}

LITE_WEAK void LitePort_OnAssertFail(const char* file, int line, const char* expr) {
    (void)file;
    (void)line;
    (void)expr;
    // 默认空实现，用户可在此设置断点或触发报警
}

LITE_WEAK uint32_t LitePort_GetTickMs(void) {
    // PC 平台可以使用 clock()，但默认返回 0 表示不计时
    return 0;
}