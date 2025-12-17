/**
 * @file lite_test_registry.h
 * @brief 测试用例注册机制
 */

#ifndef LITE_TEST_REGISTRY_H
#define LITE_TEST_REGISTRY_H

#include "lite_test_def.h"

// ===================================================
//  内部函数声明
// ===================================================

/**
 * @brief 注册测试用例到全局链表
 * @param test_case 测试用例节点指针
 * @note  此函数在 lite_test.c 中实现
 */
void LiteTest_Register(LiteTestNode* test_case);

// ===================================================
//  TEST 宏定义
// ===================================================

/**
 * @brief 定义一个测试用例
 * @param SuiteName 测试套件名称
 * @param TestName  测试用例名称
 * 
 * 实现原理：
 * 1. 前置声明用户的测试函数主体
 * 2. 静态分配测试节点（Zero Heap 核心，无需 malloc）
 * 3. 利用 __attribute__((constructor)) 在 main 之前自动注册
 * 4. 用户代码接在宏展开之后
 * 
 * 使用示例：
 *   TEST(MathSuite, AddTest) {
 *       EXPECT_EQ(1 + 1, 2);
 *   }
 */
#define TEST(SuiteName, TestName) \
static void TestBody_##SuiteName##_##TestName(void); \
static LiteTestNode TestNode_##SuiteName##_##TestName = { \
    .suite_name = #SuiteName, \
    .test_name  = #TestName, \
    .body       = TestBody_##SuiteName##_##TestName, \
    .next       = 0 \
}; \
__attribute__((constructor)) \
static void Register_##SuiteName##_##TestName(void) { \
    LiteTest_Register(&TestNode_##SuiteName##_##TestName); \
} \
static void TestBody_##SuiteName##_##TestName(void)

#endif // LITE_TEST_REGISTRY_H
