#ifndef USER_H
#define USER_H

// 存储当前登录用户的用户名，用于后续加载专属词库
extern char current_username[50];

/**
 * @struct User
 * @brief 用户账户结构体
 */
typedef struct {
    char username[50];
    char password[50];
    long last_login;
} User;

// 用户系统核心函数
void start_user_system();
int login_user();
void register_user();
void get_masked_password(char *pwd, int max_len);
int is_user_exist(const char *username);

#endif