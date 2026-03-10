#ifndef EXPORT_H
#define EXPORT_H

// 导出与导入模块的二级菜单
void show_export_menu();

// 核心业务函数
void export_to_csv();
void import_from_csv();

// 内部辅助函数声明（暴露给测试模块或高级调用）
int parse_csv_line(char *line, char fields[][256], int max_fields);

#endif