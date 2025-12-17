/**
 * @file lite_test_port_template.c
 * @brief 嵌入式移植模板
 * 
 * 使用方法：
 * 1. 复制此文件到你的项目中（如 Src/lite_test_port_impl.c）
 * 2. 根据你的硬件平台实现以下函数
 * 3. 编译时链接此文件，不要链接原始的 lite_test_port.c
 */

#include "lite_test_port.h"

// TODO: 包含你的硬件头文件
// #include "stm32f4xx_hal.h"  // STM32 HAL
// #include "driver/uart.h"    // ESP-IDF
// #include "fsl_debug_console.h" // NXP

// TODO: 声明你的串口句柄
// extern UART_HandleTypeDef huart1;

// ===================================================
//  必须实现
// ===================================================

void LitePort_Printf(const char* fmt, ...) {
    // ---- STM32 HAL 示例 ----
    // char buf[256];
    // va_list args;
    // va_start(args, fmt);
    // int len = vsnprintf(buf, sizeof(buf), fmt, args);
    // va_end(args);
    // HAL_UART_Transmit(&huart1, (uint8_t*)buf, len, HAL_MAX_DELAY);

    // ---- ESP-IDF 示例 ----
    // va_list args;
    // va_start(args, fmt);
    // vprintf(fmt, args);  // ESP-IDF 的 printf 已重定向到 UART
    // va_end(args);

    // ---- NXP SDK 示例 ----
    // va_list args;
    // va_start(args, fmt);
    // DbgConsole_Vprintf(fmt, args);
    // va_end(args);

    (void)fmt;  // TODO: 删除此行并实现上述代码
}

// ===================================================
//  可选实现（不实现则使用默认弱定义）
// ===================================================

void LitePort_Init(void) {
    // 串口初始化（如果在 main 中已初始化则留空）
    // MX_USART1_UART_Init();
    
    // LED 初始化
    // HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
}

void LitePort_Finalize(int passed, int failed) {
    // 根据测试结果控制 LED
    // if (failed == 0) {
    //     HAL_GPIO_WritePin(LED_GREEN_Port, LED_GREEN_Pin, GPIO_PIN_SET);
    // } else {
    //     HAL_GPIO_WritePin(LED_RED_Port, LED_RED_Pin, GPIO_PIN_SET);
    // }
    
    // 或者进入死循环等待观察
    // while (1) { __WFI(); }
    
    (void)passed;
    (void)failed;
}

void LitePort_OnAssertFail(const char* file, int line, const char* expr) {
    // 触发调试断点
    // __BKPT(0);
    
    // 或者蜂鸣器报警
    // HAL_GPIO_WritePin(BUZZER_Port, BUZZER_Pin, GPIO_PIN_SET);
    
    (void)file;
    (void)line;
    (void)expr;
}

uint32_t LitePort_GetTickMs(void) {
    // STM32 HAL
    // return HAL_GetTick();
    
    // ESP-IDF
    // return (uint32_t)(esp_timer_get_time() / 1000);
    
    // FreeRTOS
    // return xTaskGetTickCount() * portTICK_PERIOD_MS;
    
    return 0;  // TODO: 实现计时功能
}