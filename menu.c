#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "vocab.h"
#include "test.h"
#include "review.h"
#include "statistics.h"
#include "utils.h"
#include "export.h"
#include "backup.h"   // 【新增】备份模块
#include "log.h"      // 【新增】日志模块
#include "report.h"   // 【新增】周报模块
#include "game.h"     // 【新增】挑战赛模块
#include "search_plus.h" // 【新增】模糊搜索模块
#include "urgency.h"     // 【新增】记忆衰退预警模块
#include "settings.h"    // 【新增】系统设置模块

/**
 * @brief  系统启动初始化画面
 * @note   在进入主循环前加载数据并记录系统日志
 */
void init_system()
{
    clear_screen(); 
    printf("\n");
    printf("  ======================================================\n");
    printf("  ||                                                  ||\n");
    printf("  ||       MULTI-LANGUAGE VOCABULARY MASTER v2.0      ||\n");
    printf("  ||               System Initializing...             ||\n");
    printf("  ||                                                  ||\n");
    printf("  ======================================================\n\n");
    
    load_words(); // 从用户专属文件加载链表
    
    // 记录系统启动日志
    write_log(LOG_INFO, "System initialized and data loaded.");
    
    printf("\n");
    pause_system(); 
}

/**
 * @brief 极限防呆设计：清理标准输入缓冲区
 */
static void clear_input_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // 循环消耗缓冲区字符
    }
}

/**
 * @brief 极其严谨的安全输入函数
 * @return 返回经过校验的整数选项 (0-14)
 */
static int get_secure_choice()
{
    char buffer[64];
    int choice = -1;

    while (1) {
        printf("  [?] Please enter your choice (0-16): "); 
        
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            // 尝试解析整数
            if (sscanf(buffer, "%d", &choice) == 1) {
                // 校验范围
                if (choice >= 0 && choice <= 14) {
                    return choice;
                } else {
                    show_error_kaomoji("Option out of range! (0-15 only)");
                }
            } else {
                show_error_kaomoji("Invalid input! Please enter a number.");
            }
        } else {
            clearerr(stdin);
            show_error_kaomoji("Input error, please try again.");
        }
    }
}

/**
 * @brief 显示主菜单并处理核心分发逻辑
 * @details 采用了双列排版以适应不断增加的功能模块
 */
void show_main_menu()
{
    int choice;
    int running = 1;

    while (running) {
        clear_screen(); 
        printf("\n");
        printf("  ╔════════════════════════════════════════════════════════════╗\n");
        printf("  ║               VOCABULARY MASTER - FINAL MENU               ║\n");
        printf("  ╠════════════════════════════════════════════════════════════╣\n");
        printf("  ║  [1] Add New Word              [9]  Modify Existing Word   ║\n");
        printf("  ║  [2] Show All Words (Page)     [10] Import/Export (CSV)    ║\n");
        printf("  ║  [3] Delete Word               [11] Backup & Rollback      ║\n");
        printf("  ║  [4] Search (Fuzzy Match)      [12] View Action Logs       ║\n");
        printf("  ║  [5] Random Spelling Test      [13] Weekly Progress Report ║\n");
        printf("  ║  [6] Wrong Words Book          [14] TIME ATTACK CHALLENGE  ║\n");
        printf("  ║  [7] Ebbinghaus Review         [15] MEMORY URGENCY REPORT  ║\n"); // 【新增入口】
        printf("  ║  [8] Study Statistics          [16] System Settings          ║\n");
        printf("  ╠════════════════════════════════════════════════════════════╣\n");
        printf("  ║              [0] Save Progress & Exit System               ║\n");
        printf("  ╚════════════════════════════════════════════════════════════╝\n\n");
        choice = get_secure_choice();
        
        // 记录每一次菜单选择到日志，增加审计轨迹
        char log_buffer[100];
        snprintf(log_buffer, sizeof(log_buffer), "User selected menu option: %d", choice);
        write_log(LOG_INFO, log_buffer);

        switch (choice) {
            case 1:
                add_word();
                clear_input_buffer(); 
                pause_system();
                break;
            case 2:
                list_words(); // 现在已经支持分页逻辑
                pause_system(); 
                break;
            case 3:
                delete_word();
                clear_input_buffer();
                pause_system();
                break;
            case 4:
                show_fuzzy_search_menu(); // 升级为模糊搜索
                clear_input_buffer();
                break;
            case 5:
                start_test();
                clear_input_buffer();
                pause_system();
                break;
            case 6:
                show_wrong_words();
                pause_system();
                break;
            case 7:
                start_review();
                clear_input_buffer();
                pause_system();
                break;
            case 8:
                show_statistics();
                pause_system();
                break;
            case 9:
                modify_word();
                clear_input_buffer();
                pause_system();
                break;
            case 10:                       
                show_export_menu();
                clear_input_buffer();
                break;
            case 11:
                show_backup_menu(); // 备份与回滚模块
                clear_input_buffer();
                break;
            case 12:
                show_action_logs(); // 日志查看模块
                break;
            case 13:
                show_weekly_report(); // 周报可视化模块
                break;
            case 14:
                start_time_attack(); // 挑战赛游戏模块
                clear_input_buffer();
                break;
            case 15:
                show_memory_urgency_report(); // 记忆衰退预警模块
                clear_input_buffer();
                break;
            case 16:
                show_settings_menu();
                break;
            case 0:
                check_goal_on_exit();
                save_words();
                write_log(LOG_INFO, "User exited the system normally.");
                show_success_kaomoji("All data synchronized. Sleep well, Maggie!");
                running = 0; 
                break;
            default:
                show_error_kaomoji("Internal menu error! Please select 0-16.");
                pause_system();
                break;
        }
    }
}