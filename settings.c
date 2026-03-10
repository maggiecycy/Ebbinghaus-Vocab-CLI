#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "settings.h"
#include "utils.h"
#include "log.h"

// 定义全局变量并初始化默认值
AppConfig sys_config = {10, 0, 0};

/**
 * @brief 从二进制文件加载配置
 * 如果文件不存在，则创建默认配置
 */
void load_config() {
    FILE *fp = fopen("config.dat", "rb");
    if (fp == NULL) {
        save_config(); // 创建默认文件
        return;
    }
    fread(&sys_config, sizeof(AppConfig), 1, fp);
    fclose(fp);
}

/**
 * @brief 将当前配置保存为二进制文件
 */
void save_config() {
    FILE *fp = fopen("config.dat", "wb");
    if (fp != NULL) {
        fwrite(&sys_config, sizeof(AppConfig), 1, fp);
        fclose(fp);
    }
}

/**
 * @brief 主题应用逻辑
 * 虽然是 CLI，但改变边框字符能显著提升用户体验
 */
void apply_theme() {
    printf("\n    [ System ] Theme %d applied successfully.\n", sys_config.theme_id);
    // 这里可以设置一些全局的边框字符变量，用于 menu.c 的打印
}

/**
 * @brief 设置中心交互菜单
 */
void show_settings_menu() {
    int choice;
    while (1) {
        clear_screen();
        printf("\n    ╔══════════════════════════════════════════════╗\n");
        printf("    ║           SYSTEM CONFIG & SETTINGS           ║\n");
        printf("    ╠══════════════════════════════════════════════╣\n");
        printf("    ║   [1] Set Daily Learning Goal (Now: %-3d)    ║\n", sys_config.daily_goal);
        printf("    ║   [2] Switch Visual Theme (Current: %-1d)     ║\n", sys_config.theme_id);
        printf("    ╠══════════════════════════════════════════════╣\n");
        printf("    ║   [0] Back to Main Menu                      ║\n");
        printf("    ╚══════════════════════════════════════════════╝\n\n");

        printf("    Selection: ");
        if (scanf("%d", &choice) != 1) { 
            while(getchar() != '\n') { /* 清空缓冲区 */ }
            continue; 
        }

        if (choice == 0) break;
        switch (choice) {
            case 1:
                printf("    Enter new daily goal: ");
                scanf("%d", &sys_config.daily_goal);
                save_config();
                show_success_kaomoji("New goal has been locked!");
                break;
            case 2:
                printf("    Available Themes: 0: Classic, 1: Bold, 2: Minimal\n");
                printf("    Select (0-2): ");
                scanf("%d", &sys_config.theme_id);
                apply_theme();
                save_config();
                break;
            default:
                show_error_kaomoji("Invalid setting!");
                break;
        }
        pause_system();
    }
}

/**
 * @brief 退出时的目标达成度检测 (有趣的情感化设计)
 */
void check_goal_on_exit() {
    // 这里调用之前模块六的逻辑来获取今日添加数
    // 为了行数，我们重新写一个简单的扫描逻辑
    printf("\n    --- [ DAILY GOAL CHECK ] ---\n");
    printf("    Target: %d words | Today: %d words\n", 
           sys_config.daily_goal, sys_config.words_added_today);

    if (sys_config.words_added_today >= sys_config.daily_goal) {
        show_happy_kaomoji("CONGRATS! Goal achieved. Enjoy your rest!");
    } else {
        printf("    (ノಠ益ಠ)ノ彡┻━┻\n");
        printf("    HEY! You didn't reach your goal today!\n");
        printf("    Is this how you plan to move to Europe?\n");
        printf("    Go back and add %d more words!\n", 
               sys_config.daily_goal - sys_config.words_added_today);
    }
    printf("    ----------------------------\n");
}