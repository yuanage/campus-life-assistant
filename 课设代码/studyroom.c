#include <stdio.h>
#include <string.h>
#include "function.h"

static void displayStudyRoomMenu(void);
static void displayStudyRoomList(const char *title, int filterIndex, const char *filterValue);
static void addStudyRoom(void);
static void listAllStudyRooms(void);
static void filterStudyRoomsByArea(void);
static void filterStudyRoomsByTimeSlot(void);
static void reserveStudyRoomSeat(void);
static void deleteStudyRoom(void);

// 自习室管理主入口
void manageStudyRoom(void)
{
    int menuChoice;
    do {
        displayStudyRoomMenu();
        menuChoice = readInt("请输入选项：", 0, 6);
        
        switch (menuChoice) {
            case 1: addStudyRoom(); break;
            case 2: listAllStudyRooms(); break;
            case 3: filterStudyRoomsByArea(); break;
            case 4: filterStudyRoomsByTimeSlot(); break;
            case 5: reserveStudyRoomSeat(); break;
            case 6: deleteStudyRoom(); break;
            case 0: printf("返回主菜单。\n\n"); break;
            default: printf("请输入 0-6 之间的数字。\n\n"); break;
        }
    } while (menuChoice != 0);
}

// 显示自习室管理菜单
static void displayStudyRoomMenu(void)
{
    printf("\n========================================\n");
    printf(" 自习室管理\n");
    printf("========================================\n");
    printf(" 1. 添加自习室\n");
    printf(" 2. 查询所有自习室\n");
    printf(" 3. 按区域筛选\n");
    printf(" 4. 按时间段筛选\n");
    printf(" 5. 预约座位\n");
    printf(" 6. 删除自习室\n");
    printf(" 0. 返回主菜单\n");
    printf("----------------------------------------\n");
}

// 添加自习室
void addStudyRoom(void)
{
    if (studyRoomCount >= MAX) {
        printf("自习室记录已达上限，无法添加更多。\n\n");
        return;
    }
    
    StudyRoom newRoom;
    readLine("请输入自习室区域：", newRoom.area, sizeof(newRoom.area));
    readLine("请输入自习室编号：", newRoom.roomNumber, sizeof(newRoom.roomNumber));
    newRoom.availableSeats = readInt("请输入可用座位数：", 0, 999);
    readLine("请输入时间段（如 09:00-12:00）：", newRoom.timeSlot, sizeof(newRoom.timeSlot));
    
    // 检查必填项
    if (newRoom.area[0] == '\0' ||
        newRoom.roomNumber[0] == '\0' ||
        newRoom.timeSlot[0] == '\0') {
        printf("区域、编号和时间段为必填项，添加失败。\n\n");
        return;
    }
    
    // 检查是否重复添加
    for (int i = 0; i < studyRoomCount; i++) {
        if (compareIgnoreCase(studyRooms[i].area, newRoom.area) == 0 &&
            compareIgnoreCase(studyRooms[i].roomNumber, newRoom.roomNumber) == 0 &&
            compareIgnoreCase(studyRooms[i].timeSlot, newRoom.timeSlot) == 0) {
            printf("该自习室已存在，无法重复添加。\n\n");
            return;
        }
    }
    
    studyRooms[studyRoomCount++] = newRoom;
    printf("自习室添加成功。当前记录数：%d。\n\n", studyRoomCount);
}

// 显示所有自习室
void listAllStudyRooms(void)
{
    if (studyRoomCount == 0) {
        printf("当前没有自习室记录。\n\n");
        return;
    }
    displayStudyRoomList("所有自习室列表", -1, NULL);
}

// 通用显示自习室列表（支持筛选）
static void displayStudyRoomList(const char *title, int filterIndex, const char *filterValue)
{
    printf("\n==================== %s ====================\n", title);
    printf("编号 区域       自习室  座位  时间段\n");
    printf("-----------------------------------------------------\n");
    
    int found = 0;
    for (int i = 0; i < studyRoomCount; i++) {
        int matches = 1;
        // 按区域筛选
        if (filterIndex == 1 && compareIgnoreCase(studyRooms[i].area, filterValue) != 0) {
            matches = 0;
        }
        // 按时间段筛选
        if (filterIndex == 2 && compareIgnoreCase(studyRooms[i].timeSlot, filterValue) != 0) {
            matches = 0;
        }
        
        if (!matches) {
            continue;
        }
        
        printf("%-4d %-10s %-8s %-5d %s\n",
               i + 1,
               studyRooms[i].area,
               studyRooms[i].roomNumber,
               studyRooms[i].availableSeats,
               studyRooms[i].timeSlot);
        found = 1;
    }
    
    if (!found) {
        printf("没有匹配的自习室记录。\n");
    }
    printf("=======================================================\n\n");
}

// 按区域筛选自习室
void filterStudyRoomsByArea(void)
{
    if (studyRoomCount == 0) {
        printf("当前没有自习室记录。\n\n");
        return;
    }
    
    char area[32];
    readLine("请输入区域名称：", area, sizeof(area));
    if (area[0] == '\0') {
        printf("区域不能为空。\n\n");
        return;
    }
    
    displayStudyRoomList(area, 1, area);
}

// 按时间段筛选自习室
void filterStudyRoomsByTimeSlot(void)
{
    if (studyRoomCount == 0) {
        printf("当前没有自习室记录。\n\n");
        return;
    }
    
    char timeSlot[32];
    readLine("请输入时间段：", timeSlot, sizeof(timeSlot));
    if (timeSlot[0] == '\0') {
        printf("时间段不能为空。\n\n");
        return;
    }
    
    displayStudyRoomList(timeSlot, 2, timeSlot);
}

// 预约自习室座位
void reserveStudyRoomSeat(void)
{
    if (studyRoomCount == 0) {
        printf("当前没有自习室记录，无法预约。\n\n");
        return;
    }
    
    listAllStudyRooms();
    int index = readInt("请输入预约自习室编号：", 1, studyRoomCount) - 1;
    StudyRoom *room = &studyRooms[index];
    
    if (room->availableSeats <= 0) {
        printf("该自习室当前无可用座位。\n\n");
        return;
    }
    
    int seats = readInt("请输入预约座位数：", 1, room->availableSeats);
    room->availableSeats -= seats;
    
    printf("预约成功：%s %s %s，已预约 %d 个座位，剩余 %d 个座位。\n\n",
           room->area,
           room->roomNumber,
           room->timeSlot,
           seats,
           room->availableSeats);
}

// 删除自习室
static void deleteStudyRoom(void)
{
    if (studyRoomCount == 0) {
        printf("当前没有自习室记录，无法删除。\n\n");
        return;
    }
    
    listAllStudyRooms();
    int index = readInt("请输入要删除的自习室编号：", 1, studyRoomCount) - 1;
    
    printf("确认删除自习室：%s %s %s？(1=是，0=否)：",
           studyRooms[index].area, studyRooms[index].roomNumber, studyRooms[index].timeSlot);
    int confirm = readInt("", 0, 1);
    
    if (confirm == 0) {
        printf("删除已取消。\n\n");
        return;
    }
    
    // 数组前移
    for (int i = index; i < studyRoomCount - 1; i++) {
        studyRooms[i] = studyRooms[i + 1];
    }
    studyRoomCount--;
    
    printf("自习室删除成功。当前记录数：%d。\n\n", studyRoomCount);
}