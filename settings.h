#ifndef SETTINGS_H
#define SETTINGS_H

/**
 * @struct AppConfig
 * @brief  系统全局配置结构体
 */
typedef struct {
    int daily_goal;         // 每日新词目标
    int theme_id;           // 当前主题 ID (0: Classic, 1: Bold, 2: Minimal)
    int words_added_today;  // 今日已添加单词数 (从日志统计)
} AppConfig;

// 全局配置变量声明
extern AppConfig sys_config;

// 核心函数
void load_config();
void save_config();
void show_settings_menu();
void apply_theme();
void check_goal_on_exit();

#endif