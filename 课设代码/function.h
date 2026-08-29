#ifndef FUNCTION_H
#define FUNCTION_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX 100 // 最多存100条数据

// 解决Windows下二进制读写的内存对齐问题
#pragma pack(push, 1)

// 课表结构体
typedef struct {
    char courseName[64];
    char classroom[32];
    char teacher[32];
    char weekday[16];
    char period[16];
} Schedule;

// 自习室结构体
typedef struct {
    char area[32];
    char roomNumber[16];
    int availableSeats;
    char timeSlot[32];
} StudyRoom;

// 校园通知结构体
typedef struct {
    char title[64];
    char content[256];
    char publishTime[32];
} Notice;

// 成绩结构体
typedef struct {
    char courseName[64];
    float score;
    float credit;
    float gradePoint;
} Grade;

// 待办事项结构体
typedef struct {
    char content[256];
    char time[32];
    int completed; // 0=未完成 1=已完成
} Todo;

#pragma pack(pop) // 恢复默认对齐

// 全局变量声明（仅声明，定义在data.c中）
extern Schedule schedules[MAX];
extern StudyRoom studyRooms[MAX];
extern Notice notices[MAX];
extern Grade grades[MAX];
extern Todo todos[MAX];
extern int scheduleCount;
extern int studyRoomCount;
extern int noticeCount;
extern int gradeCount;
extern int todoCount;

// 工具函数声明
void clearInputBuffer(void);
void readLine(const char *prompt, char *buffer, int size);
int readInt(const char *prompt, int min, int max);
float readFloat(const char *prompt, float min, float max);
int compareIgnoreCase(const char *first, const char *second);
time_t parseDateTime(const char *timeString);

// 主程序函数声明
void displayMainMenu(void);
void displayGlobalStats(void);
void globalKeywordSearch(void);

// 功能模块入口声明
void manageSchedule(void);
void manageStudyRoom(void);
void showCampusNotice(void);
void manageGrades(void);
void manageTodoList(void);

// 数据读写函数声明
void loadCampusData(void);
void saveCampusData(void);

#endif /* FUNCTION_H */