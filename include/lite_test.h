// 【入口】用户只需要 include 这个

#ifndef LITE_TEST_H
#define LITE_TEST_H

#ifdef __cplusplus
extern "C" {
#endif

// 1. 包含配置
#include "lite_test_config.h"

// 2. 包含内部模块
#include "internal/lite_test_def.h"
#include "internal/lite_test_registry.h"
#include "internal/lite_test_io.h"

// 3. 声明运行器入口 (将在 src/lite_test.c 实现)
int RUN_ALL_TESTS(int argc, char* argv[]);

#ifdef __cplusplus
}
#endif

#endif // LITE_TEST_H
