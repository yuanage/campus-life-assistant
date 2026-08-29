#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "function.h"

static void displayGradeMenu(void);
static void addGrade(void);
static void deleteGrade(void);
static void editGrade(void);
static void listAllGrades(void);
static void calculateAverageGrade(void);
static void sortGradesByScore(void);
static int compareGradeScore(const void *first, const void *second);
static float getGradePoint(float score);

void manageGrades(void)
{
    int menuChoice;
    do {
        displayGradeMenu();
        menuChoice = readInt("请输入选项：", 0, 6);
        switch (menuChoice) {
            case 1:
                addGrade();
                break;
            case 2:
                deleteGrade();
                break;
            case 3:
                editGrade();
                break;
            case 4:
                listAllGrades();
                break;
            case 5:
                calculateAverageGrade();
                break;
            case 6:
                sortGradesByScore();
                break;
            case 0:
                printf("返回主菜单。\n\n");
                break;
            default:
                printf("请输入 0-6 之间的数字。\n\n");
                break;
        }
    } while (menuChoice != 0);
}

static void displayGradeMenu(void)
{
    printf("\n========================================\n");
    printf(" 成绩管理\n");
    printf("========================================\n");
    printf(" 1. 添加成绩\n");
    printf(" 2. 删除成绩\n");
    printf(" 3. 修改成绩\n");
    printf(" 4. 查询所有成绩\n");
    printf(" 5. 计算平均分\n");
    printf(" 6. 按分数排序\n");
    printf(" 0. 返回主菜单\n");
    printf("----------------------------------------\n");
}

void addGrade(void)
{
    if (gradeCount >= MAX) {
        printf("成绩记录已达上限，无法添加更多。\n\n");
        return;
    }

    Grade newGrade;
    readLine("请输入课程名称：", newGrade.courseName, sizeof(newGrade.courseName));
    newGrade.score = readFloat("请输入成绩（0-100）：", 0.0f, 100.0f);
    newGrade.credit = readFloat("请输入学分：", 0.0f, 100.0f);
    newGrade.gradePoint = getGradePoint(newGrade.score);

    if (newGrade.courseName[0] == '\0') {
        printf("课程名称不能为空，添加失败。\n\n");
        return;
    }

    grades[gradeCount++] = newGrade;
    printf("成绩已添加：%s %.1f 分，学分 %.1f，绩点 %.1f。\n\n",
           newGrade.courseName,
           newGrade.score,
           newGrade.credit,
           newGrade.gradePoint);
}

void deleteGrade(void)
{
    if (gradeCount == 0) {
        printf("当前没有成绩记录可删除。\n\n");
        return;
    }

    listAllGrades();
    int index = readInt("请输入要删除的成绩编号：", 1, gradeCount) - 1;
    int confirm = readInt("确认删除这条成绩吗？1=是 0=否：", 0, 1);
    if (confirm != 1) {
        printf("已取消删除。\n\n");
        return;
    }

    for (int i = index; i < gradeCount - 1; i++) {
        grades[i] = grades[i + 1];
    }
    gradeCount--;
    printf("删除成功，当前成绩记录数：%d。\n\n", gradeCount);
}

void editGrade(void)
{
    if (gradeCount == 0) {
        printf("当前没有成绩记录可修改。\n\n");
        return;
    }

    listAllGrades();
    int index = readInt("请输入要修改的成绩编号：", 1, gradeCount) - 1;
    Grade *record = &grades[index];
    Grade backup = *record;
    char buffer[256];

    printf("当前课程名称：%s\n", record->courseName);
    readLine("新的课程名称（回车保留）：", buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        strncpy(record->courseName, buffer, sizeof(record->courseName) - 1);
        record->courseName[sizeof(record->courseName) - 1] = '\0';
    }

    printf("当前成绩：%.1f\n", record->score);
    readLine("新的成绩（0-100，回车保留）：", buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        char *endPointer;
        float score = strtof(buffer, &endPointer);
        if (*endPointer != '\0' || score < 0.0f || score > 100.0f) {
            printf("成绩输入不合法，修改失败。\n\n");
            *record = backup;
            return;
        }
        record->score = score;
        record->gradePoint = getGradePoint(score);
    }

    printf("当前学分：%.1f\n", record->credit);
    readLine("新的学分（回车保留）：", buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        char *endPointer;
        float credit = strtof(buffer, &endPointer);
        if (*endPointer != '\0' || credit < 0.0f) {
            printf("学分输入不合法，修改失败。\n\n");
            *record = backup;
            return;
        }
        record->credit = credit;
    }

    if (record->courseName[0] == '\0') {
        printf("课程名称不能为空，修改失败。\n\n");
        *record = backup;
        return;
    }

    printf("成绩修改成功。\n\n");
}

void listAllGrades(void)
{
    if (gradeCount == 0) {
        printf("当前没有成绩记录。\n\n");
        return;
    }

    printf("\n==================== 成绩列表 ====================\n");
    printf("编号 课程名称                 成绩   学分   绩点\n");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < gradeCount; i++) {
        printf("%-4d %-24s %-6.1f %-6.1f %-4.1f\n",
               i + 1,
               grades[i].courseName,
               grades[i].score,
               grades[i].credit,
               grades[i].gradePoint);
    }
    printf("=======================================================\n\n");
}

void calculateAverageGrade(void)
{
    if (gradeCount == 0) {
        printf("当前没有成绩记录，无法计算平均分。\n\n");
        return;
    }

    float weightedScoreSum = 0.0f;
    float weightedPointSum = 0.0f;
    float creditSum = 0.0f;

    for (int i = 0; i < gradeCount; i++) {
        weightedScoreSum += grades[i].score * grades[i].credit;
        weightedPointSum += grades[i].gradePoint * grades[i].credit;
        creditSum += grades[i].credit;
    }

    if (creditSum <= 0.0f) {
        float averageScore = 0.0f;
        float averagePoint = 0.0f;
        for (int i = 0; i < gradeCount; i++) {
            averageScore += grades[i].score;
            averagePoint += grades[i].gradePoint;
        }
        averageScore /= gradeCount;
        averagePoint /= gradeCount;
        printf("平均成绩：%.2f，平均绩点：%.2f（未加权）。\n\n", averageScore, averagePoint);
        return;
    }

    float averageScore = weightedScoreSum / creditSum;
    float averagePoint = weightedPointSum / creditSum;
    printf("加权平均成绩：%.2f，加权平均绩点：%.2f。\n\n", averageScore, averagePoint);
}

void sortGradesByScore(void)
{
    if (gradeCount == 0) {
        printf("当前没有成绩记录可排序。\n\n");
        return;
    }

    qsort(grades, gradeCount, sizeof(Grade), compareGradeScore);
    printf("已按成绩从高到低排序。\n\n");
}

static int compareGradeScore(const void *first, const void *second)
{
    const Grade *left = first;
    const Grade *right = second;
    if (left->score < right->score) {
        return 1;
    }
    if (left->score > right->score) {
        return -1;
    }
    return 0;
}

static float getGradePoint(float score)
{
    if (score >= 90.0f) return 4.0f;
    if (score >= 85.0f) return 3.7f;
    if (score >= 82.0f) return 3.3f;
    if (score >= 78.0f) return 3.0f;
    if (score >= 75.0f) return 2.7f;
    if (score >= 72.0f) return 2.3f;
    if (score >= 68.0f) return 2.0f;
    if (score >= 64.0f) return 1.5f;
    if (score >= 60.0f) return 1.0f;
    return 0.0f;
}
