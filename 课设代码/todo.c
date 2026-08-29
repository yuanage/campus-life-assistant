#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "function.h"

static void displayTodoMenu(void);
static void addTodo(void);
static void deleteTodo(void);
static void editTodo(void);
static void listAllTodos(void);
static void toggleTodoCompletion(void);
static void sortTodosByTime(void);
static void remindDueTodos(void);
static int compareTodoTime(const void *first, const void *second);

// 待办管理主入口
void manageTodoList(void)
{
    int menuChoice;
    do {
        displayTodoMenu();
        menuChoice = readInt("请输入选项：", 0, 7);
        
        switch (menuChoice) {
            case 1: addTodo(); break;
            case 2: deleteTodo(); break;
            case 3: editTodo(); break;
            case 4: listAllTodos(); break;
            case 5: toggleTodoCompletion(); break;
            case 6: sortTodosByTime(); break;
            case 7: remindDueTodos(); break;
            case 0: printf("返回主菜单。\n\n"); break;
            default: printf("请输入 0-7 之间的数字。\n\n"); break;
        }
    } while (menuChoice != 0);
}

// 显示待办管理菜单
static void displayTodoMenu(void)
{
    printf("\n========================================\n");
    printf(" 待办管理\n");
    printf("========================================\n");
    printf(" 1. 添加待办\n");
    printf(" 2. 删除待办\n");
    printf(" 3. 修改待办\n");
    printf(" 4. 查询所有待办\n");
    printf(" 5. 标记完成/未完成\n");
    printf(" 6. 按时间排序\n");
    printf(" 7. 到期提醒\n");
    printf(" 0. 返回主菜单\n");
    printf("----------------------------------------\n");
}

// 添加待办
void addTodo(void)
{
    if (todoCount >= MAX) {
        printf("待办任务已达上限，无法添加更多。\n\n");
        return;
    }
    
    Todo newTodo;
    readLine("请输入待办内容：", newTodo.content, sizeof(newTodo.content));
    readLine("请输入到期时间（格式 YYYY-MM-DD HH:MM）：", newTodo.time, sizeof(newTodo.time));
    
    // 检查必填项
    if (newTodo.content[0] == '\0' || newTodo.time[0] == '\0') {
        printf("内容和时间不能为空，添加失败。\n\n");
        return;
    }
    
    // 验证时间格式
    if (parseDateTime(newTodo.time) == (time_t)-1) {
        printf("时间格式不正确，请使用 YYYY-MM-DD HH:MM。\n\n");
        return;
    }
    
    newTodo.completed = 0; // 默认未完成
    todos[todoCount++] = newTodo;
    printf("待办添加成功，当前任务数：%d。\n\n", todoCount);
}

// 删除待办
void deleteTodo(void)
{
    if (todoCount == 0) {
        printf("当前没有待办可删除。\n\n");
        return;
    }
    
    listAllTodos();
    int index = readInt("请输入要删除的待办编号：", 1, todoCount) - 1;
    int confirm = readInt("确认删除该待办吗？1=是 0=否：", 0, 1);
    
    if (confirm != 1) {
        printf("已取消删除。\n\n");
        return;
    }
    
    // 数组前移
    for (int i = index; i < todoCount - 1; i++) {
        todos[i] = todos[i + 1];
    }
    todoCount--;
    
    printf("删除成功，当前待办数：%d。\n\n", todoCount);
}

// 修改待办
void editTodo(void)
{
    if (todoCount == 0) {
        printf("当前没有待办可修改。\n\n");
        return;
    }
    
    listAllTodos();
    int index = readInt("请输入要修改的待办编号：", 1, todoCount) - 1;
    Todo *item = &todos[index];
    Todo backup = *item; // 备份
    char buffer[256];
    
    printf("当前内容：%s\n", item->content);
    readLine("新的内容（回车保留）：", buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        strncpy(item->content, buffer, sizeof(item->content) - 1);
        item->content[sizeof(item->content) - 1] = '\0';
    }
    
    printf("当前到期时间：%s\n", item->time);
    readLine("新的到期时间（回车保留）：", buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        if (parseDateTime(buffer) == (time_t)-1) {
            printf("时间格式不正确，修改失败。\n\n");
            *item = backup;
            return;
        }
        strncpy(item->time, buffer, sizeof(item->time) - 1);
        item->time[sizeof(item->time) - 1] = '\0';
    }
    
    // 检查必填项
    if (item->content[0] == '\0') {
        printf("内容不能为空，修改失败。\n\n");
        *item = backup;
        return;
    }
    
    printf("待办修改成功。\n\n");
}

// 显示所有待办
void listAllTodos(void)
{
    if (todoCount == 0) {
        printf("当前没有待办任务。\n\n");
        return;
    }
    
    printf("\n==================== 待办列表 ====================\n");
    printf("编号 状态   到期时间           内容\n");
    printf("-----------------------------------------------------------\n");
    for (int i = 0; i < todoCount; i++) {
        printf("%-4d %-6s %-18s %s\n",
               i + 1,
               todos[i].completed ? "已完成" : "未完成",
               todos[i].time,
               todos[i].content);
    }
    printf("=======================================================\n\n");
}

// 切换待办完成状态
void toggleTodoCompletion(void)
{
    if (todoCount == 0) {
        printf("当前没有待办可标记。\n\n");
        return;
    }
    
    listAllTodos();
    int index = readInt("请输入要标记的待办编号：", 1, todoCount) - 1;
    int newStatus = readInt("请输入状态：1=已完成 0=未完成：", 0, 1);
    
    todos[index].completed = newStatus;
    printf("状态已更新为：%s。\n\n", newStatus ? "已完成" : "未完成");
}

// 比较待办时间（用于排序）
static int compareTodoTime(const void *first, const void *second)
{
    const Todo *left = first;
    const Todo *right = second;
    return strcmp(left->time, right->time);
}

// 按到期时间排序待办
void sortTodosByTime(void)
{
    if (todoCount == 0) {
        printf("当前没有待办可排序。\n\n");
        return;
    }
    
    qsort(todos, todoCount, sizeof(Todo), compareTodoTime);
    printf("已按到期时间排序。\n\n");
}

// 到期提醒
void remindDueTodos(void)
{
    if (todoCount == 0) {
        printf("当前没有待办任务。\n\n");
        return;
    }
    
    time_t now = time(NULL);
    time_t soonLimit = now + 24 * 60 * 60; // 24小时内
    int found = 0;
    
    printf("\n==================== 到期提醒 ====================\n");
    for (int i = 0; i < todoCount; i++) {
        time_t dueTime = parseDateTime(todos[i].time);
        if (dueTime == (time_t)-1) {
            continue;
        }
        
        if (dueTime < now) {
            printf("%d. [已过期] %s (%s)\n", i + 1, todos[i].content, todos[i].time);
            found = 1;
        } else if (dueTime <= soonLimit) {
            printf("%d. [即将到期] %s (%s)\n", i + 1, todos[i].content, todos[i].time);
            found = 1;
        }
    }
    
    if (!found) {
        printf("暂无即将到期或已过期的待办。\n");
    }
    printf("=======================================================\n\n");
}