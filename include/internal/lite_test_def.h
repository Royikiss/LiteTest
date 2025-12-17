// 核心数据结构定义

#ifndef LITE_TEST_DEF_H
#define LITE_TEST_DEF_H

#include "../lite_test_config.h"

// 测试函数的函数指针类型
typedef void (*LiteTestFunc)(void);

// 测试用例节点结构体
typedef struct LiteTestNode {
    const char* suite_name;         // 套件名(如 Math)
    const char* test_name;          // 用例名(如 Add)
    LiteTestFunc body;              // 用户写的测试逻辑函数指针
    struct LiteTestNode* next;      // 链表指针(指向下一个测试用例)
} LiteTestNode;

// 测试运行结果统计
typedef struct {
    int total_tests;
    int failed_tests;
    int passing_tests;

    // 局部统计
    #ifdef LITE_CONFIG_VERBOSE_ENABLE
    int current_assert_total;
    int current_assert_fail;
    #endif
} LiteTestState;

// 声明全局状态(在 .c 中定义)
extern LiteTestState g_litetest_state;

#endif
