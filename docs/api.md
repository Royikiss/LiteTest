# API 参考

本文档列出 LiteTest 暴露给用户的主要宏与函数。

## 入口函数
- `int RUN_ALL_TESTS(void);`
  - 运行所有已注册的测试用例，返回 `0` 表示全部通过，非零表示有失败。

## 测试注册
- `TEST(SuiteName, TestName)`
  - 定义并注册一个测试用例。使用示例如下：
  ```c
  TEST(Math, Add) {
      EXPECT_EQ(add(2, 3), 5);
  }
  ```

## 断言（EXPECT 系列）
- `EXPECT_EQ(expected, actual)`：相等（对字符串会调用专用字符串比较）
- `EXPECT_NE(expected, actual)`：不等
- `EXPECT_LT / EXPECT_LE / EXPECT_GT / EXPECT_GE`：大小比较
- `EXPECT_STREQ(expected, actual)`：字符串相等（显示字符串内容）
- `EXPECT_STRNE(expected, actual)`：字符串不等
- `EXPECT_TRUE(condition)` / `EXPECT_FALSE(condition)`：布尔断言

EXPECT 在失败时会记录失败但继续执行当前测试用例。

## 断言（ASSERT 系列）
- `ASSERT_EQ` / `ASSERT_NE` / `ASSERT_LT` / `ASSERT_GT` / ...
- `ASSERT_STREQ` / `ASSERT_STRNE`：字符串断言
- `ASSERT_NOT_NULL(ptr)` / `ASSERT_NULL(ptr)`：指针检查

ASSERT 在失败时会立即返回（终止当前测试用例）。

## 配置宏
- `LITE_CONFIG_COLOR_ENABLE`：启用颜色输出（0/1）
- `LITE_CONFIG_VERBOSE_ENABLE`：启用详细模式（0/1）
- `LITE_CONFIG_TIMING_ENABLE`：启用耗时统计（0/1）

## 移植层接口（`include/lite_test_port.h`）
用户需要在其平台实现以下函数：
- `void LitePort_Printf(const char* fmt, ...);` （必须）
- `void LitePort_Init(void);` （可选）
- `void LitePort_Finalize(int passed, int failed);` （可选）
- `void LitePort_OnAssertFail(const char* file, int line, const char* expr);` （可选）
- `uint32_t LitePort_GetTickMs(void);` （可选，用于耗时统计）

## 内部数据结构
- `typedef void (*LiteTestFunc)(void);`
- `typedef struct LiteTestNode { const char* suite_name; const char* test_name; LiteTestFunc body; struct LiteTestNode* next; } LiteTestNode;`
- `typedef struct { int total_tests; int failed_tests; int passing_tests; ... } LiteTestState;`

---

若需更详细示例或希望我把本页面按 HTML/API 网站格式导出，请告诉我。