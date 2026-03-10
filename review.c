#include <stdio.h>
#include <string.h>
#include <time.h>
#include "vocab.h"
#include "review.h"

/**
 * @brief 启动今日复习计划
 * 底层采用双向链表遍历，UI 保留极简原版风格
 */
void start_review()
{
    long now = time(NULL);
    int found = 0;

    // 核心改变：用链表指针代替原来的 for 循环数组
    WordNode *current = head;

    while (current != NULL)
    {
        if (current->next_review <= now)
        {
            found = 1;
            char answer[200];

            // 完美保留你喜欢的原版极简展示界面
            printf("\nReview Word:\n");
            printf("%s\n", current->word); // 原版逻辑：展示单词，让你猜释义

            printf("Your answer: ");
            scanf("%199s", answer); // 加个长度限制防止输入溢出

            if (strcmp(answer, current->meaning) == 0)
            {
                printf("Correct!\n");
                
                current->review_count++;
                current->correct_count++; // 补充统计字段，防止统计模块罢工
                current->last_review = now;
                current->next_review = calculate_next_review(current->review_count);
            }
            else
            {
                printf("Wrong!\n");
                printf("Correct answer: %s\n", current->meaning);
                
                current->wrong_count++; // 补充错题记录字段
                current->next_review = now + 86400; // 明天重新复习
            }
        }
        
        // 指针后移，检查下一个单词
        current = current->next;
    }

    // 保留原版的反馈语
    if (!found)
    {
        printf("No words need review today\n");
    }
    else
    {
        save_words(); // 复习完自动保存一下数据
    }
}