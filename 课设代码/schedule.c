#include <stdio.h>
#include <string.h>
#include "function.h"

static void displayScheduleMenu(void);
static int checkScheduleConflict(const char *weekday, const char *period, int excludeIndex);
static void addSchedule(void);
static void deleteSchedule(void);
static void editSchedule(void);
static void listAllSchedules(void);
static void queryScheduleByWeekday(void);

// 课表管理主入口
void manageSchedule(void)
{
    int menuChoice;
    do {
        displayScheduleMenu();
        menuChoice = readInt("请输入选项：", 0, 6);
        
        switch (menuChoice) {
            case 1: addSchedule(); break;
            case 2: deleteSchedule(); break;
            case 3: editSchedule(); break;
            case 4: listAllSchedules(); break;
            case 5: queryScheduleByWeekday(); break;
            case 6: printf("\n[说明] 添加或修改课表时会自动检查时间冲突。\n\n"); break;
            case 0: printf("返回主菜单。\n\n"); break;
            default: printf("请输入 0-6 之间的数字。\n\n"); break;
        }
    } while (menuChoice != 0);
}

// 显示课表管理菜单
static void displayScheduleMenu(void)
{
    printf("\n========================================\n");
    printf(" 课表管理\n");
    printf("========================================\n");
    printf(" 1. 添加课表\n");
    printf(" 2. 删除课表\n");
    printf(" 3. 修改课表\n");
    printf(" 4. 查询所有课表\n");
    printf(" 5. 按星期查询\n");
    printf(" 6. 时间冲突说明\n");
    printf(" 0. 返回主菜单\n");
    printf("----------------------------------------\n");
}

// 检查课表时间冲突
static int checkScheduleConflict(const char *weekday, const char *period, int excludeIndex)
{
    for (int i = 0; i < scheduleCount; i++) {
        if (i == excludeIndex) {
            continue; // 修改时排除自己
        }
        if (compareIgnoreCase(schedules[i].weekday, weekday) == 0 &&
            compareIgnoreCase(schedules[i].period, period) == 0) {
            return i; // 返回冲突的课表索引
        }
    }
    return -1; // 无冲突
}

// 添加课表
static void addSchedule(void)
{
    if (scheduleCount >= MAX) {
        printf("课表记录已达上限，无法添加更多。\n\n");
        return;
    }
    
    Schedule newSchedule;
    readLine("请输入课程名：", newSchedule.courseName, sizeof(newSchedule.courseName));
    readLine("请输入教室：", newSchedule.classroom, sizeof(newSchedule.classroom));
    readLine("请输入教师：", newSchedule.teacher, sizeof(newSchedule.teacher));
    readLine("请输入星期（如 星期一）：", newSchedule.weekday, sizeof(newSchedule.weekday));
    readLine("请输入节次（如 1-2 节）：", newSchedule.period, sizeof(newSchedule.period));
    
    // 检查必填项
    if (newSchedule.courseName[0] == '\0' ||
        newSchedule.weekday[0] == '\0' ||
        newSchedule.period[0] == '\0') {
        printf("课程名、星期和节次为必填项，添加失败。\n\n");
        return;
    }
    
    // 检查时间冲突
    int conflictIndex = checkScheduleConflict(newSchedule.weekday, newSchedule.period, -1);
    if (conflictIndex >= 0) {
        printf("添加失败：与已有课表记录冲突。\n");
        printf("冲突记录：%s，星期：%s，节次：%s\n\n",
               schedules[conflictIndex].courseName,
               schedules[conflictIndex].weekday,
               schedules[conflictIndex].period);
        return;
    }
    
    schedules[scheduleCount++] = newSchedule;
    printf("课表添加成功，当前记录数：%d。\n\n", scheduleCount);
}

// 删除课表
static void deleteSchedule(void)
{
    if (scheduleCount == 0) {
        printf("当前没有课表记录可删除。\n\n");
        return;
    }
    
    listAllSchedules();
    int index = readInt("请输入要删除的课表编号：", 1, scheduleCount) - 1;
    int confirm = readInt("确认删除这条课表吗？1=是 0=否：", 0, 1);
    
    if (confirm != 1) {
        printf("已取消删除。\n\n");
        return;
    }
    
    // 数组前移覆盖要删除的元素
    for (int i = index; i < scheduleCount - 1; i++) {
        schedules[i] = schedules[i + 1];
    }
    scheduleCount--;
    
    printf("删除成功，当前课表记录数：%d。\n\n", scheduleCount);
}

// 修改课表
static void editSchedule(void)
{
    if (scheduleCount == 0) {
        printf("当前没有课表记录可修改。\n\n");
        return;
    }
    
    listAllSchedules();
    int index = readInt("请输入要修改的课表编号：", 1, scheduleCount) - 1;
    Schedule *item = &schedules[index];
    Schedule backup = *item; // 备份，修改失败时恢复
    char buffer[128];
    
    printf("当前课程名：%s\n", item->courseName);
    readLine("新的课程名（回车保留）：", buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        strncpy(item->courseName, buffer, sizeof(item->courseName) - 1);
        item->courseName[sizeof(item->courseName) - 1] = '\0';
    }
    
    printf("当前教室：%s\n", item->classroom);
    readLine("新的教室（回车保留）：", buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        strncpy(item->classroom, buffer, sizeof(item->classroom) - 1);
        item->classroom[sizeof(item->classroom) - 1] = '\0';
    }
    
    printf("当前教师：%s\n", item->teacher);
    readLine("新的教师（回车保留）：", buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        strncpy(item->teacher, buffer, sizeof(item->teacher) - 1);
        item->teacher[sizeof(item->teacher) - 1] = '\0';
    }
    
    printf("当前星期：%s\n", item->weekday);
    readLine("新的星期（回车保留）：", buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        strncpy(item->weekday, buffer, sizeof(item->weekday) - 1);
        item->weekday[sizeof(item->weekday) - 1] = '\0';
    }
    
    printf("当前节次：%s\n", item->period);
    readLine("新的节次（回车保留）：", buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        strncpy(item->period, buffer, sizeof(item->period) - 1);
        item->period[sizeof(item->period) - 1] = '\0';
    }
    
    // 检查必填项
    if (item->courseName[0] == '\0' ||
        item->weekday[0] == '\0' ||
        item->period[0] == '\0') {
        printf("课程名、星期和节次不能为空，修改失败。\n\n");
        *item = backup; // 恢复备份
        return;
    }
    
    // 检查修改后的时间冲突
    int conflictIndex = checkScheduleConflict(item->weekday, item->period, index);
    if (conflictIndex >= 0) {
        printf("修改失败：存在时间冲突。\n");
        printf("冲突记录：%s，星期：%s，节次：%s\n\n",
               schedules[conflictIndex].courseName,
               schedules[conflictIndex].weekday,
               schedules[conflictIndex].period);
        *item = backup; // 恢复备份
        return;
    }
    
    printf("修改成功。\n\n");
}

// 显示所有课表
static void listAllSchedules(void)
{
    if (scheduleCount == 0) {
        printf("当前没有课表记录。\n\n");
        return;
    }
    
    printf("\n==================== 所有课表 ====================\n");
    printf("编号 课程名               教室     教师     星期    节次\n");
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < scheduleCount; i++) {
        printf("%-4d %-20s %-8s %-8s %-6s %-6s\n",
               i + 1,
               schedules[i].courseName,
               schedules[i].classroom,
               schedules[i].teacher,
               schedules[i].weekday,
               schedules[i].period);
    }
    printf("=======================================================\n\n");
}

// 按星期查询课表
static void queryScheduleByWeekday(void)
{
    if (scheduleCount == 0) {
        printf("当前没有课表记录。\n\n");
        return;
    }
    
    char weekday[16];
    readLine("请输入查询星期（如 星期一）：", weekday, sizeof(weekday));
    if (weekday[0] == '\0') {
        printf("星期不能为空。\n\n");
        return;
    }
    
    printf("\n================== %s 的课表 ==================\n", weekday);
    printf("编号 课程名               教室     教师     节次\n");
    printf("------------------------------------------------------\n");
    
    int found = 0;
    for (int i = 0; i < scheduleCount; i++) {
        if (compareIgnoreCase(schedules[i].weekday, weekday) == 0) {
            printf("%-4d %-20s %-8s %-8s %-6s\n",
                   i + 1,
                   schedules[i].courseName,
                   schedules[i].classroom,
                   schedules[i].teacher,
                   schedules[i].period);
            found = 1;
        }
    }
    
    if (!found) {
        printf("未找到该星期的课表。\n");
    }
    printf("=======================================================\n\n");
}