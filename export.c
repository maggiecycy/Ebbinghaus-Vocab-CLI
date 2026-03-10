#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "export.h"
#include "vocab.h"
#include "user.h"
#include "utils.h"

/**
 * @brief 纯 C 语言手写的 CSV 状态机解析器
 * 解决痛点：当单词释义本身包含逗号时（例如 "apple, a fruit"），简单的 strtok 会导致数据错位。
 * 本函数能够正确识别被双引号包裹的逗号。
 * * @param line 读取到的一整行 CSV 字符串
 * @param fields 用于存放解析后各个字段的二维数组
 * @param max_fields 期望解析的最大字段数量
 * @return 成功解析的字段数量
 */
int parse_csv_line(char *line, char fields[][256], int max_fields) {
    int field_count = 0;
    int char_index = 0;
    int in_quotes = 0; // 状态机标志位：是否在双引号内部

    for (int i = 0; line[i] != '\0' && line[i] != '\n' && line[i] != '\r'; i++) {
        if (line[i] == '\"') {
            in_quotes = !in_quotes; // 切换状态
        } else if (line[i] == ',' && !in_quotes) {
            // 遇到不在双引号内的逗号，说明一个字段结束了
            fields[field_count][char_index] = '\0';
            field_count++;
            char_index = 0;
            if (field_count >= max_fields) break; // 防止数组越界
        } else {
            // 普通字符，写入当前字段
            if (char_index < 255) {
                fields[field_count][char_index++] = line[i];
            }
        }
    }
    // 处理最后一个字段
    if (field_count < max_fields) {
        fields[field_count][char_index] = '\0';
        field_count++;
    }
    return field_count;
}

/**
 * @brief 导出当前用户的词库到 CSV 文件
 * 方便用户在 Excel 中打开，或者导入到 Anki 等第三方背单词软件
 */
void export_to_csv() {
    if (head == NULL) {
        show_error_kaomoji("Your vocabulary list is empty! Nothing to export.");
        return;
    }

    char filename[100];
    snprintf(filename, sizeof(filename), "%s_export.csv", current_username);

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        show_error_kaomoji("Failed to create CSV file. Check permission.");
        return;
    }

    // 1. 写入 CSV 表头 (BOM 用于 Excel 正确识别 UTF-8)
    fprintf(fp, "\xEF\xBB\xBF"); 
    fprintf(fp, "ID,Language,Word,Meaning,Reviews,Correct,Wrong,LastReview,NextReview\n");

    // 2. 遍历双向链表写入数据
    WordNode *current = head;
    int count = 0;
    while (current != NULL) {
        // 防御性处理：如果释义中包含逗号，必须用双引号包裹起来
        char safe_meaning[300];
        if (strchr(current->meaning, ',') != NULL) {
            snprintf(safe_meaning, sizeof(safe_meaning), "\"%s\"", current->meaning);
        } else {
            snprintf(safe_meaning, sizeof(safe_meaning), "%s", current->meaning);
        }

        fprintf(fp, "%d,%s,%s,%s,%d,%d,%d,%ld,%ld\n",
                current->id,
                current->language,
                current->word,
                safe_meaning,
                current->review_count,
                current->correct_count,
                current->wrong_count,
                current->last_review,
                current->next_review);
        
        current = current->next;
        count++;
    }

    fclose(fp);
    
    char success_msg[150];
    snprintf(success_msg, sizeof(success_msg), "Exported %d words to [%s] successfully!", count, filename);
    show_success_kaomoji(success_msg);
}

/**
 * @brief 从 CSV 文件批量导入单词
 */
void import_from_csv() {
    char filename[100];
    printf("\n    [ CSV Import Wizard ]\n");
    printf("    Enter CSV filename to import (e.g., words.csv): ");
    scanf("%99s", filename);
    while(getchar() != '\n');

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        show_error_kaomoji("File not found! Please check the filename.");
        return;
    }

    char line[1024];
    char fields[9][256]; // 期望解析 9 个字段
    int success_count = 0;
    int is_first_line = 1;

    // 逐行读取 CSV
    while (fgets(line, sizeof(line), fp)) {
        // 跳过表头
        if (is_first_line) {
            is_first_line = 0;
            continue;
        }

        // 解析当前行
        int field_count = parse_csv_line(line, fields, 9);
        
        if (field_count >= 4) { // 至少要有 ID, Lang, Word, Meaning
            WordNode *newNode = (WordNode *)malloc(sizeof(WordNode));
            if (newNode != NULL) {
                // 安全拷贝解析出来的数据
                newNode->id = atoi(fields[0]);
                strncpy(newNode->language, fields[1], 19);
                strncpy(newNode->word, fields[2], 49);
                strncpy(newNode->meaning, fields[3], 199);
                
                // 转换统计数据（如果字段缺失则默认为 0）
                newNode->review_count = (field_count > 4) ? atoi(fields[4]) : 0;
                newNode->correct_count = (field_count > 5) ? atoi(fields[5]) : 0;
                newNode->wrong_count = (field_count > 6) ? atoi(fields[6]) : 0;
                newNode->last_review = (field_count > 7) ? atol(fields[7]) : time(NULL);
                newNode->next_review = (field_count > 8) ? atol(fields[8]) : time(NULL);

                newNode->prev = NULL;
                newNode->next = NULL;

                // 挂载到全局双向链表尾部
                if (head == NULL) {
                    head = newNode;
                    tail = newNode;
                } else {
                    tail->next = newNode;
                    newNode->prev = tail;
                    tail = newNode;
                }

                word_count++;
                if (newNode->id > max_id) max_id = newNode->id;
                success_count++;
            }
        }
    }

    fclose(fp);

    // 导入后，自动同步到用户的本地 txt 数据库
    save_words();

    char success_msg[150];
    snprintf(success_msg, sizeof(success_msg), "Imported %d words from CSV to your library!", success_count);
    show_success_kaomoji(success_msg);
}

/**
 * @brief 导入/导出系统的 UI 菜单
 */
void show_export_menu() {
    int choice;
    int running = 1;

    while (running) {
        clear_screen();
        printf("\n");
        printf("    ╔══════════════════════════════════════════════╗\n");
        printf("    ║           DATA IMPORT / EXPORT HUB           ║\n");
        printf("    ╠══════════════════════════════════════════════╣\n");
        printf("    ║   [1] Export Vocabulary to CSV (For Excel)   ║\n");
        printf("    ║   [2] Import Vocabulary from CSV             ║\n");
        printf("    ╠══════════════════════════════════════════════╣\n");
        printf("    ║   [0] Return to Main Menu                    ║\n");
        printf("    ╚══════════════════════════════════════════════╝\n\n");
        
        printf("    Selection: ");
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n');
            continue;
        }
        while(getchar() != '\n');

        switch (choice) {
            case 1:
                export_to_csv();
                pause_system();
                break;
            case 2:
                import_from_csv();
                pause_system();
                break;
            case 0:
                running = 0;
                break;
            default:
                show_error_kaomoji("Invalid option! Please enter 0, 1, or 2.");
                pause_system();
                break;
        }
    }
}