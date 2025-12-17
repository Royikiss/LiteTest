/**
 * @file lite_test.h
 * @brief LiteTest 框架入口头文件
 * 
 * 用户只需要 include 这个文件即可使用全部功能
 */

#ifndef LITE_TEST_H
#define LITE_TEST_H

#ifdef __cplusplus
extern "C" {
#endif

// ===================================================
//  头文件包含
// ===================================================

#include "lite_test_config.h"
#include "internal/lite_test_def.h"
#include "internal/lite_test_registry.h"
#include "internal/lite_test_io.h"

// ===================================================
//  公共 API
// ===================================================

/**
 * @brief 运行所有已注册的测试用例
 * @return 0 表示全部通过，非零表示有失败
 */
int RUN_ALL_TESTS(void);

#ifdef __cplusplus
}
#endif

#endif // LITE_TEST_H
