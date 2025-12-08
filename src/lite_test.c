// 核心逻辑实现 (RUN_ALL_TESTS)

#include "lite_test.h"
#include "internal/lite_test_def.h"
#include "internal/lite_test_io.h"
#include "internal/lite_test_registry.h"
#include "lite_test_config.h"

// ==========================================
// 全局变量定义
// ==========================================

// 链表头指针：存储所有注册的测试用例
// 初始为空 (0/NULL)

static LiteTestNode* g_head = 0;

// 全局状态单例
LiteTestState g_litetest_state = {0};

// ==========================================
// 核心逻辑实现
// ==========================================

// 注册函数：将测试节点插入链表头部 (头插法，O(1) 复杂度)
// 这个函数会在 main 之前被自动调用
void LiteTest_Register(LiteTestNode* test_case) {
    test_case->next = g_head;
    g_head = test_case;
}

int RUN_ALL_TESTS(int argc, char* argv[]) {
    LiteTestNode* current = g_head;

    // 1. 重置统计数据
    g_litetest_state.total_tests = 0;
    g_litetest_state.failed_tests = 0;
    g_litetest_state.passing_tests = 0;

    // 2. 打印开始 Banner
    LITE_PRINT("[==========] Running tests...\n");

    // 3. 遍历链表
    while (current != 0) {
        // 记录当前失败数，用于判断本测试是否通过
        int fails_before = g_litetest_state.failed_tests;

        LITE_PRINT("[ RUN      ] %s.%s\n", current->suite_name, current->test_name);

        // 执行测试主体
        if (current->body) {
            current->body();
        }
        // ----------------

        // 判断结果
        if (g_litetest_state.failed_tests == fails_before) {
            // 失败数没增加，说明通过
            #if LITE_CONFIG_COLOR_ENABLE
            LITE_PRINT("\033[32m[       OK ]\033[0m %s.%s\n", current->suite_name, current->test_name);
            #else
            LITE_PRINT("[       OK ] %s.%s\n", current->suite_name, current->test_name);
            #endif
        } else {
            // 失败数增加了
            #if LITE_CONFIG_COLOR_ENABLE
            LITE_PRINT("\033[31m[  FAILED  ]\033[0m %s.%s\n", current->suite_name, current->test_name);
            #else
            LITE_PRINT("[  FAILED  ] %s.%s\n", current->suite_name, current->test_name);
            #endif
        }

        // 4. 打印结束 Banner
        LITE_PRINT("[==========] %d tests ran.\n", g_litetest_state.total_tests);

        if (g_litetest_state.failed_tests > 0) {
            #if LITE_CONFIG_COLOR_ENABLE
            LITE_PRINT("\033[31m[  FAILED  ]\033[0m %d tests.\n", g_litetest_state.failed_tests);
            #else
            LITE_PRINT("[  FAILED  ] %d tests.\n", g_litetest_state.failed_tests);
            #endif
            return 1; // 返回非零表示有错误
        } else {
            #if LITE_CONFIG_COLOR_ENABLE
            LITE_PRINT("\033[32m[  PASSED  ]\033[0m All tests.\n");
            #else
            LITE_PRINT("[  PASSED  ] All tests.\n");
            #endif
            return 0;
        }
    }
    return 0;
}

// ==========================================
// 打印辅助函数实现
// ==========================================

void LiteTest_PrintInt(int val) {
    LITE_PRINT("%d", val);
}

void LiteTest_PrintUnknown(const void* val) {
    // 无法识别类型时，打印地址
    LITE_PRINT("UnknownType(@%p)", val);
}
