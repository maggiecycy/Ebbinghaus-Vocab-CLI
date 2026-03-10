#ifndef GAME_H
#define GAME_H

/**
 * @brief 开启限时拼写挑战赛
 */
void start_time_attack();

/**
 * @brief 内部逻辑：根据连击数计算得分
 */
int calculate_score(int base_points, int combo);

/**
 * @brief 显示挑战赛成就勋章
 */
void show_game_achievement(int score, int correct_count);

#endif