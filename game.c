#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "game.h"
#include "vocab.h"
#include "utils.h"
#include "log.h"

int calculate_score(int base_points, int combo) {
    if (combo >= 10) return base_points * 3;
    if (combo >= 5) return base_points * 2;
    return base_points;
}

void show_game_achievement(int score, int correct_count) {
    printf("\n    ******************************************\n");
    printf("    * CHALLENGE FINISHED!          *\n");
    printf("    ******************************************\n");
    printf("      Total Score   : %d\n", score);
    printf("      Correct Words : %d\n", correct_count);
    
    if (score > 100) {
        show_happy_kaomoji("RANK: S | YOU ARE A LANGUAGE GENIUS!");
    } else if (score > 50) {
        printf("      RANK: A | GREAT JOB!\n");
    } else {
        show_sad_kaomoji("RANK: B | KEEP PRACTICING!");
    }
}

void start_time_attack() {
    if (head == NULL || word_count < 5) {
        show_error_kaomoji("Need at least 5 words for challenge!");
        return;
    }

    clear_screen();
    printf("\n    >>> TIME ATTACK: 30 SECONDS CHALLENGE <<<\n");
    printf("    Rules: Correct spellings give points. Combos multiply score!\n");
    pause_system();

    int score = 0;
    int combo = 0;
    int correct_count = 0;
    time_t start_time = time(NULL);
    int time_limit = 30; // 30秒限时

    while (1) {
        time_t current_time = time(NULL);
        int elapsed = (int)(current_time - start_time);
        int remaining = time_limit - elapsed;

        if (remaining <= 0) break;

        // 随机抽取一个单词
        int target_idx = rand() % word_count;
        WordNode *curr = head;
        for (int i = 0; i < target_idx; i++) curr = curr->next;

        printf("\n    [ TIME: %ds ] [ COMBO: %d ] [ SCORE: %d ]\n", remaining, combo, score);
        printf("    Meaning: %s\n", curr->meaning);
        printf("    Your Spell: ");

        char input[50];
        scanf("%49s", input);

        if (strcmp(input, curr->word) == 0) {
            combo++;
            correct_count++;
            int points = calculate_score(10, combo);
            score += points;
            printf("    BINGO! +%d points\n", points);
        } else {
            combo = 0;
            show_sad_kaomoji("COMBO BROKEN!");
            printf("    Correct was: %s\n", curr->word);
        }
    }

    show_game_achievement(score, correct_count);
    
    // 记录日志 (模块四)
    char log_msg[100];
    snprintf(log_msg, sizeof(log_msg), "Finished Time Attack. Score: %d", score);
    write_log(LOG_INFO, log_msg);
    
    pause_system();
}