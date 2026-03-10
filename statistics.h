#ifndef STATISTICS_H
#define STATISTICS_H

// ==========================================
// 全局基础数据统计
// ==========================================
int get_total_reviews();
int get_total_correct();
int get_total_wrong();
double get_correct_rate();

// ==========================================
// 多语种专属数据挖掘 (按语言维度细分)
// ==========================================
int get_lang_word_count(const char* lang);
int get_lang_total_reviews(const char* lang);
int get_lang_total_correct(const char* lang);
int get_lang_total_wrong(const char* lang);
double get_lang_accuracy(const char* lang);

// ==========================================
// ASCII 可视化报表绘制模块
// ==========================================
void draw_horizontal_bar(const char* label, int value, int max_value, int max_bar_len);
void show_word_count_chart();
void show_accuracy_chart();
void print_language_panel(const char* lang_code, const char* lang_name);

// ==========================================
// 统计入口函数
// ==========================================
void show_statistics();

#endif