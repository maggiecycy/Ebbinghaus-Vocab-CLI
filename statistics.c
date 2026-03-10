#include <stdio.h>
#include <string.h>
#include "statistics.h"
#include "vocab.h"
#include "utils.h"

// ============================================================================
// 第一部分：全局基础数据统计 (遍历整个链表)
// ============================================================================

int get_total_reviews() {
    int total = 0;
    WordNode *current = head;
    while (current != NULL) {
        total += current->review_count;
        current = current->next;
    }
    return total;
}

int get_total_correct() {
    int total = 0;
    WordNode *current = head;
    while (current != NULL) {
        total += current->correct_count;
        current = current->next;
    }
    return total;
}

int get_total_wrong() {
    int total = 0;
    WordNode *current = head;
    while (current != NULL) {
        total += current->wrong_count;
        current = current->next;
    }
    return total;
}

double get_correct_rate() {
    int correct = get_total_correct();
    int wrong = get_total_wrong();
    if (correct + wrong == 0) return 0.0;
    return (double)correct / (correct + wrong) * 100.0;
}

// ============================================================================
// 第二部分：多语种专属数据挖掘 (按语言标签进行条件遍历)
// ============================================================================

/**
 * @brief 获取指定语种的单词总数
 */
int get_lang_word_count(const char* lang) {
    int count = 0;
    WordNode *current = head;
    while (current != NULL) {
        if (strcmp(current->language, lang) == 0) {
            count++;
        }
        current = current->next;
    }
    return count;
}

/**
 * @brief 获取指定语种的总复习次数
 */
int get_lang_total_reviews(const char* lang) {
    int total = 0;
    WordNode *current = head;
    while (current != NULL) {
        if (strcmp(current->language, lang) == 0) {
            total += current->review_count;
        }
        current = current->next;
    }
    return total;
}

int get_lang_total_correct(const char* lang) {
    int total = 0;
    WordNode *current = head;
    while (current != NULL) {
        if (strcmp(current->language, lang) == 0) {
            total += current->correct_count;
        }
        current = current->next;
    }
    return total;
}

int get_lang_total_wrong(const char* lang) {
    int total = 0;
    WordNode *current = head;
    while (current != NULL) {
        if (strcmp(current->language, lang) == 0) {
            total += current->wrong_count;
        }
        current = current->next;
    }
    return total;
}

/**
 * @brief 获取指定语种的正确率
 */
double get_lang_accuracy(const char* lang) {
    int correct = get_lang_total_correct(lang);
    int wrong = get_lang_total_wrong(lang);
    if (correct + wrong == 0) return 0.0;
    return (double)correct / (correct + wrong) * 100.0;
}

// ============================================================================
// 第三部分：ASCII 可视化报表引擎
// ============================================================================

/**
 * @brief 动态计算并打印 ASCII 柱状图
 */
void draw_horizontal_bar(const char* label, int value, int max_value, int max_bar_len) {
    printf("   %-6s | ", label);
    
    // 防御性处理：除数不能为0
    int filled_len = 0;
    if (max_value > 0) {
        filled_len = (int)((double)value / max_value * max_bar_len);
    }

    // 打印实心柱子 (使用传统的 ASCII 块字符 #)
    for (int i = 0; i < filled_len; i++) {
        printf("#");
    }
    // 打印空心补位
    for (int i = filled_len; i < max_bar_len; i++) {
        printf("-");
    }
    
    // 在柱状图末尾显示具体数值
    printf(" [%d]\n", value);
}

/**
 * @brief 生成词汇量分布柱状图
 */
void show_word_count_chart() {
    int fr_cnt = get_lang_word_count("FR");
    int it_cnt = get_lang_word_count("IT");
    int de_cnt = get_lang_word_count("DE");
    int en_cnt = get_lang_word_count("EN");

    // 找出最大值作为比例尺的基准
    int max = fr_cnt;
    if (it_cnt > max) max = it_cnt;
    if (de_cnt > max) max = de_cnt;
    if (en_cnt > max) max = en_cnt;
    if (max == 0) max = 1; // 防止后续除以0

    printf("\n   [ ASCII CHART: Vocabulary Size Distribution ]\n");
    printf("   -------------------------------------------------\n");
    draw_horizontal_bar("French", fr_cnt, max, 30);
    draw_horizontal_bar("Italian", it_cnt, max, 30);
    draw_horizontal_bar("German", de_cnt, max, 30);
    draw_horizontal_bar("English", en_cnt, max, 30);
    printf("   -------------------------------------------------\n");
}

/**
 * @brief 生成各语种正确率对比图 (基准为 100%)
 */
void show_accuracy_chart() {
    printf("\n   [ ASCII CHART: Accuracy Rate Comparison ]\n");
    printf("   -------------------------------------------------\n");
    // 直接以 100 作为最大比例尺
    draw_horizontal_bar("French", (int)get_lang_accuracy("FR"), 100, 30);
    draw_horizontal_bar("Italian", (int)get_lang_accuracy("IT"), 100, 30);
    draw_horizontal_bar("German", (int)get_lang_accuracy("DE"), 100, 30);
    draw_horizontal_bar("English", (int)get_lang_accuracy("EN"), 100, 30);
    printf("   -------------------------------------------------\n");
}

/**
 * @brief 打印专属的单语种详细分析面板
 */
void print_language_panel(const char* lang_code, const char* lang_name) {
    int w_cnt = get_lang_word_count(lang_code);
    int revs = get_lang_total_reviews(lang_code);
    double acc = get_lang_accuracy(lang_code);
    
    printf("   +-----------------------------------------------+\n");
    printf("   | %-45s |\n", lang_name);
    printf("   +-----------------------------------------------+\n");
    printf("   | Words Recorded  : %-27d |\n", w_cnt);
    printf("   | Total Reviews   : %-27d |\n", revs);
    printf("   | Accuracy Rate   : %-26.2f%% |\n", acc);
    printf("   +-----------------------------------------------+\n");
}

// ============================================================================
// 第四部分：总入口函数
// ============================================================================

/**
 * @brief 综合数据大屏显示
 */
void show_statistics() {
    clear_screen();
    
    printf("\n");
    printf("   =================================================\n");
    printf("   ||          GLOBAL LEARNING STATISTICS         ||\n");
    printf("   =================================================\n");
    printf("   | Total Words In Database : %-19d |\n", word_count);
    printf("   | Total Practice Sessions : %-19d |\n", get_total_reviews());
    printf("   | Overall Accuracy Rate   : %-18.2f%% |\n", get_correct_rate());
    printf("   =================================================\n\n");

    // 绘制图形图表
    show_word_count_chart();
    show_accuracy_chart();
    
    printf("\n   [ Detailed Analysis by Language ]\n");
    
    // 打印多语种独立面板
    print_language_panel("FR", "FRENCH (Français) STATUS");
    print_language_panel("IT", "ITALIAN (Italiano) STATUS");
    print_language_panel("DE", "GERMAN (Deutsch) STATUS");
    print_language_panel("EN", "ENGLISH (English) STATUS");
    
    printf("\n");
}