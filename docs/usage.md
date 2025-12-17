# 使用指南

## 概览
这是 LiteTest 的详细使用说明，包含编写测试、运行、配置与移植要点。

## 编写测试

- 包含头文件：
```c
#include "lite_test.h"
```
- 定义测试套件和用例：
```c
TEST(Math, Add) {
    EXPECT_EQ(add(2, 3), 5);
}
```
- `TEST(Suite, Name)` 宏会：
  - 声明测试函数体
  - 静态分配 `LiteTestNode` 节点
  - 使用 `__attribute__((constructor))` 在 `main` 前自动注册

## 断言类型与示例

- EXPECT 系列（失败后继续执行）：
  - EXPECT_EQ(a, b)
  - EXPECT_NE(a, b)
  - EXPECT_GT / EXPECT_LT / EXPECT_GE / EXPECT_LE
  - EXPECT_STREQ / EXPECT_STRNE（用于字符串，显示对比）
  - EXPECT_TRUE(condition) / EXPECT_FALSE(condition)

- ASSERT 系列（失败后立即 return，终止当前测试）：
  - ASSERT_EQ / ASSERT_NE / ASSERT_GT... / ASSERT_STREQ...
  - ASSERT_NOT_NULL(ptr) / ASSERT_NULL(ptr)

示例：
```c
TEST(Example, AssertVsExpect) {
    EXPECT_EQ(1, 2); // 失败，但继续执行后续断言
    ASSERT_EQ(3, 4); // 失败，立即终止本用例
    EXPECT_EQ(5, 5); // 不会执行
}
```

## 运行测试

- 本仓库提供 `run.sh`：
```sh
./run.sh
```
- 或手动编译：
```sh
gcc -I./include src/lite_test.c src/lite_test_port.c examples/main.c -o my_test
./my_test
```
- 返回值：`RUN_ALL_TESTS()` 返回 `0` 表示全部通过，非零表示有失败。

## 配置（`include/lite_test_config.h`）
- `LITE_CONFIG_COLOR_ENABLE` (0/1)：启用 ANSI 颜色输出
- `LITE_CONFIG_VERBOSE_ENABLE` (0/1)：启用详细模式（显示每个测试的断言统计）
- `LITE_CONFIG_TIMING_ENABLE` (0/1)：启用耗时统计（需要 `LitePort_GetTickMs()` 的实现）

## 移植（嵌入式）
- 用户必须提供实现 `LitePort_Printf`，推荐实现示例如下：
```c
void LitePort_Printf(const char* fmt, ...) {
    char buf[256];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    // 发送 buf 到串口
}
```
- 可选实现：`LitePort_Init`、`LitePort_Finalize`、`LitePort_OnAssertFail`、`LitePort_GetTickMs`
- 模板文件：`template/src/lite_test_port_template.c`

## 常见问题（FAQ）
Q: 我如何在嵌入式上显示颜色？
A: 需要终端支持 ANSI 颜色，并将 `LITE_CONFIG_COLOR_ENABLE` 设为 `1`。

Q: 如何在运行时选择启用/禁用详细模式？
A: 当前为编译期宏，修改 `include/lite_test_config.h` 并重新编译。

---

更多示例请参考 `examples/main.c`。欢迎提出改进建议或补充示例。