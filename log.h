#ifndef LOG_H
#define LOG_H

// 日志级别定义
#define LOG_INFO  "INFO"
#define LOG_WARN  "WARN"
#define LOG_ERROR "ERROR"

/**
 * @brief 核心日志写入函数
 * @param level 日志等级 (INFO/WARN/ERROR)
 * @param action 描述发生的动作
 */
void write_log(const char* level, const char* action);

/**
 * @brief 在终端显示最近的 10 条操作记录
 */
void show_action_logs();

#endif