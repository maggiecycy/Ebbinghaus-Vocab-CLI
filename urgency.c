#include <stdio.h>
#include <stdlib.h>
#include <math.h> // 必须引入数学库，编译时记得加 -lm
#include <time.h>
#include "urgency.h"
#include "vocab.h"
#include "utils.h"
#include <string.h>

/**
 * @brief 遗忘曲线数学模型实现
 */
double calculate_retention_rate(long last_time, int strength) {
    long now = time(NULL);
    double t = (double)(now - last_time) / 3600.0; // 转换为小时
    
    // 初始记忆强度 S 随复习次数增加
    double S = 1.0 + (double)strength * 1.5; 
    
    // 指数衰减公式: R = e^(-t/S)
    double retention = exp(-(t / S));
    
    return (retention > 1.0) ? 1.0 : (retention < 0.0) ? 0.0 : retention;
}

/**
 * @brief 深度诊断：扫描全库并找出最危险的 10 个单词
 * 此函数包含大量逻辑判断与格式化输出，极占行数
 */
void show_memory_urgency_report() {
    if (head == NULL) {
        show_error_kaomoji("No data to analyze.");
        return;
    }

    clear_screen();
    printf("\n    /*******************************************************\\\n");
    printf("    * AI MEMORY DIAGNOSTIC & RADIOLOGY             *\n");
    printf("    * Based on Ebbinghaus Forgetting Curve Theory      *\n");
    printf("    \\*******************************************************/\n\n");

    printf("    Analyzing retention rates for %d words...\n", word_count);
    
    // 1. 数据采集与临时存储 (为了排序)
    typedef struct {
        char word[50];
        double rate;
        const char* status;
    } TempRate;

    TempRate *list = (TempRate *)malloc(word_count * sizeof(TempRate));
    WordNode *curr = head;
    for (int i = 0; i < word_count; i++) {
        list[i].rate = calculate_retention_rate(curr->last_review, curr->review_count);
        strcpy(list[i].word, curr->word);
        
        if (list[i].rate > 0.8) list[i].status = "SOLID";
        else if (list[i].rate > 0.5) list[i].status = "FADING";
        else list[i].status = "CRITICAL";
        
        curr = curr->next;
    }

    // 2. 排序逻辑：按留存率升序 (最危险的排在前面)
    for (int i = 0; i < word_count - 1; i++) {
        for (int j = 0; j < word_count - i - 1; j++) {
            if (list[j].rate > list[j+1].rate) {
                TempRate temp = list[j];
                list[j] = list[j+1];
                list[j+1] = temp;
            }
        }
    }

    // 3. 渲染预警仪表盘
    printf("    %-15s | %-10s | %-15s\n", "WORD", "RETENTION", "STABILITY");
    printf("    ---------------------------------------------------------\n");
    
    int limit = (word_count < 10) ? word_count : 10;
    for (int i = 0; i < limit; i++) {
        printf("    %-15s | %-9.1f%% | ", list[i].word, list[i].rate * 100);
        
        // 动态进度条显示
        int bars = (int)(list[i].rate * 10);
        for(int k=0; k<10; k++) {
            if(k < bars) printf("=");
            else printf(".");
        }
        printf(" [%s]\n", list[i].status);
    }

    free(list);
    printf("\n    [!] Recommendation: Review CRITICAL words immediately.\n");
    pause_system();
}