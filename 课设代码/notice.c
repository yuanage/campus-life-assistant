#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "function.h"

static void displayNoticeMenu(void);
static void addNotice(void);
static void deleteNotice(void);
static void editNotice(void);
static void listAllNotices(void);
static void sortNoticeByPublishTime(void);
static void searchNoticeByKeyword(void);
static int comparePublishTime(const void *first, const void *second);
static int titleOrContentContainsKeyword(const Notice *item, const char *keyword);

// 校园通知管理主入口
void showCampusNotice(void)
{
    int menuChoice;
    do {
        displayNoticeMenu();
        menuChoice = readInt("请输入选项：", 0, 6);
        
        switch (menuChoice) {
            case 1: addNotice(); break;
            case 2: deleteNotice(); break;
            case 3: editNotice(); break;
            case 4: listAllNotices(); break;
            case 5: sortNoticeByPublishTime(); break;
            case 6: searchNoticeByKeyword(); break;
            case 0: printf("返回主菜单。\n\n"); break;
            default: printf("请输入 0-6 之间的数字。\n\n"); break;
        }
    } while (menuChoice != 0);
}

// 显示通知管理菜单
static void displayNoticeMenu(void)
{
    printf("\n========================================\n");
    printf(" 校园通知管理\n");
    printf("========================================\n");
    printf(" 1. 添加通知\n");
    printf(" 2. 删除通知\n");
    printf(" 3. 修改通知\n");
    printf(" 4. 查询所有通知\n");
    printf(" 5. 按发布时间排序\n");
    printf(" 6. 关键词模糊搜索\n");
    printf(" 0. 返回主菜单\n");
    printf("----------------------------------------\n");
}

// 添加通知
void addNotice(void)
{
    if (noticeCount >= MAX) {
        printf("通知记录已达上限，无法添加更多。\n\n");
        return;
    }
    
    Notice newNotice;
    readLine("请输入通知标题：", newNotice.title, sizeof(newNotice.title));
    readLine("请输入通知内容：", newNotice.content, sizeof(newNotice.content));
    readLine("请输入发布时间（建议格式 YYYY-MM-DD HH:MM）：", newNotice.publishTime, sizeof(newNotice.publishTime));
    
    // 检查必填项
    if (newNotice.title[0] == '\0' ||
        newNotice.content[0] == '\0' ||
        newNotice.publishTime[0] == '\0') {
        printf("标题、内容和发布时间为必填项，添加失败。\n\n");
        return;
    }
    
    notices[noticeCount++] = newNotice;
    printf("通知添加成功。当前通知数：%d。\n\n", noticeCount);
}

// 删除通知
void deleteNotice(void)
{
    if (noticeCount == 0) {
        printf("当前没有通知可删除。\n\n");
        return;
    }
    
    listAllNotices();
    int index = readInt("请输入要删除的通知编号：", 1, noticeCount) - 1;
    int confirm = readInt("确认删除该通知吗？1=是 0=否：", 0, 1);
    
    if (confirm != 1) {
        printf("已取消删除。\n\n");
        return;
    }
    
    // 数组前移
    for (int i = index; i < noticeCount - 1; i++) {
        notices[i] = notices[i + 1];
    }
    noticeCount--;
    
    printf("删除成功，当前通知数：%d。\n\n", noticeCount);
}

// 修改通知
void editNotice(void)
{
    if (noticeCount == 0) {
        printf("当前没有通知可修改。\n\n");
        return;
    }
    
    listAllNotices();
    int index = readInt("请输入要修改的通知编号：", 1, noticeCount) - 1;
    Notice *notice = &notices[index];
    Notice backup = *notice; // 备份
    char buffer[256];
    
    printf("当前标题：%s\n", notice->title);
    readLine("新的标题（回车保留）：", buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        strncpy(notice->title, buffer, sizeof(notice->title) - 1);
        notice->title[sizeof(notice->title) - 1] = '\0';
    }
    
    printf("当前内容：%s\n", notice->content);
    readLine("新的内容（回车保留）：", buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        strncpy(notice->content, buffer, sizeof(notice->content) - 1);
        notice->content[sizeof(notice->content) - 1] = '\0';
    }
    
    printf("当前发布时间：%s\n", notice->publishTime);
    readLine("新的发布时间（回车保留）：", buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        strncpy(notice->publishTime, buffer, sizeof(notice->publishTime) - 1);
        notice->publishTime[sizeof(notice->publishTime) - 1] = '\0';
    }
    
    // 检查必填项
    if (notice->title[0] == '\0' || notice->content[0] == '\0') {
        printf("标题和内容不能为空，修改失败。\n\n");
        *notice = backup;
        return;
    }
    
    printf("通知修改成功。\n\n");
}

// 显示所有通知
void listAllNotices(void)
{
    if (noticeCount == 0) {
        printf("当前没有通知。\n\n");
        return;
    }
    
    printf("\n==================== 校园通知 ====================\n");
    printf("编号 标题                       发布时间\n");
    printf("-----------------------------------------------------------\n");
    for (int i = 0; i < noticeCount; i++) {
        printf("%-4d %-25s %s\n",
               i + 1,
               notices[i].title,
               notices[i].publishTime);
    }
    printf("=======================================================\n\n");
}

// 比较发布时间（用于排序）
static int comparePublishTime(const void *first, const void *second)
{
    const Notice *left = first;
    const Notice *right = second;
    return strcmp(left->publishTime, right->publishTime);
}

// 按发布时间排序通知
void sortNoticeByPublishTime(void)
{
    if (noticeCount == 0) {
        printf("当前没有通知可排序。\n\n");
        return;
    }
    
    qsort(notices, noticeCount, sizeof(Notice), comparePublishTime);
    printf("已按发布时间排序。\n\n");
}

// 检查标题或内容是否包含关键词（忽略大小写）
static int titleOrContentContainsKeyword(const Notice *item, const char *keyword)
{
    char titleLower[256];
    char contentLower[256];
    char keywordLower[64];
    
    // 全部转成小写比较
    strncpy(titleLower, item->title, sizeof(titleLower) - 1);
    strncpy(contentLower, item->content, sizeof(contentLower) - 1);
    strncpy(keywordLower, keyword, sizeof(keywordLower) - 1);
    
    titleLower[sizeof(titleLower) - 1] = '\0';
    contentLower[sizeof(contentLower) - 1] = '\0';
    keywordLower[sizeof(keywordLower) - 1] = '\0';
    
    for (char *p = titleLower; *p; p++) {
        *p = (char)tolower((unsigned char)*p);
    }
    for (char *p = contentLower; *p; p++) {
        *p = (char)tolower((unsigned char)*p);
    }
    for (char *p = keywordLower; *p; p++) {
        *p = (char)tolower((unsigned char)*p);
    }
    
    return strstr(titleLower, keywordLower) != NULL || strstr(contentLower, keywordLower) != NULL;
}

// 按关键词搜索通知
void searchNoticeByKeyword(void)
{
    if (noticeCount == 0) {
        printf("当前没有通知可搜索。\n\n");
        return;
    }
    
    char keyword[64];
    readLine("请输入关键词：", keyword, sizeof(keyword));
    if (keyword[0] == '\0') {
        printf("关键词不能为空。\n\n");
        return;
    }
    
    printf("\n=============== 搜索结果 ===============\n");
    printf("编号 标题                       发布时间\n");
    printf("-----------------------------------------------------------\n");
    
    int found = 0;
    for (int i = 0; i < noticeCount; i++) {
        if (titleOrContentContainsKeyword(&notices[i], keyword)) {
            printf("%-4d %-25s %s\n",
                   i + 1,
                   notices[i].title,
                   notices[i].publishTime);
            found = 1;
        }
    }
    
    if (!found) {
        printf("未找到匹配关键词的通知。\n");
    }
    printf("=======================================================\n\n");
}