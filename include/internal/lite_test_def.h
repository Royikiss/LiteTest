/**
 * @file lite_test_def.h
 * @brief 核心数据结构定义
 */

#ifndef LITE_TEST_DEF_H
#define LITE_TEST_DEF_H

#include "../lite_test_config.h"

// ===================================================
//  类型定义
// ===================================================

/** @brief 测试函数的函数指针类型 */
typedef void (*LiteTestFunc)(void);

/**
 * @brief 测试用例节点结构体
 * @note  使用链表组织所有测试用例
 */
typedef struct LiteTestNode {
    const char* suite_name;         /**< 套件名 (如 "Math") */
    const char* test_name;          /**< 用例名 (如 "Add") */
    LiteTestFunc body;              /**< 测试逻辑函数指针 */
    struct LiteTestNode* next;      /**< 链表指针 */
} LiteTestNode;

/**
 * @brief 测试运行结果统计
 */
typedef struct {
    int total_tests;                /**< 总测试数 */
    int failed_tests;               /**< 失败测试数 */
    int passing_tests;              /**< 通过测试数 */

    #ifdef LITE_CONFIG_VERBOSE_ENABLE
    int current_assert_total;       /**< 当前用例断言总数 */
    int current_assert_fail;        /**< 当前用例断言失败数 */
    #endif
} LiteTestState;

// ===================================================
//  全局变量声明
// ===================================================

/** @brief 全局测试状态（在 lite_test.c 中定义） */
extern LiteTestState g_litetest_state;

#endif // LITE_TEST_DEF_H
