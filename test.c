#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "vocab.h"
#include "test.h"
#include "utils.h" // 引入颜文字与工具库

/**
 * @brief 开启一次随机词汇拼写测试
 * 通过生成随机数，在双向链表中遍历寻找目标节点。
 * 能够有效检验用户的拼写记忆力。
 */
void start_test()
{
    if (head == NULL || word_count == 0) {
        show_error_kaomoji("Vocabulary list is empty. Please add words first!");
        return;
    }

    // 生成一个 0 到 word_count - 1 的随机目标索引
    int target_index = rand() % word_count;
    
    // 从链表头开始单向遍历，寻址到目标节点
    WordNode *current = head;
    for (int i = 0; i < target_index; i++) {
        if (current->next != NULL) {
            current = current->next;
        }
    }

    char answer[200];
    printf("\n================ Random Test ================\n");
    printf(" Translate this word meaning into spelling:\n");
    printf(" -> Meaning: %s\n", current->meaning);
    printf("---------------------------------------------\n");
    printf(" Your answer: ");
    scanf("%199s", answer);

    // 统计数据更新：无论对错，测试次数都要加 1
    current->review_count++;

    if (strcmp(answer, current->word) == 0) {
        // 拼写正确，召唤点赞颜文字
        show_happy_kaomoji("Correct spelling! Brilliant!");
        current->correct_count++;
    } else {
        // 拼写错误，格式化错误信息并召唤流泪颜文字
        char error_msg[100];
        snprintf(error_msg, sizeof(error_msg), "Correct spelling is: %s", current->word);
        show_sad_kaomoji(error_msg);
        
        current->wrong_count++;

        // 写入错题本日志文件
        FILE *fp = fopen("wrong.txt", "a");
        if (fp != NULL) {
            // 写入错误单词和释义，供后续复盘
            fprintf(fp, "%s %s\n", current->word, current->meaning);
            fclose(fp);
        } else {
            show_error_kaomoji("System error: Failed to write into wrong.txt");
        }
    }
    printf("=============================================\n");

    // 每次测试完立即保存，防止异常退出导致数据丢失
    save_words();
}

/**
 * @brief 读取并展示错题本 (高级查重版)
 * 摒弃冗余的 txt 文件流读取，直接遍历双向链表
 * 利用 wrong_count 字段天然实现去重，并展示错误频次
 */
void show_wrong_words()
{
    if (head == NULL) {
        show_success_kaomoji("Vocabulary list is empty!");
        return;
    }

    int found = 0;
    printf("\n================= Wrong Words Book ==================\n");
    printf(" %-15s | %-20s | %-12s\n", "Word", "Meaning", "Error Count");
    printf("-----------------------------------------------------\n");

    WordNode *current = head;
    
    // 遍历双向链表进行动态筛选
    while (current != NULL) {
        // 只要错误次数大于 0，就揪出来鞭尸
        if (current->wrong_count > 0) {
            printf(" %-15s | %-20s | %-12d\n", 
                   current->word, 
                   current->meaning, 
                   current->wrong_count); // 直接展示错了多少次！
            found++;
        }
        current = current->next;
    }

    if (found == 0) {
        printf("\n [Great!] No wrong words found in memory. Keep it up!\n");
    } else {
        printf("-----------------------------------------------------\n");
        printf(" Total unique wrong words: %d\n", found);
    }
    printf("=====================================================\n");
}