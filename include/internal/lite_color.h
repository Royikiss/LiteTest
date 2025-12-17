/**
 * @file lite_color.h
 * @brief ANSI 终端颜色和样式宏定义
 * 
 * @note 嵌入式串口终端可能不支持 ANSI 转义码
 *       可通过 LITE_CONFIG_COLOR_ENABLE 开关控制
 */

#ifndef LITE_COLOR_H
#define LITE_COLOR_H

// ===================================================
//  基础颜色宏
// ===================================================

/** @brief 普通颜色 */
#define COLOR(a, b) "\e[0;" #b "m" a "\e[0m"

/** @brief 亮色（加粗） */
#define L_COLOR(a, b) "\e[1;" #b "m" a "\e[0m"

// ===================================================
//  标准颜色
// ===================================================

#define BLACK(a)    COLOR(a, 30)      /**< 黑色 */
#define L_BLACK(a)  L_COLOR(a, 30)    /**< 亮黑色（灰色） */
#define RED(a)      COLOR(a, 31)      /**< 红色 */
#define L_RED(a)    L_COLOR(a, 31)    /**< 亮红色 */
#define GREEN(a)    COLOR(a, 32)      /**< 绿色 */
#define L_GREEN(a)  L_COLOR(a, 32)    /**< 亮绿色 */
#define BROWN(a)    COLOR(a, 33)      /**< 棕色 */
#define L_BROWN(a)  L_COLOR(a, 33)    /**< 亮棕色 */
#define YELLOW(a)   COLOR(a, 33)      /**< 黄色 */
#define L_YELLOW(a) L_COLOR(a, 33)    /**< 亮黄色 */
#define BLUE(a)     COLOR(a, 34)      /**< 蓝色 */
#define L_BLUE(a)   L_COLOR(a, 34)    /**< 亮蓝色 */
#define PINK(a)     COLOR(a, 35)      /**< 粉色 */
#define L_PINK(a)   L_COLOR(a, 35)    /**< 亮粉色 */
#define CYAN(a)     COLOR(a, 36)      /**< 青色 */
#define L_CYAN(a)   L_COLOR(a, 36)    /**< 亮青色 */
#define GRAY(a)     COLOR(a, 37)      /**< 灰色 */
#define L_GRAY(a)   L_COLOR(a, 37)    /**< 亮灰色 */
#define WHITE(a)    L_COLOR(a, 37)    /**< 白色 */

// ===================================================
//  文本样式
// ===================================================

#define BOLD(a)      "\e[1m" a "\e[0m"   /**< 粗体 */
#define UNDERLINE(a) "\e[4m" a "\e[0m"   /**< 下划线 */
#define BLINK(a)     "\e[5m" a "\e[0m"   /**< 闪烁 */
#define REVERSE(a)   "\e[7m" a "\e[0m"   /**< 反色 */
#define HIDE(a)      "\e[8m" a "\e[0m"   /**< 隐藏 */

// ===================================================
//  控制命令
// ===================================================

#define CLEAR   "\e[2J"     /**< 清除屏幕 */
#define CLRLINE "\r\e[K"    /**< 清除当前行 */

#endif // LITE_COLOR_H