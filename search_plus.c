#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "search_plus.h"
#include "utils.h"
#include "vocab.h"

/**
 * @brief  辅助函数：取三个数中的最小值
 * 专门拆分出来以增加代码模块化程度
 */
int min_of_three(int a, int b, int c) {
    int min = a;
    if (b < min) min = b;
    if (c < min) min = c;
    return min;
}

/**
 * @brief  实现 Levenshtein 距离算法 (动态规划版)
 * 该算法计算将 s1 转换为 s2 所需的最少插入、删除、替换操作次数
 */
int calculate_levenshtein_distance(const char *s1, const char *s2) {
    int len1 = strlen(s1);
    int len2 = strlen(s2);

    // 1. 创建 DP 矩阵 (注意：由于不能使用 C++ 动态数组，这里使用 malloc)
    // 矩阵大小为 (len1 + 1) * (len2 + 1)
    int **matrix = (int **)malloc((len1 + 1) * sizeof(int *));
    for (int i = 0; i <= len1; i++) {
        matrix[i] = (int *)malloc((len2 + 1) * sizeof(int));
    }

    // 2. 初始化边界条件
    for (int i = 0; i <= len1; i++) matrix[i][0] = i;
    for (int j = 0; j <= len2; j++) matrix[0][j] = j;

    // 3. 填充矩阵
    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            // 如果字符相同，代价为 0，否则为 1
            int cost = (tolower(s1[i - 1]) == tolower(s2[j - 1])) ? 0 : 1;
            
            matrix[i][j] = min_of_three(
                matrix[i - 1][j] + 1,      // 删除 (Deletion)
                matrix[i][j - 1] + 1,      // 插入 (Insertion)
                matrix[i - 1][j - 1] + cost // 替换 (Substitution)
            );
        }
    }

    int result = matrix[len1][len2];

    // 4. 释放动态内存 (极其重要的 C 语言规范)
    for (int i = 0; i <= len1; i++) {
        free(matrix[i]);
    }
    free(matrix);

    return result;
}

/**
 * @brief  在词库中搜索与 query 相似的单词
 */
void fuzzy_search_word(const char *query, int threshold) {
    if (head == NULL) {
        show_error_kaomoji("Library is empty!");
        return;
    }

    printf("\n    [ Fuzzy Search Results for '%s' ]\n", query);
    printf("    (Max mismatch allowed: %d)\n", threshold);
    printf("    ------------------------------------------------\n");
    printf("    %-15s | %-15s | %-10s\n", "Word", "Meaning", "Distance");
    printf("    ------------------------------------------------\n");

    WordNode *current = head;
    int found_count = 0;

    while (current != NULL) {
        int distance = calculate_levenshtein_distance(query, current->word);
        
        if (distance <= threshold) {
            printf("    %-15s | %-15s | [ %d ]\n", 
                   current->word, current->meaning, distance);
            found_count++;
        }
        current = current->next;
    }

    if (found_count == 0) {
        printf("    No similar words found. Try a larger threshold?\n");
    } else {
        printf("    ------------------------------------------------\n");
        printf("    Total found: %d results.\n", found_count);
    }
}

/**
 * @brief  模糊搜索交互菜单
 */
void show_fuzzy_search_menu() {
    char query[50];
    int threshold;

    clear_screen();
    printf("\n    ╔══════════════════════════════════════════════╗\n");
    printf("    ║          INTELLIGENT FUZZY SEARCH            ║\n");
    printf("    ╚══════════════════════════════════════════════╝\n");
    
    printf("\n    Enter approximate spelling: ");
    scanf("%49s", query);
    while(getchar() != '\n');

    printf("    Set tolerance (1-3, recommended 2): ");
    if (scanf("%d", &threshold) != 1) {
        threshold = 2; // 默认值
    }
    while(getchar() != '\n');

    fuzzy_search_word(query, threshold);
    pause_system();
}