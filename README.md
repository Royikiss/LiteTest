# LiteTest

轻量级 C 单元测试框架。

**特性**
- 支持在嵌入式与 PC 平台运行（通过移植层实现）🔧
- 零堆内存注册（使用静态 `LiteTestNode` 和 constructor 注册）✅
- 丰富断言：`EXPECT_*`（失败继续）、`ASSERT_*`（失败终止）
- 字符串比较专用断言：`EXPECT_STREQ` / `ASSERT_STREQ` 等
- 可选颜色输出、详细模式与耗时统计

---

## 快速开始 🚀

1. 克隆代码并进入仓库：

```sh
git clone <repo> LiteTest
cd LiteTest
```

2. 使用默认 PC 实现（已包含 `src/lite_test_port.c`）编译并运行示例：

```sh
./run.sh
```

`run.sh` 会编译 `examples/main.c` 并运行生成的 `my_test` 可执行文件。

---

## 使用说明 ✍️

- 在测试文件中包含头文件：

```c
#include "lite_test.h"
```

- 定义测试用例：

```c
TEST(SuiteName, TestName) {
    EXPECT_EQ(1 + 1, 2);
    ASSERT_NOT_NULL(ptr);
}
```

- 断言一览：
  - EXPECT_EQ / EXPECT_NE / EXPECT_GT / EXPECT_LT / EXPECT_GE / EXPECT_LE
  - EXPECT_STREQ / EXPECT_STRNE（字符串对比）
  - EXPECT_TRUE / EXPECT_FALSE
  - ASSERT_EQ / ASSERT_*（失败后会 return，终止当前测试）
  - ASSERT_NOT_NULL / ASSERT_NULL / EXPECT_NOT_NULL / EXPECT_NULL

- 入口：在 `main()` 中调用：

```c
int main(void) {
    return RUN_ALL_TESTS();
}
```

---

## 配置与移植 🔧

- 配置文件：`include/lite_test_config.h`
  - `LITE_CONFIG_COLOR_ENABLE`：启用/禁用颜色输出
  - `LITE_CONFIG_VERBOSE_ENABLE`：启用详细模式（显示每个测试的断言统计）
  - `LITE_CONFIG_TIMING_ENABLE`：启用耗时统计（需要 `LitePort_GetTickMs()`）

- 移植层接口：`include/lite_test_port.h`，用户需要实现：
  - `void LitePort_Printf(const char* fmt, ...);` （必须）
  - 可选 `LitePort_Init`、`LitePort_Finalize`、`LitePort_OnAssertFail`、`LitePort_GetTickMs`

- 嵌入式移植建议：复制 `template/src/lite_test_port_template.c` 并实现接口，将其加入工程并移除 `src/lite_test_port.c` 的链接。

---

## 示例

请查看 `examples/main.c`，示例展示了：
- 各类断言用法
- `ASSERT_` 与 `EXPECT_` 的差别
- 故意失败的用例用于演示失败输出

---

## 贡献与许可

欢迎 Issues 和 PR 提交（建议先开 Issue 讨论）。

当前仓库没有包含 LICENSE 文件；建议添加合适的开源许可（例如 MIT）。

---

如果你希望我把文档调整为英文版本或添加 CI、示例改进、或自动生成 API 参考，请告诉我。