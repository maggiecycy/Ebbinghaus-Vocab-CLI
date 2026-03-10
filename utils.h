#ifndef UTILS_H
#define UTILS_H

#include <time.h>

// 时间相关
long get_current_time();
int days_between(long t1, long t2);

// 随机数
int random_int(int min, int max);

// 输入工具
void input_string(char *str, int size);
int input_int();

// 界面工具
void clear_screen();
void pause_system();

// 颜文字大屏 UI 提示模块=
void show_error_kaomoji(const char *message);    // 严重错误/乱敲键盘
void show_success_kaomoji(const char *message);  // 添加成功/保存成功
void show_sad_kaomoji(const char *message);      // 拼写错误 (错题本)
void show_happy_kaomoji(const char *message);    // 拼写正确 (Bingo)

#endif