#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "function.h"

#define DATA_FILE_NAME "campus_data.bin" // 数据保存的文件名

// 全局变量定义（所有模块共用，仅此一处）
Schedule schedules[MAX];
StudyRoom studyRooms[MAX];
Notice notices[MAX];
Grade grades[MAX];
Todo todos[MAX];
int scheduleCount = 0;
int studyRoomCount = 0;
int noticeCount = 0;
int gradeCount = 0;
int todoCount = 0;

// 程序启动时加载数据
void loadCampusData(void)
{
    FILE *file = fopen(DATA_FILE_NAME, "rb");
    if (file == NULL) {
        printf("未找到数据文件 %s，使用空数据。\n\n", DATA_FILE_NAME);
        return;
    }
    
    // 一定要按这个顺序读！和写的顺序完全一致，不然数据会乱
    if (fread(&scheduleCount, sizeof(scheduleCount), 1, file) != 1 ||
        scheduleCount < 0 || scheduleCount > MAX ||
        fread(schedules, sizeof(Schedule), scheduleCount, file) != (size_t)scheduleCount ||
        fread(&studyRoomCount, sizeof(studyRoomCount), 1, file) != 1 ||
        studyRoomCount < 0 || studyRoomCount > MAX ||
        fread(studyRooms, sizeof(StudyRoom), studyRoomCount, file) != (size_t)studyRoomCount ||
        fread(&noticeCount, sizeof(noticeCount), 1, file) != 1 ||
        noticeCount < 0 || noticeCount > MAX ||
        fread(notices, sizeof(Notice), noticeCount, file) != (size_t)noticeCount ||
        fread(&gradeCount, sizeof(gradeCount), 1, file) != 1 ||
        gradeCount < 0 || gradeCount > MAX ||
        fread(grades, sizeof(Grade), gradeCount, file) != (size_t)gradeCount ||
        fread(&todoCount, sizeof(todoCount), 1, file) != 1 ||
        todoCount < 0 || todoCount > MAX ||
        fread(todos, sizeof(Todo), todoCount, file) != (size_t)todoCount) {
        
        printf("数据文件读取失败，已忽略损坏数据。\n\n");
        // 重置所有计数器
        scheduleCount = studyRoomCount = noticeCount = gradeCount = todoCount = 0;
        fclose(file);
        return;
    }
    
    fclose(file);
    printf("已加载数据：课表 %d，自习室 %d，通知 %d，成绩 %d，待办 %d。\n\n",
           scheduleCount, studyRoomCount, noticeCount, gradeCount, todoCount);
}

// 程序退出时保存数据
void saveCampusData(void)
{
    FILE *file = fopen(DATA_FILE_NAME, "wb");
    if (file == NULL) {
        printf("无法创建数据文件 %s，数据未保存。\n\n", DATA_FILE_NAME);
        return;
    }
    
    // 按顺序写，和读的顺序完全一致
    if (fwrite(&scheduleCount, sizeof(scheduleCount), 1, file) != 1 ||
        fwrite(schedules, sizeof(Schedule), scheduleCount, file) != (size_t)scheduleCount ||
        fwrite(&studyRoomCount, sizeof(studyRoomCount), 1, file) != 1 ||
        fwrite(studyRooms, sizeof(StudyRoom), studyRoomCount, file) != (size_t)studyRoomCount ||
        fwrite(&noticeCount, sizeof(noticeCount), 1, file) != 1 ||
        fwrite(notices, sizeof(Notice), noticeCount, file) != (size_t)noticeCount ||
        fwrite(&gradeCount, sizeof(gradeCount), 1, file) != 1 ||
        fwrite(grades, sizeof(Grade), gradeCount, file) != (size_t)gradeCount ||
        fwrite(&todoCount, sizeof(todoCount), 1, file) != 1 ||
        fwrite(todos, sizeof(Todo), todoCount, file) != (size_t)todoCount) {
        
        printf("数据保存失败，请检查磁盘空间与权限。\n\n");
        fclose(file);
        return;
    }
    
    fclose(file);
    printf("已保存全部数据到 %s。\n\n", DATA_FILE_NAME);
}