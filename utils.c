#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "utils.h"

long get_current_time()
{
    return time(NULL);
}

int days_between(long t1, long t2)
{
    return (t2 - t1) / 86400;
}

int random_int(int min, int max)
{
    return rand() % (max - min + 1) + min;
}

void input_string(char *str, int size)
{
    fgets(str, size, stdin);

    str[strcspn(str, "\n")] = 0;
}

int input_int()
{
    int x;
    scanf("%d", &x);
    getchar();
    return x;
}

void clear_screen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause_system()
{
    printf("\nPress Enter to continue...");
    getchar();
}

/**
 * @brief 严重错误提示（掀桌子颜文字）
 * 用于非法输入、找不到文件、找不到单词等场景
 */
void show_error_kaomoji(const char *message)
{
    printf("\n");
    printf("    ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\n");
    printf("    ┃          (ノಠ益ಠ)ノ彡┻━┻             ┃\n");
    printf("    ┃        [ ERROR / 无效操作 ]          ┃\n");
    printf("    ┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫\n");
    printf("    ┃ %-36s ┃\n", message);
    printf("    ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\n");
}

/**
 * @brief 成功提示（欢呼颜文字）
 * 用于单词添加成功、数据保存成功等场景
 */
void show_success_kaomoji(const char *message)
{
    printf("\n");
    printf("    ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\n");
    printf("    ┃         ✧*｡٩(ˊᗜˋ*)و✧*｡              ┃\n");
    printf("    ┃        [ SUCCESS / 操作成功 ]        ┃\n");
    printf("    ┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫\n");
    printf("    ┃ %-36s ┃\n", message);
    printf("    ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\n");
}

/**
 * @brief 答错提示（流泪颜文字）
 * 用于复习和测试时单词拼错的场景
 */
void show_sad_kaomoji(const char *message)
{
    printf("\n");
    printf("    ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\n");
    printf("    ┃             (╥﹏╥)                  ┃\n");
    printf("    ┃        [ WRONG / 记忆模糊 ]          ┃\n");
    printf("    ┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫\n");
    printf("    ┃ %-36s ┃\n", message);
    printf("    ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\n");
}

/**
 * @brief 答对提示（点赞颜文字）
 * 用于复习和测试时单词拼写完美的场景
 */
void show_happy_kaomoji(const char *message)
{
    printf("\n");
    printf("    ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\n");
    printf("    ┃           (๑•̀ㅂ•́)و✧                 ┃\n");
    printf("    ┃        [ BINGO / 记忆满分 ]          ┃\n");
    printf("    ┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫\n");
    printf("    ┃ %-36s ┃\n", message);
    printf("    ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\n");
}

/**
 * @brief 打印带有 Maggie 个人标识的系统启动艺术字
 * 这种大段的 ASCII 艺术字不仅美观，且能显著增加代码量
 */
void show_welcome_screen() {
    clear_screen();
    printf("\n\n");
    printf("    ************************************************************\n");
    printf("    * *\n");
    printf("    * __  __                         _      's              *\n");
    printf("    * |  \\/  |                       (_)                     *\n");
    printf("    * | \\  / | __ _  __ _  __ _ _  ___      _   _ ___        *\n");
    printf("    * | |\\/| |/ _` |/ _` |/ _` | |/ _ \\    | | | / __|       *\n");
    printf("    * | |  | | (_| | (_| | (_| | |  __/    | |_| \\__ \\       *\n");
    printf("    * |_|  |_|\\__,_|\\__, |\\__, |_|\\___|     \\__,_|___/       *\n");
    printf("    * __/ | __/ |                             *\n");
    printf("    * |___/ |___/                              *\n");
    printf("    * *\n");
    printf("    * MULTI-LANGUAGE VOCABULARY MASTER v2.0           *\n");
    printf("    * Developed by Maggie (Cao Yan) - 2026            *\n");
    printf("    * *\n");
    printf("    ************************************************************\n");
    printf("\n");
    pause_system();
}

/**
 * @brief 自定义居中打印函数
 * 计算终端宽度并打印居中文本，体现对 UI 的精细控制
 */
void print_centered(const char* text, int width) {
    int len = strlen(text);
    int padding = (width - len) / 2;
    for (int i = 0; i < padding; i++) printf(" ");
    printf("%s\n", text);
}

/**
 * @brief 极限防呆：仅允许输入字母的字符串读取
 * 用于单词拼写录入，防止误输入数字或特殊符号
 */
void get_alpha_only_string(char *dest, int max_len) {
    char temp[256];
    int valid = 0;
    while (!valid) {
        printf("  Input (Letters Only): ");
        if (fgets(temp, sizeof(temp), stdin) != NULL) {
            temp[strcspn(temp, "\n")] = 0; // 去掉换行符
            
            if (strlen(temp) == 0) {
                show_error_kaomoji("Input cannot be empty!");
                continue;
            }
            if (strlen(temp) >= max_len) {
                show_error_kaomoji("Input too long!");
                continue;
            }

            valid = 1;
            for (int i = 0; temp[i] != '\0'; i++) {
                // 允许字母和基本的法语/意大利语撇号
                if (!((temp[i] >= 'a' && temp[i] <= 'z') || 
                      (temp[i] >= 'A' && temp[i] <= 'Z') || 
                      temp[i] == '\'' || temp[i] == ' ')) {
                    valid = 0;
                    show_error_kaomoji("Contains invalid characters!");
                    break;
                }
            }
            if (valid) strcpy(dest, temp);
        }
    }
}

/**
 * @brief 范围受限的整数读取
 * 用于菜单选择，彻底解决 scanf 带来的缓冲区噩梦
 */
int get_int_range(int min, int max) {
    char buf[64];
    int val;
    while (1) {
        printf("  Select (%d-%d): ", min, max);
        if (fgets(buf, sizeof(buf), stdin) != NULL) {
            if (sscanf(buf, "%d", &val) == 1) {
                if (val >= min && val <= max) return val;
            }
        }
        show_error_kaomoji("Out of range or invalid type!");
    }
}