#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "function.h"

// 显示主菜单
void displayMainMenu(void)
{
    printf("========================================\n");
    printf(" 一师校园学习生活助手 主菜单\n");
    printf("========================================\n");
    printf(" 1. 课表管理\n");
    printf(" 2. 自习室管理\n");
    printf(" 3. 校园通知\n");
    printf(" 4. 成绩管理\n");
    printf(" 5. 待办管理\n");
    printf(" 6. 全局数据统计大屏\n");
    printf(" 7. 全局关键词搜索\n");
    printf(" 0. 退出\n");
    printf("----------------------------------------\n");
    printf(" 请选择操作（0-7）：");
}

// 全局数据统计大屏
void displayGlobalStats(void)
{
    printf("\n=====================================\n");
    printf("     全局数据统计大屏\n");
    printf("=====================================\n");
    
    // 课表统计
    printf("📅 课表管理：%d 条记录\n", scheduleCount);
    
    // 自习室统计
    int totalSeats = 0;
    for (int i = 0; i < studyRoomCount; i++) {
        totalSeats += studyRooms[i].availableSeats;
    }
    printf("🏫 自习室管理：%d 个自习室，总可用座位 %d\n", studyRoomCount, totalSeats);
    
    // 通知统计
    printf("📢 校园通知：%d 条通知\n", noticeCount);
    
    // 成绩统计
    if (gradeCount > 0) {
        float totalScore = 0, totalGPA = 0;
        for (int i = 0; i < gradeCount; i++) {
            totalScore += grades[i].score;
            totalGPA += grades[i].gradePoint;
        }
        printf("📊 成绩管理：%d 门课程，平均分 %.2f，平均绩点 %.2f\n",
               gradeCount, totalScore / gradeCount, totalGPA / gradeCount);
    } else {
        printf("📊 成绩管理：0 门课程\n");
    }
    
    // 待办统计
    int completed = 0;
    for (int i = 0; i < todoCount; i++) {
        if (todos[i].completed) completed++;
    }
    printf("✅ 待办管理：%d 个待办，已完成 %d，未完成 %d\n",
           todoCount, completed, todoCount - completed);
    
    printf("=====================================\n\n");
}

// 全局关键词搜索
void globalKeywordSearch(void)
{
    char keyword[64];
    readLine("请输入搜索关键词：", keyword, sizeof(keyword));
    if (keyword[0] == '\0') {
        printf("关键词不能为空。\n\n");
        return;
    }
    
    printf("\n=====================================\n");
    printf("     全局关键词搜索结果\n");
    printf("=====================================\n");
    printf("关键词：%s\n\n", keyword);
    
    int found = 0;
    
    // 搜索课表
    printf("📅 课表管理：\n");
    for (int i = 0; i < scheduleCount; i++) {
        if (strstr(schedules[i].courseName, keyword) ||
            strstr(schedules[i].classroom, keyword) ||
            strstr(schedules[i].teacher, keyword) ||
            strstr(schedules[i].weekday, keyword) ||
            strstr(schedules[i].period, keyword)) {
            printf("  %d. %s | %s | %s | %s | %s\n",
                   i + 1, schedules[i].courseName, schedules[i].classroom,
                   schedules[i].teacher, schedules[i].weekday, schedules[i].period);
            found = 1;
        }
    }
    if (!found) printf("  无匹配记录\n");
    printf("\n");
    
    // 搜索自习室
    found = 0;
    printf("🏫 自习室管理：\n");
    for (int i = 0; i < studyRoomCount; i++) {
        if (strstr(studyRooms[i].area, keyword) ||
            strstr(studyRooms[i].roomNumber, keyword) ||
            strstr(studyRooms[i].timeSlot, keyword)) {
            printf("  %d. %s | %s | %d 座位 | %s\n",
                   i + 1, studyRooms[i].area, studyRooms[i].roomNumber,
                   studyRooms[i].availableSeats, studyRooms[i].timeSlot);
            found = 1;
        }
    }
    if (!found) printf("  无匹配记录\n");
    printf("\n");
    
    // 搜索通知
    found = 0;
    printf("📢 校园通知：\n");
    for (int i = 0; i < noticeCount; i++) {
        if (strstr(notices[i].title, keyword) ||
            strstr(notices[i].content, keyword) ||
            strstr(notices[i].publishTime, keyword)) {
            printf("  %d. %s | %s | %s\n",
                   i + 1, notices[i].title, notices[i].content, notices[i].publishTime);
            found = 1;
        }
    }
    if (!found) printf("  无匹配记录\n");
    printf("\n");
    
    // 搜索成绩
    found = 0;
    printf("📊 成绩管理：\n");
    for (int i = 0; i < gradeCount; i++) {
        char scoreStr[16], creditStr[16], gpaStr[16];
        sprintf(scoreStr, "%.2f", grades[i].score);
        sprintf(creditStr, "%.2f", grades[i].credit);
        sprintf(gpaStr, "%.2f", grades[i].gradePoint);
        if (strstr(grades[i].courseName, keyword) ||
            strstr(scoreStr, keyword) ||
            strstr(creditStr, keyword) ||
            strstr(gpaStr, keyword)) {
            printf("  %d. %s | 分数 %.2f | 学分 %.2f | 绩点 %.2f\n",
                   i + 1, grades[i].courseName, grades[i].score,
                   grades[i].credit, grades[i].gradePoint);
            found = 1;
        }
    }
    if (!found) printf("  无匹配记录\n");
    printf("\n");
    
    // 搜索待办
    found = 0;
    printf("✅ 待办管理：\n");
    for (int i = 0; i < todoCount; i++) {
        if (strstr(todos[i].content, keyword) ||
            strstr(todos[i].time, keyword)) {
            printf("  %d. %s | %s | %s\n",
                   i + 1, todos[i].content, todos[i].time,
                   todos[i].completed ? "已完成" : "未完成");
            found = 1;
        }
    }
    if (!found) printf("  无匹配记录\n");
    
    printf("=====================================\n\n");
}

// 程序主入口
int main(void)
{
    system("chcp 65001 > nul"); // 解决中文乱码
    loadCampusData(); // 启动时加载数据
    
    int choice = -1;
    while (choice != 0) {
        displayMainMenu();
        choice = readInt("请输入选项：", 0, 7);
        
        switch (choice) {
            case 1: manageSchedule(); break;
            case 2: manageStudyRoom(); break;
            case 3: showCampusNotice(); break;
            case 4: manageGrades(); break;
            case 5: manageTodoList(); break;
            case 6: displayGlobalStats(); break;
            case 7: globalKeywordSearch(); break;
            case 0:
                saveCampusData(); // 退出时保存数据
                printf("正在退出，一师校园学习生活助手已关闭。\n");
                break;
            default:
                printf("请选择 0-7 之间的选项。\n\n");
                break;
        }
    }
    return 0;
}