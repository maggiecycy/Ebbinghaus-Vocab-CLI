#ifndef BACKUP_H
#define BACKUP_H

/**
 * @brief 系统备份与回滚管理子菜单
 */
void show_backup_menu();

/**
 * @brief 创建当前词库的数据快照
 * @return 成功返回 1，失败返回 0
 */
int create_data_snapshot();

/**
 * @brief 列表显示所有已存在的备份文件
 */
void list_available_backups();

/**
 * @brief 执行数据回滚操作
 */
void perform_data_rollback();

/**
 * @brief 辅助函数：手动字节流拷贝
 * @param src 源文件路径
 * @param dest 目标文件路径
 * @return 拷贝的字节总数
 */
long manual_file_copy(const char *src, const char *dest);

#endif