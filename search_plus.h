#ifndef SEARCH_PLUS_H
#define SEARCH_PLUS_H

#include "vocab.h"

/**
 * @brief  模糊搜索主界面入口
 */
void show_fuzzy_search_menu();

/**
 * @brief  核心算法：计算两个字符串之间的 Levenshtein 距离
 * @param  s1: 第一个字符串
 * @param  s2: 第二个字符串
 * @return 返回最小编辑步数
 */
int calculate_levenshtein_distance(const char *s1, const char *s2);

/**
 * @brief  执行模糊匹配搜索
 * @param  query: 用户输入的近似拼写
 * @param  threshold: 容错阈值（通常 1-3）
 */
void fuzzy_search_word(const char *query, int threshold);

/**
 * @brief  辅助函数：获取三个整数中的最小值
 */
int min_of_three(int a, int b, int c);

#endif