#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "function.h"

// 清空输入缓冲区，不然scanf会有残留导致程序出错
void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        // 丢弃残留的输入字符
    }
}

// 安全读取一行字符串，防止溢出
void readLine(const char *prompt, char *buffer, int size)
{
    if (prompt != NULL && prompt[0] != '\0') {
        printf("%s", prompt);
    }
    
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        clearInputBuffer();
        return;
    }
    
    // 去掉末尾的换行符
    size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else if (length == size - 1 && buffer[length - 1] != '\n') {
        // 输入太长了，清掉剩下的
        clearInputBuffer();
    }
}

// 安全读取整数，会检查范围
int readInt(const char *prompt, int min, int max)
{
    char buffer[64];
    long value;
    char *endPointer;
    
    while (1) {
        readLine(prompt, buffer, sizeof(buffer));
        
        if (buffer[0] == '\0') {
            printf("输入不能为空，请重新输入。\n");
            continue;
        }
        
        value = strtol(buffer, &endPointer, 10);
        if (*endPointer != '\0') {
            printf("请输入有效整数。\n");
            continue;
        }
        
        if (value < min || value > max) {
            printf("请输入 %d 到 %d 之间的数字。\n", min, max);
            continue;
        }
        
        return (int)value;
    }
}

// 安全读取浮点数，会检查范围
float readFloat(const char *prompt, float min, float max)
{
    char buffer[64];
    float value;
    char *endPointer;
    
    while (1) {
        readLine(prompt, buffer, sizeof(buffer));
        
        if (buffer[0] == '\0') {
            printf("输入不能为空，请重新输入。\n");
            continue;
        }
        
        value = strtof(buffer, &endPointer);
        if (*endPointer != '\0') {
            printf("请输入有效数字。\n");
            continue;
        }
        
        if (value < min || value > max) {
            printf("请输入 %.1f 到 %.1f 之间的数值。\n", min, max);
            continue;
        }
        
        return value;
    }
}

// 忽略大小写比较两个字符串
int compareIgnoreCase(const char *first, const char *second)
{
    while (*first != '\0' && *second != '\0') {
        char a = (char)toupper((unsigned char)*first);
        char b = (char)toupper((unsigned char)*second);
        if (a != b) {
            return (unsigned char)a - (unsigned char)b;
        }
        first++;
        second++;
    }
    return (unsigned char)toupper((unsigned char)*first) - (unsigned char)toupper((unsigned char)*second);
}

// 验证日期时间是否合法
static int isValidDateTime(int year, int month, int day, int hour, int minute)
{
    if (year < 1900 || month < 1 || month > 12 || day < 1 || day > 31 ||
        hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        return 0;
    }
    
    // 每个月的天数
    static const int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[month - 1];
    
    // 处理闰年2月
    if (month == 2) {
        int leapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if (leapYear) {
            maxDay = 29;
        }
    }
    
    return day <= maxDay;
}

// 解析日期时间字符串为时间戳，格式要求 YYYY-MM-DD HH:MM
time_t parseDateTime(const char *timeString)
{
    int year, month, day, hour, minute;
    if (sscanf(timeString, "%d-%d-%d %d:%d", &year, &month, &day, &hour, &minute) != 5) {
        return (time_t)-1;
    }
    
    if (!isValidDateTime(year, month, day, hour, minute)) {
        return (time_t)-1;
    }
    
    struct tm currentTime;
    memset(&currentTime, 0, sizeof(currentTime));
    currentTime.tm_year = year - 1900;
    currentTime.tm_mon = month - 1;
    currentTime.tm_mday = day;
    currentTime.tm_hour = hour;
    currentTime.tm_min = minute;
    currentTime.tm_sec = 0;
    currentTime.tm_isdst = -1; // 自动判断夏令时
    
    time_t seconds = mktime(&currentTime);
    if (seconds == (time_t)-1) {
        return (time_t)-1;
    }
    
    return seconds;
}