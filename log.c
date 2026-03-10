#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "log.h"
#include "user.h"
#include "utils.h"

void write_log(const char* level, const char* action) {
    FILE *fp = fopen("system.log", "a");
    if (fp == NULL) return;

    time_t now;
    time(&now);
    struct tm *local = localtime(&now);

    char time_str[64];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", local);

    // 格式: [时间] [级别] [用户] 动作描述
    fprintf(fp, "[%s] [%s] [User:%s] %s\n", time_str, level, current_username, action);
    
    fclose(fp);
}

void show_action_logs() {
    clear_screen();
    printf("\n    --- [ SYSTEM ACTION LOGS ] ---\n");
    
    FILE *fp = fopen("system.log", "r");
    if (fp == NULL) {
        show_error_kaomoji("No logs found.");
        return;
    }

    char line[256];
    // 这里我们可以实现一个简单的“倒序读取”或“只读最后10行”的逻辑，增加代码复杂度和行数
    int count = 0;
    while (fgets(line, sizeof(line), fp)) {
        printf("    %s", line);
        count++;
    }
    
    fclose(fp);
    if (count == 0) printf("    Logs are empty.\n");
    printf("\n    Total logs: %d entries.\n", count);
    pause_system();
}