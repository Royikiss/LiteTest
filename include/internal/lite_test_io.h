#ifndef LITE_TEST_IO_H
#define LITE_TEST_IO_H

#include "../lite_test_config.h"
#include "lite_test_def.h"          // 需要用到全局状态 g_litetest_state
#include <string.h>                 // 这里是为了使用 strcmp
#include <stdint.h>                 // 为了使用 uintptr_t


// ==========================================
// 全局状态更新宏
// ==========================================
#define GLOBAL_FAILED_TESTS_ADD do { \
    g_litetest_state.failed_tests++; \
} while(0)

#define GLOBAL_PASSED_TESTS_ADD do { \
    g_litetest_state.passing_tests++; \
} while(0)

#define GLOABL_TOTAL_ADD do { \
    g_litetest_state.total_tests++; \
} while(0)

// ==========================================
// 局部状态更新宏
// ==========================================
#if LITE_CONFIG_VERBOSE_ENABLE
#define LOCAL_ASSERT_TOTAL_ADD do { \
    g_litetest_state.current_assert_total++; \
} while(0)

#define LOCAL_ASSERT_FAIL_ADD do { \
    g_litetest_state.current_assert_fail++; \
} while(0)
#else
#define LOCAL_ASSERT_TOTAL_ADD do { } while(0)
#define LOCAL_ASSERT_FAIL_ADD do { } while(0)
#endif


// ==========================================
// 类型打印支持 (Generic Printer)
// ==========================================
void LiteTest_PrintInt(int val);
void LiteTest_PrintFloat(double val); // C17: double 兼容 float
void LiteTest_PrintString(const char* str);
void LiteTest_PrintUnknown(const void* val);

// C11 泛型选择器: 根据类型选择打印函数
#define LITE_FORMAT(x) _Generic((x), \
    int:                LiteTest_PrintInt, \
    long:               LiteTest_PrintInt, \
    unsigned int:       LiteTest_PrintInt, \
    float:              LiteTest_PrintFloat, \
    double:             LiteTest_PrintFloat, \
    char*:              LiteTest_PrintString, \
    const char*:        LiteTest_PrintString, \
    default:            LiteTest_PrintUnknown \
)(x)

// ==========================================
// 通用原语断言 (The "Operator" Design)
// ==========================================
// 传入操作符 op
// fmt_op 是操作符的字符串形式，如 "==" 或 ">"
#define LITE_TEST_OP(expected, actual, op, fmt_op) do { \
    __typeof__(expected)   _val_exp = (expected); \
    __typeof__(actual)     _val_act = (actual); \
    LOCAL_ASSERT_TOTAL_ADD; \
    if (!(_val_exp op _val_act)) { \
        LITE_PRINT("[  FAIL    ] %s:%d: Expected ", __FILE__, __LINE__); \
        LITE_FORMAT(_val_exp); \
        LITE_PRINT(" %s ", fmt_op); \
        LITE_FORMAT(_val_act); \
        LITE_PRINT("\n"); \
        GLOBAL_FAILED_TESTS_ADD; \
        LOCAL_ASSERT_FAIL_ADD; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

// ==========================================
// 字符串专用断言 (String Specialization)
// ==========================================
// 专门处理 strcmp 逻辑
// uintptr_t 是为了避免编译器的“死代码检查”
#define LITE_EXPECT_STREQ(expected, actual) do { \
    const char* _sa = (const char*)(uintptr_t)(expected); \
    const char* _sb = (const char*)(uintptr_t)(actual); \
    LOCAL_ASSERT_TOTAL_ADD; \
    /* 兼容 NULL 情况，防止 strcmp 崩溃 */ \
    int match = (_sa == _sb) || (_sa && _sb && strcmp(_sa, _sb) == 0); \
    if (!match) { \
        LITE_PRINT("[  FAIL    ] %s:%d: Expected string \"%s\", but got \"%s\"\n", \
                   __FILE__, __LINE__, _sa ? _sa : "NULL", _sb ? _sb : "NULL"); \
        GLOBAL_FAILED_TESTS_ADD; \
        LOCAL_ASSERT_FAIL_ADD; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

#define LITE_EXPECT_STRNE(expected, actual) do { \
    const char* _sa = (const char*)(uintptr_t)(expected); \
    const char* _sb = (const char*)(uintptr_t)(actual); \
    LOCAL_ASSERT_TOTAL_ADD; \
    /* 兼容 NULL 情况，防止 strcmp 崩溃 */ \
    int match = (_sa == _sb) || (_sa && _sb && strcmp(_sa, _sb) == 0); \
    if (match) { \
        LITE_PRINT("[  FAIL    ] %s:%d: Expected strings to be different, but both were \"%s\"\n", \
                   __FILE__, __LINE__, _sa ? _sa : "NULL"); \
        GLOBAL_FAILED_TESTS_ADD; \
        LOCAL_ASSERT_FAIL_ADD; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

// ==========================================
// 类型检测器 (Type Detector)
// ==========================================
// 如果是字符串类型，返回 1，否则返回 0
// 这是一个常量表达式，编译器会在编译期算出结果
#define LITE_IS_STRING_TYPE(x) _Generic((x), \
    char*: 1, \
    const char*: 1, \
    default: 0 \
)

// ==========================================
// 用户 API: 
// 智能路由 (The Router)
// ==========================================
// 核心逻辑：
// 利用 if(常量) 进行分支选择。
// 编译器优化（-O0 以上通常都会做）会把不执行的那个分支完全删掉。
// 即使不删掉，因为我们在 LITE_EXPECT_STREQ 里做了 (const char*)(uintptr_t) 强转，
// 所以即使把 int 传进去也不会产生编译警告。
#define EXPECT_EQ(expected, actual) do { \
    if (LITE_IS_STRING_TYPE(expected)) { \
        LITE_EXPECT_STREQ(expected, actual); \
    } else { \
        LITE_TEST_OP(expected, actual, ==, "=="); \
    } \
} while(0)

#define EXPECT_NE(expected, actual) do { \
    if (LITE_IS_STRING_TYPE(expected)) { \
        LITE_EXPECT_STRNE(expected, actual); \
    } else { \
        LITE_TEST_OP(expected, actual, !=, "!="); \
    } \
} while(0)

// ==========================================
// 布尔断言 (Boolean) -> 新增
// ==========================================
#define EXPECT_TRUE(condition) do { \
    LOCAL_ASSERT_TOTAL_ADD; \
    if (!(condition)) { \
        LITE_PRINT("[  FAIL    ] %s:%d: Expected condition to be true, but got false\n", \
                   __FILE__, __LINE__); \
        LOCAL_ASSERT_FAIL_ADD; \
        GLOBAL_FAILED_TESTS_ADD; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

#define EXPECT_FALSE(condition) do { \
    LOCAL_ASSERT_TOTAL_ADD; \
    if (condition) { \
        LITE_PRINT("[  FAIL    ] %s:%d: Expected condition to be false, but got true\n", \
                   __FILE__, __LINE__); \
        LOCAL_ASSERT_FAIL_ADD; \
        GLOBAL_FAILED_TESTS_ADD; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

// 显式字符串断言：用于强制字符串比较
#define EXPECT_STREQ(expected, actual) LITE_EXPECT_STREQ(expected, actual)
#define EXPECT_STRNE(expected, actual) LITE_EXPECT_STRNE(expected, actual)

// 其他操作符断言 (直接复原语逻辑)
#define EXPECT_LT(expected, actual) LITE_TEST_OP(expected, actual, < , "<")
#define EXPECT_LE(expected, actual) LITE_TEST_OP(expected, actual, <=, "<=")
#define EXPECT_GT(expected, actual) LITE_TEST_OP(expected, actual, > , ">")
#define EXPECT_GE(expected, actual) LITE_TEST_OP(expected, actual, >=, ">=")

#endif
