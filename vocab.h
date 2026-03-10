#ifndef VOCAB_H
#define VOCAB_H

/**
 * @struct WordNode
 * @brief 双向链表节点：用于存储单个词汇的所有数据
 */
typedef struct WordNode {
    int id;                     // 单词唯一编号
    char word[50];              // 单词拼写
    char meaning[200];          // 释义 
    char language[20];          // 【新增】语种标签 (例如: FR, DE, IT, EN)

    int review_count;           // 总复习次数
    int correct_count;          // 正确次数
    int wrong_count;            // 错误次数

    long last_review;           // 上次复习时间戳
    long next_review;           // 下次复习时间戳

    struct WordNode *prev;      // 指向前一个单词节点
    struct WordNode *next;      // 指向后一个单词节点
} WordNode;

/* 全局链表头尾指针与计数器 */
extern WordNode *head;
extern WordNode *tail;
extern int word_count;
extern int max_id;

/* 核心业务函数声明 */
void add_word();
void list_words();
void delete_word();
void search_word();
void modify_word();             // 修改功能

/* 文件与内存管理函数声明 */
void load_words();
void save_words();
void free_all_words();          // 退出程序前释放动态内存

/* 算法函数声明 */
long calculate_next_review(int review_count);

/* 排序与高级查询函数声明 */
// --- 排序相关 ---
void sort_words_menu();          // 排序子菜单入口
void sort_by_id(int ascending);  // 按ID排序
void sort_by_accuracy(int ascending); // 按正确率排序
void sort_by_word_alpha();       // 按字母顺序排序

// --- 搜索与过滤相关 ---
void search_word_menu();         // 【新增】搜索二级菜单总入口
void basic_search();             // 【新增】原有的按单词拼写搜索
void search_by_id();             // 【新增】按ID精准搜索
void filter_by_language();       // 【新增】按语种分类筛选
void advanced_combination_filter(); // 【新增】多维度组合高级查询

// 底层算法逻辑 (供上述菜单调用)
void filter_by_high_error_rate(double threshold, const char* lang);

#endif