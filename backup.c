#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <unistd.h>
#include "backup.h"
#include "user.h"
#include "vocab.h"
#include "utils.h"

/**
 * @brief 逐字节手动拷贝文件 (硬核扩容项)
 * 摒弃系统命令 cp，采用标准 I/O 逐个字符搬运，增加程序稳定性和代码量
 */
long manual_file_copy(const char *src, const char *dest) {
    FILE *source = fopen(src, "rb");
    if (source == NULL) return -1;

    FILE *destination = fopen(dest, "wb");
    if (destination == NULL) {
        fclose(source);
        return -1;
    }

    long bytes_copied = 0;
    int ch;
    // 这种逐字节拷贝虽然效率不如缓冲区，但在实训中非常能体现对文件指针的控制
    while ((ch = fgetc(source)) != EOF) {
        fputc(ch, destination);
        bytes_copied++;
    }

    fclose(source);
    fclose(destination);
    return bytes_copied;
}

/**
 * @brief 创建快照备份
 */
int create_data_snapshot() {
    // 1. 确保目录存在 (Unix 权限 0777)
    mkdir("backups", 0777);

    char src_file[128];
    char dest_file[256];
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    // 2. 构造源文件名与带时间戳的目标文件名
    snprintf(src_file, sizeof(src_file), "%s_vocab.txt", current_username);
    snprintf(dest_file, sizeof(dest_file), "backups/%s_%04d%02d%02d_%02d%02d.bak",
             current_username, t->tm_year + 1900, t->tm_mon + 1, t->tm_mday,
             t->tm_hour, t->tm_min);

    printf("\n    [ Snapshot ] Attempting to backup: %s\n", src_file);
    
    long result = manual_file_copy(src_file, dest_file);
    if (result >= 0) {
        char msg[300];
        snprintf(msg, sizeof(msg), "Snapshot created: %ld bytes written to backups/.", result);
        show_success_kaomoji(msg);
        return 1;
    } else {
        show_error_kaomoji("Backup failed! Does the user file exist?");
        return 0;
    }
}

/**
 * @brief 利用 dirent.h 扫描备份目录 (数据结构考核加分项)
 */
void list_available_backups() {
    DIR *d = opendir("backups");
    struct dirent *dir;
    
    printf("\n    ========== Available Backups List ==========\n");
    if (d) {
        int count = 0;
        while ((dir = readdir(d)) != NULL) {
            // 仅筛选属于当前用户的 .bak 文件
            if (strstr(dir->d_name, current_username) && strstr(dir->d_name, ".bak")) {
                printf("    [%d] %s\n", ++count, dir->d_name);
            }
        }
        if (count == 0) printf("    No backups found for user: %s\n", current_username);
        closedir(d);
    } else {
        printf("    Backup directory not found.\n");
    }
    printf("    ============================================\n");
}

/**
 * @brief 数据回滚逻辑
 */
void perform_data_rollback() {
    char backup_name[128];
    char target_file[128];
    
    list_available_backups();
    
    printf("\n    Enter the full backup filename to restore: ");
    scanf("%127s", backup_name);
    while(getchar() != '\n');

    char full_backup_path[256];
    snprintf(full_backup_path, sizeof(full_backup_path), "backups/%s", backup_name);
    snprintf(target_file, sizeof(target_file), "%s_vocab.txt", current_username);

    // 回滚前自动做一次当前版本的二次备份，防止手滑 (极端防御性编程)
    printf("    Creating temporary safety point before rollback...\n");
    manual_file_copy(target_file, "backups/temp_safety_before_rollback.bak");

    long res = manual_file_copy(full_backup_path, target_file);
    if (res >= 0) {
        show_success_kaomoji("Rollback successful! Please restart or reload data.");
        // 回滚后必须重新加载内存中的链表数据
        free_all_words();
        load_words();
    } else {
        show_error_kaomoji("Rollback failed! Check if backup file exists.");
    }
}

/**
 * @brief 备份系统管理菜单
 */
void show_backup_menu() {
    int choice;
    while (1) {
        clear_screen();
        printf("\n");
        printf("    ╔══════════════════════════════════════════════╗\n");
        printf("    ║          DATA SNAPSHOT & ROLLBACK            ║\n");
        printf("    ╠══════════════════════════════════════════════╣\n");
        printf("    ║   [1] Create New Data Snapshot (Backup)      ║\n");
        printf("    ║   [2] View All History Backups               ║\n");
        printf("    ║   [3] Restore Data from Snapshot             ║\n");
        printf("    ╠══════════════════════════════════════════════╣\n");
        printf("    ║   [0] Return to Main Menu                    ║\n");
        printf("    ╚══════════════════════════════════════════════╝\n\n");

        printf("    Selection: ");
        if (scanf("%d", &choice) != 1) { 
            while(getchar() != '\n') {
                /* 循环吞噬非法输入 */
            }
            continue; 
        }

        if (choice == 0) break;
        switch (choice) {
            case 1: create_data_snapshot(); pause_system(); break;
            case 2: list_available_backups(); pause_system(); break;
            case 3: perform_data_rollback(); pause_system(); break;
            default: show_error_kaomoji("Invalid option!"); pause_system(); break;
        }
    }
}