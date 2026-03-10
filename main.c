/**
 * @file main.c
 * @brief 系统的引导程序，负责初始化配置、用户鉴权及主循环入口。
 * @author Maggie Cao
 * @date 2026-03-09
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "menu.h"
#include "vocab.h"
#include "utils.h"
#include "user.h"
#include "settings.h" // 确保引入

int main()
{
    // 1. 初始化随机种子与系统配置
    srand((unsigned int)time(NULL));
    load_config(); // 加载用户每日目标等二进制配置

    // 2. 运行用户鉴权子系统 (Login / Register)
    start_user_system();

    // 3. 业务初始化：加载当前用户的专属词库
    init_system();

    // 4. 进入核心交互主菜单
    show_main_menu();

    // 5. 退出前的收尾工作
    // check_goal_on_exit(); // 检查今日目标达成度 (羞辱/奖励逻辑)
    save_words();
    free_all_words(); // 彻底释放双向链表内存，防止 Memory Leak

    return 0;
}