#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "report.h"
#include "utils.h"

/**
 * @brief  从 system.log 中检索特定日期添加单词的动作记录
 * @param  target_date: 目标日期字符串 (YYYY-MM-DD)
 * @return 该日添加的单词总数
 */
int get_added_count_by_date(const char* target_date) {
    FILE *fp = fopen("system.log", "r");
    if (fp == NULL) return 0;

    char line[512];
    int count = 0;
    
    // 遍历日志，匹配类似 "[2026-03-09 ... Added word" 的行
    while (fgets(line, sizeof(line), fp)) {
        // 检查日期是否匹配 (日期通常在每行开头的 [YYYY-MM-DD 之后)
        if (strstr(line, target_date) != NULL && strstr(line, "Added word") != NULL) {
            count++;
        }
    }

    fclose(fp);
    return count;
}

/**
 * @brief  绘制 ASCII 学习报表
 * 包含：自动日期回溯、动态比例尺计算、直方图渲染
 */
void show_weekly_report() {
    clear_screen();
    printf("\n    ========================================================\n");
    printf("    ||            WEEKLY PROGRESS VISUALIZATION           ||\n");
    printf("    ========================================================\n\n");

    int counts[7];
    char dates[7][11];
    int max_count = 0;

    // 1. 自动计算过去 7 天的日期字符串
    time_t now = time(NULL);
    for (int i = 0; i < 7; i++) {
        // i=0 是今天，i=6 是 6 天前
        time_t day = now - (6 - i) * 86400; 
        struct tm *t = localtime(&day);
        strftime(dates[i], sizeof(dates[i]), "%Y-%m-%d", t);
        
        // 2. 统计数据
        counts[i] = get_added_count_by_date(dates[i]);
        if (counts[i] > max_count) max_count = counts[i];
    }

    // 3. 动态比例尺逻辑 (如果一天加了 100 个单词，星星会溢出，所以需要缩放)
    int chart_width = 40; // 直方图最大宽度
    double scale = 1.0;
    if (max_count > chart_width) {
        scale = (double)chart_width / max_count;
    }

    // 4. 渲染可视化图表
    printf("    Date          Count   Visualization (1 * ≈ %.1f words)\n", 1.0/scale);
    printf("    --------------------------------------------------------\n");

    for (int i = 0; i < 7; i++) {
        printf("    %s | %-5d | ", dates[i], counts[i]);
        
        int stars = (int)(counts[i] * scale);
        for (int j = 0; j < stars; j++) {
            printf("*");
        }
        
        // 如果今天有产出，加个鼓励颜文字
        if (counts[i] > 0 && i == 6) printf("  (๑•̀ㅂ•́)و✧");
        printf("\n");
    }

    printf("    --------------------------------------------------------\n");
    printf("    Summary: You added %d words in the past 7 days.\n", 
           counts[0]+counts[1]+counts[2]+counts[3]+counts[4]+counts[5]+counts[6]);
    
    printf("\n    Keep going, Maggie! Your European dream is ahead.\n");
    pause_system();
}