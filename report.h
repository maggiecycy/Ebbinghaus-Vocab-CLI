#ifndef REPORT_H
#define REPORT_H

/**
 * @brief  生成并显示过去 7 天的学习进度周报
 * @note   该函数将解析日志文件并绘制 ASCII 直方图
 */
void show_weekly_report();

/**
 * @brief  内部辅助：获取指定日期新加单词的数量
 * @param  date_str: 格式为 "YYYY-MM-DD" 的日期字符串
 * @return 对应日期的单词计数
 */
int get_added_count_by_date(const char* date_str);

#endif