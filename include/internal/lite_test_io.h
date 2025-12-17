/**
 * @file lite_test_io.h
 * @brief 断言宏定义与 I/O 输出支持
 */

#ifndef LITE_TEST_IO_H
#define LITE_TEST_IO_H

#ifdef __cplusplus
extern "C" {
#endif

#include "../lite_test_config.h"
#include "../lite_test_port.h"
#include "lite_test_def.h"
#include <string.h>
#include <stdint.h>

// ===================================================
//  全局状态更新宏
// ===================================================

#define GLOBAL_FAILED_TESTS_ADD do { \
    g_litetest_state.failed_tests++; \
} while(0)

#define GLOBAL_PASSED_TESTS_ADD do { \
    g_litetest_state.passing_tests++; \
} while(0)

#define GLOABL_TOTAL_ADD do { \
    g_litetest_state.total_tests++; \
} while(0)

// ---------------------------------------------------
//  局部状态更新宏
// ---------------------------------------------------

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

// ===================================================
//  类型打印支持
// ===================================================

/**
 * @brief 打印整数值
 */
void LiteTest_PrintInt(int val);

/**
 * @brief 打印浮点数值
 * @note  C17 标准中 double 兼容 float
 */
void LiteTest_PrintFloat(double val);

/**
 * @brief 打印字符串
 */
void LiteTest_PrintString(const char* str);

/**
 * @brief 打印未知类型（输出地址）
 */
void LiteTest_PrintUnknown(const void* val);

/**
 * @brief C11 泛型选择器，根据类型选择打印函数
 */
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

// ===================================================
//  EXPECT 系列宏（失败后继续执行）
// ===================================================

// ---------------------------------------------------
//  通用原语断言
// ---------------------------------------------------

/**
 * @brief 通用比较断言原语
 * @param expected 期望值
 * @param actual   实际值
 * @param op       比较操作符
 * @param fmt_op   操作符的字符串形式
 */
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
        LitePort_OnAssertFail(__FILE__, __LINE__, #expected " " fmt_op " " #actual); \
        GLOBAL_FAILED_TESTS_ADD; \
        LOCAL_ASSERT_FAIL_ADD; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

// ---------------------------------------------------
//  字符串专用断言
// ---------------------------------------------------

/**
 * @brief 字符串相等断言
 * @note  使用 uintptr_t 强转避免编译器"死代码检查"警告
 */
#define LITE_EXPECT_STREQ(expected, actual) do { \
    const char* _sa = (const char*)(uintptr_t)(expected); \
    const char* _sb = (const char*)(uintptr_t)(actual); \
    LOCAL_ASSERT_TOTAL_ADD; \
    int match = (_sa == _sb) || (_sa && _sb && strcmp(_sa, _sb) == 0); \
    if (!match) { \
        LITE_PRINT("[  FAIL    ] %s:%d: Expected string \"%s\", but got \"%s\"\n", \
                   __FILE__, __LINE__, _sa ? _sa : "NULL", _sb ? _sb : "NULL"); \
        LitePort_OnAssertFail(__FILE__, __LINE__, #expected " == " #actual); \
        GLOBAL_FAILED_TESTS_ADD; \
        LOCAL_ASSERT_FAIL_ADD; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

/**
 * @brief 字符串不等断言
 */
#define LITE_EXPECT_STRNE(expected, actual) do { \
    const char* _sa = (const char*)(uintptr_t)(expected); \
    const char* _sb = (const char*)(uintptr_t)(actual); \
    LOCAL_ASSERT_TOTAL_ADD; \
    int match = (_sa == _sb) || (_sa && _sb && strcmp(_sa, _sb) == 0); \
    if (match) { \
        LITE_PRINT("[  FAIL    ] %s:%d: Expected strings to be different, but both were \"%s\"\n", \
                   __FILE__, __LINE__, _sa ? _sa : "NULL"); \
        LitePort_OnAssertFail(__FILE__, __LINE__, #expected " != " #actual); \
        GLOBAL_FAILED_TESTS_ADD; \
        LOCAL_ASSERT_FAIL_ADD; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

// ---------------------------------------------------
//  类型检测器
// ---------------------------------------------------

/**
 * @brief 检测是否为字符串类型
 * @note  编译期常量表达式
 */
#define LITE_IS_STRING_TYPE(x) _Generic((x), \
    char*: 1, \
    const char*: 1, \
    default: 0 \
)

// ---------------------------------------------------
//  用户 API - 智能路由
// ---------------------------------------------------

/**
 * @brief 相等断言（支持数值和字符串）
 * @note  利用 if(常量) 进行分支选择，编译器会优化删除死代码
 */
#define EXPECT_EQ(expected, actual) do { \
    if (LITE_IS_STRING_TYPE(expected)) { \
        LITE_EXPECT_STREQ(expected, actual); \
    } else { \
        LITE_TEST_OP(expected, actual, ==, "=="); \
    } \
} while(0)

/**
 * @brief 不等断言（支持数值和字符串）
 */
#define EXPECT_NE(expected, actual) do { \
    if (LITE_IS_STRING_TYPE(expected)) { \
        LITE_EXPECT_STRNE(expected, actual); \
    } else { \
        LITE_TEST_OP(expected, actual, !=, "!="); \
    } \
} while(0)

/**
 * @brief 条件为真断言
 */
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

/**
 * @brief 条件为假断言
 */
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

/**
 * @def EXPECT_STREQ
 * @brief 字符串相等断言, 用于显示字符串比较，EXPECT_EQ也可以用于字符串但不显示内容
 */
#define EXPECT_STREQ(expected, actual) LITE_EXPECT_STREQ(expected, actual)

/**
 * @def EXPECT_STRNE
 * @brief 字符串不等断言, 用于显示字符串比较，EXPECT_NE也可以用于字符串但不显示内容
 */
#define EXPECT_STRNE(expected, actual) LITE_EXPECT_STRNE(expected, actual)

/**
 * @def EXPECT_LT
 * @brief 小于断言
 */
#define EXPECT_LT(expected, actual) LITE_TEST_OP(expected, actual, < , "<")

/**
 * @def EXPECT_LE
 * @brief 小于等于断言
 */
#define EXPECT_LE(expected, actual) LITE_TEST_OP(expected, actual, <=, "<=")

/**
 * @def EXPECT_GT
 * @brief 大于断言
 */
#define EXPECT_GT(expected, actual) LITE_TEST_OP(expected, actual, > , ">")

/**
 * @def EXPECT_GE
 * @brief 大于等于断言
 */
#define EXPECT_GE(expected, actual) LITE_TEST_OP(expected, actual, >=, ">=")

// ===================================================
//  ASSERT 系列宏（失败后立即终止当前测试）
// ===================================================

/**
 * @brief ASSERT 与 EXPECT 的区别
 * @note  ASSERT 失败后会 return，终止当前测试用例
 *        适用于后续测试依赖当前断言成功的场景（如指针非空检查）
 */

// ---------------------------------------------------
//  通用原语断言（带 return）
// ---------------------------------------------------

/**
 * @brief 通用比较断言原语（带 return）
 * @param expected 期望值
 * @param actual   实际值
 * @param op       比较操作符
 * @param fmt_op   操作符的字符串形式
 */
#define LITE_ASSERT_OP(expected, actual, op, fmt_op) do { \
    __typeof__(expected)   _val_exp = (expected); \
    __typeof__(actual)     _val_act = (actual); \
    LOCAL_ASSERT_TOTAL_ADD; \
    if (!(_val_exp op _val_act)) { \
        LITE_PRINT("[  FAIL    ] %s:%d: Expected ", __FILE__, __LINE__); \
        LITE_FORMAT(_val_exp); \
        LITE_PRINT(" %s ", fmt_op); \
        LITE_FORMAT(_val_act); \
        LITE_PRINT("\n"); \
        LitePort_OnAssertFail(__FILE__, __LINE__, #expected " " fmt_op " " #actual); \
        GLOBAL_FAILED_TESTS_ADD; \
        LOCAL_ASSERT_FAIL_ADD; \
        return; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

// ---------------------------------------------------
//  字符串断言（带 return）
// ---------------------------------------------------

/**
 * @brief 字符串相等断言（带 return）
 * @note  使用 uintptr_t 强转避免编译器"死代码检查"警告
 */
#define LITE_ASSERT_STREQ(expected, actual) do { \
    const char* _sa = (const char*)(uintptr_t)(expected); \
    const char* _sb = (const char*)(uintptr_t)(actual); \
    LOCAL_ASSERT_TOTAL_ADD; \
    int match = (_sa == _sb) || (_sa && _sb && strcmp(_sa, _sb) == 0); \
    if (!match) { \
        LITE_PRINT("[  FAIL    ] %s:%d: Expected string \"%s\", but got \"%s\"\n", \
                   __FILE__, __LINE__, _sa ? _sa : "NULL", _sb ? _sb : "NULL"); \
        LitePort_OnAssertFail(__FILE__, __LINE__, #expected " == " #actual); \
        GLOBAL_FAILED_TESTS_ADD; \
        LOCAL_ASSERT_FAIL_ADD; \
        return; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

/**
 * @brief 字符串不等断言（带 return）
 */
#define LITE_ASSERT_STRNE(expected, actual) do { \
    const char* _sa = (const char*)(uintptr_t)(expected); \
    const char* _sb = (const char*)(uintptr_t)(actual); \
    LOCAL_ASSERT_TOTAL_ADD; \
    int match = (_sa == _sb) || (_sa && _sb && strcmp(_sa, _sb) == 0); \
    if (match) { \
        LITE_PRINT("[  FAIL    ] %s:%d: Expected strings to be different, but both were \"%s\"\n", \
                   __FILE__, __LINE__, _sa ? _sa : "NULL"); \
        LitePort_OnAssertFail(__FILE__, __LINE__, #expected " != " #actual); \
        GLOBAL_FAILED_TESTS_ADD; \
        LOCAL_ASSERT_FAIL_ADD; \
        return; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

// ---------------------------------------------------
//  ASSERT 用户 API（智能路由）
// ---------------------------------------------------

/**
 * @brief 相等断言（支持数值和字符串，失败后终止）
 */
#define ASSERT_EQ(expected, actual) do { \
    if (LITE_IS_STRING_TYPE(expected)) { \
        LITE_ASSERT_STREQ(expected, actual); \
    } else { \
        LITE_ASSERT_OP(expected, actual, ==, "=="); \
    } \
} while(0)

/**
 * @brief 不等断言（支持数值和字符串，失败后终止）
 */
#define ASSERT_NE(expected, actual) do { \
    if (LITE_IS_STRING_TYPE(expected)) { \
        LITE_ASSERT_STRNE(expected, actual); \
    } else { \
        LITE_ASSERT_OP(expected, actual, !=, "!="); \
    } \
} while(0)

/**
 * @brief 条件为真断言（失败后终止）
 */
#define ASSERT_TRUE(condition) do { \
    LOCAL_ASSERT_TOTAL_ADD; \
    if (!(condition)) { \
        LITE_PRINT("[  FAIL    ] %s:%d: Expected condition to be true, but got false\n", \
                   __FILE__, __LINE__); \
        LitePort_OnAssertFail(__FILE__, __LINE__, #condition " is true"); \
        LOCAL_ASSERT_FAIL_ADD; \
        GLOBAL_FAILED_TESTS_ADD; \
        return; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

/**
 * @brief 条件为假断言（失败后终止）
 */
#define ASSERT_FALSE(condition) do { \
    LOCAL_ASSERT_TOTAL_ADD; \
    if (condition) { \
        LITE_PRINT("[  FAIL    ] %s:%d: Expected condition to be false, but got true\n", \
                   __FILE__, __LINE__); \
        LitePort_OnAssertFail(__FILE__, __LINE__, #condition " is false"); \
        LOCAL_ASSERT_FAIL_ADD; \
        GLOBAL_FAILED_TESTS_ADD; \
        return; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

/**
 * @def ASSERT_STREQ
 * @brief 字符串相等断言（失败后终止），用于显示字符串比较，ASSERT_EQ也可以用于字符串但不显示内容
 */
#define ASSERT_STREQ(expected, actual) LITE_ASSERT_STREQ(expected, actual)

/**
 * @def ASSERT_STRNE
 * @brief 字符串不等断言（失败后终止）
 */
#define ASSERT_STRNE(expected, actual) LITE_ASSERT_STRNE(expected, actual)

/**
 * @def ASSERT_LT
 * @brief 小于断言（失败后终止）
 */
#define ASSERT_LT(expected, actual) LITE_ASSERT_OP(expected, actual, < , "<")

/**
 * @def ASSERT_LE
 * @brief 小于等于断言（失败后终止）
 */ 
#define ASSERT_LE(expected, actual) LITE_ASSERT_OP(expected, actual, <=, "<=")

/**
 * @def ASSERT_GT
 * @brief 大于断言（失败后终止）
 */
#define ASSERT_GT(expected, actual) LITE_ASSERT_OP(expected, actual, > , ">")

/**
 * @def ASSERT_GE
 * @brief 大于等于断言（失败后终止）
 */
#define ASSERT_GE(expected, actual) LITE_ASSERT_OP(expected, actual, >=, ">=")

// ---------------------------------------------------
//  指针断言（常用于嵌入式）
// ---------------------------------------------------

/**
 * @brief 断言指针非空（失败后终止）
 */
#define ASSERT_NOT_NULL(ptr) do { \
    LOCAL_ASSERT_TOTAL_ADD; \
    if ((ptr) == NULL) { \
        LITE_PRINT("[  FAIL    ] %s:%d: Expected " #ptr " to be non-NULL\n", \
                   __FILE__, __LINE__); \
        LitePort_OnAssertFail(__FILE__, __LINE__, #ptr " != NULL"); \
        LOCAL_ASSERT_FAIL_ADD; \
        GLOBAL_FAILED_TESTS_ADD; \
        return; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

/**
 * @brief 断言指针为空（失败后终止）
 */
#define ASSERT_NULL(ptr) do { \
    LOCAL_ASSERT_TOTAL_ADD; \
    if ((ptr) != NULL) { \
        LITE_PRINT("[  FAIL    ] %s:%d: Expected " #ptr " to be NULL, but got %p\n", \
                   __FILE__, __LINE__, (void*)(ptr)); \
        LitePort_OnAssertFail(__FILE__, __LINE__, #ptr " == NULL"); \
        LOCAL_ASSERT_FAIL_ADD; \
        GLOBAL_FAILED_TESTS_ADD; \
        return; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

/**
 * @brief 断言指针非空（失败后继续）
 */
#define EXPECT_NOT_NULL(ptr) do { \
    LOCAL_ASSERT_TOTAL_ADD; \
    if ((ptr) == NULL) { \
        LITE_PRINT("[  FAIL    ] %s:%d: Expected " #ptr " to be non-NULL\n", \
                   __FILE__, __LINE__); \
        LitePort_OnAssertFail(__FILE__, __LINE__, #ptr " != NULL"); \
        LOCAL_ASSERT_FAIL_ADD; \
        GLOBAL_FAILED_TESTS_ADD; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

/**
 * @brief 断言指针为空（失败后继续）
 */
#define EXPECT_NULL(ptr) do { \
    LOCAL_ASSERT_TOTAL_ADD; \
    if ((ptr) != NULL) { \
        LITE_PRINT("[  FAIL    ] %s:%d: Expected " #ptr " to be NULL, but got %p\n", \
                   __FILE__, __LINE__, (void*)(ptr)); \
        LitePort_OnAssertFail(__FILE__, __LINE__, #ptr " == NULL"); \
        LOCAL_ASSERT_FAIL_ADD; \
        GLOBAL_FAILED_TESTS_ADD; \
    } else { \
        GLOBAL_PASSED_TESTS_ADD; \
    } \
} while(0)

#endif // LITE_TEST_IO_H

#ifdef __cplusplus
}
#endif
