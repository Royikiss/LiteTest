#ifndef LITE_TEST_REGISTRY_H
#define LITE_TEST_REGISTRY_H

#include "lite_test_def.h"

// 这是一个内部函数，负责把节点挂到全局链表上 (将在 src/lite_test.c 中实现)
void LiteTest_Register(LiteTestNode* test_case);

// ===================================================
//  TEST 宏实现
// ===================================================
/* 1. 前置声明用户写的测试函数主体 */
/* 2. 静态分配测试节点 (Zero Heap 核心) */
/* 编译时就确定了内存位置，无需 malloc */
/* 3. 自动注册函数 (利用 GCC 扩展在 main 之前运行) */
/* 4. 用户函数的具体实现开始，用户的代码会接在后面 */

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

#endif
