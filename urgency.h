#ifndef URGENCY_H
#define URGENCY_H

/**
 * @brief 计算并显示记忆衰退预警报告
 */
void show_memory_urgency_report();

/**
 * @brief 基于指数衰减公式计算留存率
 * @param last_time 上次复习时间戳
 * @param strength 记忆强度（复习次数）
 * @return 0.0-1.0 之间的留存率
 */
double calculate_retention_rate(long last_time, int strength);

#endif