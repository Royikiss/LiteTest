// 核心逻辑实现 (RUN_ALL_TESTS)

#include "lite_test.h"
#include "internal/lite_test_def.h"
#include "internal/lite_test_io.h"
#include "internal/lite_test_registry.h"
#include "internal/lite_color.h"
#include "lite_test_config.h"
#include "lite_test_port.h"

// ==========================================
// 全局变量定义
// ==========================================
static LiteTestNode* g_head = 0;
static LiteTestNode* g_tail = 0;

// 全局状态单例
LiteTestState g_litetest_state = {0};

// ==========================================
// 核心逻辑实现
// ==========================================

// 注册函数：尾插法(Append)
// 这个函数会在 main 之前被自动调用
void LiteTest_Register(LiteTestNode* test_case) {
    // 确保新节点的 next 是空的（虽然静态初始化已经做了，但为了安全）
    test_case->next = 0;

    if (g_head == 0) {
        g_head = test_case;
        g_tail = test_case;
    } else {
        g_tail->next = test_case;
        g_tail = test_case;
    }
}

int RUN_ALL_TESTS(void) {
    LiteTestNode* current = g_head;

    // 0. 调用移植层初始化钩子
    LitePort_Init();

    // 1. 重置统计数据
    g_litetest_state.total_tests = 0;
    g_litetest_state.failed_tests = 0;
    g_litetest_state.passing_tests = 0;

    #if LITE_CONFIG_TIMING_ENABLE
    uint32_t start_time = LitePort_GetTickMs();
    #endif

    // 2. 打印开始 Banner
    #if !LITE_CONFIG_COLOR_ENABLE
        LITE_PRINT("[==========] Running tests...\n");
    #else
        LITE_PRINT(GREEN("[==========]")" Running tests...\n");
    #endif

    // 3. 遍历链表
    while (current != 0) {

        #if LITE_CONFIG_VERBOSE_ENABLE 
        g_litetest_state.current_assert_total = 0;
        g_litetest_state.current_assert_fail = 0;
        #endif

        // 记录全局失败数快照，用于判断本 Case 是否由红变绿
        int fails_before = g_litetest_state.failed_tests;

        // 打印运行中的 Banner
        #if LITE_CONFIG_COLOR_ENABLE
            LITE_PRINT(BLUE("[ RUN      ]")" %s.%s\n", current->suite_name, current->test_name);
        #else
            LITE_PRINT("[ RUN      ] %s.%s\n", current->suite_name, current->test_name);
        #endif

        // 执行测试主体
        if (current->body) {
            current->body();
        }
        // ----------------

        // 判断结果
        if (g_litetest_state.failed_tests == fails_before) {
            // 失败数没增加，说明通过
            #if LITE_CONFIG_COLOR_ENABLE
                LITE_PRINT(GREEN("[       OK ]")" %s.%s\n", current->suite_name, current->test_name);
            #else
                LITE_PRINT("[       OK ] %s.%s\n", current->suite_name, current->test_name);
            #endif
        } else {
            // 失败数增加了
            #if LITE_CONFIG_COLOR_ENABLE
                LITE_PRINT(RED("[  FAILED  ]")" %s.%s\n", current->suite_name, current->test_name);
            #else
                LITE_PRINT("[  FAILED  ] %s.%s\n", current->suite_name, current->test_name);
            #endif
        }

        #if LITE_CONFIG_VERBOSE_ENABLE
            if(g_litetest_state.current_assert_fail == 0) {
                #if LITE_CONFIG_COLOR_ENABLE
                    LITE_PRINT(GREEN("[    100%%  ]")" All %d assertions passed.\n", g_litetest_state.current_assert_total);
                #else
                    LITE_PRINT("[    100%%  ] All %d assertions passed.\n", g_litetest_state.current_assert_total);
                #endif
            } else {
                #if LITE_CONFIG_COLOR_ENABLE
                    LITE_PRINT(RED("[  %05.2f%%  ]")" total : %d, failed : %d\n",
                        (g_litetest_state.current_assert_total - g_litetest_state.current_assert_fail) * 100.0 / g_litetest_state.current_assert_total,
                        g_litetest_state.current_assert_total,
                        g_litetest_state.current_assert_fail);
                #else
                    LITE_PRINT("[  %05.2f%%  ] total : %d, failed : %d\n",
                        (g_litetest_state.current_assert_total - g_litetest_state.current_assert_fail) * 100.0 / g_litetest_state.current_assert_total,
                        g_litetest_state.current_assert_total,
                        g_litetest_state.current_assert_fail);
                #endif
            }
        #endif

        GLOABL_TOTAL_ADD;
        current = current->next;
    }

    // 4. 打印结束 Banner
    #if LITE_CONFIG_TIMING_ENABLE
    uint32_t elapsed = LitePort_GetTickMs() - start_time;
    LITE_PRINT("[==========] %d tests ran. (%u ms)\n", g_litetest_state.total_tests, elapsed);
    #else
    LITE_PRINT("[==========] %d tests ran.\n", g_litetest_state.total_tests);
    #endif

    int result;
    if (g_litetest_state.failed_tests > 0) {
        #if LITE_CONFIG_COLOR_ENABLE
        LITE_PRINT(RED("[  FAILED  ]")" %d tests.\n", g_litetest_state.failed_tests);
        #else
        LITE_PRINT("[  FAILED  ] %d tests.\n", g_litetest_state.failed_tests);
        #endif
        result = 1; // 返回非零表示有错误
    } else {
        #if LITE_CONFIG_COLOR_ENABLE
        LITE_PRINT(GREEN("[  PASSED  ]")" All tests.\n");
        #else
        LITE_PRINT("[  PASSED  ] All tests.\n");
        #endif
        result = 0;
    }

    // 5. 调用移植层结束钩子
    LitePort_Finalize(g_litetest_state.total_tests - g_litetest_state.failed_tests, 
                      g_litetest_state.failed_tests);

    return result;
}

// ==========================================
// 打印辅助函数实现
// ==========================================

void LiteTest_PrintInt(int val) {
    LITE_PRINT("%d", val);
}

void LiteTest_PrintFloat(double val) {
    // 注意：部分嵌入式编译器需要在 Linker 选项开启 float printf 支持
    // 否则 %f 可能会打印不出来。PC 端没问题。
    LITE_PRINT("%.4f", val);
}

void LiteTest_PrintString(const char* str) {
    if (str) {
        LITE_PRINT("\"%s\"", str);
    } else {
        LITE_PRINT("(NULL)");
    }
}

void LiteTest_PrintUnknown(const void* val) {
    // 无法识别类型时，打印地址
    LITE_PRINT("UnknownType(@%p)", val);
}
