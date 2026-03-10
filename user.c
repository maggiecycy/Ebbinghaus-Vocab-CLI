#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <termios.h> // macOS/Linux 终端控制，用于密码掩码
#include <unistd.h>
#include "user.h"
#include "utils.h"

// 定义全局变量，记录当前在线的用户
char current_username[50] = "default";

/**
 * @brief 密码星号掩码输入函数 (Mac/Linux 专属底层控制)
 * @param pwd 存储密码的字符数组
 * @param max_len 密码最大长度
 */
void get_masked_password(char *pwd, int max_len) {
    struct termios oldt, newt;
    int i = 0;
    int c;

    // 获取终端当前设置并关闭回显(ECHO)和规范模式(ICANON)
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    while (1) {
        c = getchar();
        if (c == '\n' || c == EOF) {
            pwd[i] = '\0';
            break;
        } else if (c == 127 || c == 8) { // 处理退格键 (Mac 主要是 127)
            if (i > 0) {
                i--;
                printf("\b \b"); // 在屏幕上擦除一个星号
            }
        } else if (i < max_len - 1) {
            pwd[i++] = (char)c;
            printf("*"); // 打印星号掩码
        }
    }

    // 恢复终端原始设置
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    printf("\n");
}

/**
 * @brief 检查用户名是否已经被注册
 * @return 1 表示已存在，0 表示不存在
 */
int is_user_exist(const char *username) {
    FILE *fp = fopen("users.txt", "r");
    if (fp == NULL) return 0; // 文件不存在说明还没人注册过

    User temp;
    while (fscanf(fp, "%49s %49s %ld", temp.username, temp.password, &temp.last_login) == 3) {
        if (strcmp(temp.username, username) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

/**
 * @brief 注册新用户
 */
void register_user() {
    User newUser;
    printf("\n    --- [ User Registration ] ---\n");
    
    while (1) {
        printf("    Choose a Username (no spaces): ");
        scanf("%49s", newUser.username);
        while(getchar() != '\n'); // 清理缓冲区

        if (is_user_exist(newUser.username)) {
            show_error_kaomoji("Username already exists! Try another.");
        } else {
            break;
        }
    }

    printf("    Set a Password: ");
    get_masked_password(newUser.password, 50);

    newUser.last_login = time(NULL);

    // 追加写入到 users.txt
    FILE *fp = fopen("users.txt", "a");
    if (fp == NULL) {
        show_error_kaomoji("System Error: Cannot save user data.");
        return;
    }
    fprintf(fp, "%s %s %ld\n", newUser.username, newUser.password, newUser.last_login);
    fclose(fp);

    show_success_kaomoji("Registration Successful! Please login.");
}

/**
 * @brief 用户登录验证
 * @return 1 登录成功，0 登录失败
 */
int login_user() {
    char input_user[50];
    char input_pwd[50];

    printf("\n    --- [ User Login ] ---\n");
    printf("    Username: ");
    scanf("%49s", input_user);
    while(getchar() != '\n');

    printf("    Password: ");
    get_masked_password(input_pwd, 50);

    FILE *fp = fopen("users.txt", "r");
    if (fp == NULL) {
        show_error_kaomoji("No users found. Please register first!");
        return 0;
    }

    User temp;
    int matched = 0;
    while (fscanf(fp, "%49s %49s %ld", temp.username, temp.password, &temp.last_login) == 3) {
        if (strcmp(temp.username, input_user) == 0 && strcmp(temp.password, input_pwd) == 0) {
            matched = 1;
            strcpy(current_username, input_user); // 记录当前登录用户
            break;
        }
    }
    fclose(fp);

    if (matched) {
        printf("\n    Welcome back, %s!\n", current_username);
        return 1;
    } else {
        show_error_kaomoji("Incorrect username or password.");
        return 0;
    }
}

/**
 * @brief 用户系统入口菜单
 * 程序启动时必须先通过此菜单，成功登录后才进入词库主界面
 */
void start_user_system() {
    int choice;
    int logged_in = 0;

    while (!logged_in) {
        clear_screen();
        printf("\n");
        printf("    ╔══════════════════════════════════════════════╗\n");
        printf("    ║         VOCABULARY SYSTEM LOGIN PORTAL       ║\n");
        printf("    ╠══════════════════════════════════════════════╣\n");
        printf("    ║   [1] Login to Existing Account              ║\n");
        printf("    ║   [2] Register New Account                   ║\n");
        printf("    ╠══════════════════════════════════════════════╣\n");
        printf("    ║   [0] Exit Application                       ║\n");
        printf("    ╚══════════════════════════════════════════════╝\n\n");
        
        printf("    Your choice: ");
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n');
            continue;
        }
        while(getchar() != '\n');

        switch (choice) {
            case 1:
                logged_in = login_user();
                if (logged_in) pause_system();
                else pause_system();
                break;
            case 2:
                register_user();
                pause_system();
                break;
            case 0:
                printf("\nExiting system... Goodbye!\n");
                exit(0);
            default:
                show_error_kaomoji("Invalid choice!");
                pause_system();
                break;
        }
    }
}