#define _CRT_SECURE_NO_WARNINGS   // 禁用Visual Studio的安全函数警告
#include "tool.h"                 // 包含工具函数头文件
#include <time.h>                 // 时间函数头文件
#include <string.h>               // 字符串操作函数头文件
#include <stdio.h>                // 标准输入输出头文件
#include <ctype.h>  // 字符类型判断函数头文件
#include "model.h"                // 包含数据模型头文件
#include "golbal.h"              // 包含全局变量头文件

// 函数功能：将time_t时间戳转换为格式化的时间字符串
void timeToString(time_t t, char* pBuf) {
    if (pBuf == NULL) return;     // 空指针检查

    struct tm* pTimeInfo = localtime(&t);  // 转换为本地时间
    if (pTimeInfo != NULL) {
        strftime(pBuf, TIMELENGTH, "%Y-%m-%d %H:%M", pTimeInfo);  // 格式化
    }
    else {
        strcpy(pBuf, "1970-01-01 00:00");  // 默认值
    }
}
// 函数功能：将时间字符串转换为time_t时间戳
time_t stringToTime(char* pTime) {
    if (pTime == NULL) return (time_t)0;

    struct tm tm1 = { 0 };
    int year = 0, mon = 0, day = 0, hour = 0, min = 0;
    if (sscanf(pTime, "%d-%d-%d %d:%d", &year, &mon, &day, &hour, &min) != 5) {
        return (time_t)0;
    }
    tm1.tm_year = year - 1900;    // tm_year是从1900年开始
    tm1.tm_mon = mon - 1;         // tm_mon是0-11
    tm1.tm_mday = day;
    tm1.tm_hour = hour;
    tm1.tm_min = min;
    tm1.tm_sec = 0;
    tm1.tm_isdst = -1;
    return mktime(&tm1);          // 转换为时间戳
}

// 函数功能：验证卡号格式（纯数字，6位）
int validateCardNo(const char* pCardNo) {
    if (pCardNo == NULL) return FALSE;

    int len = strlen(pCardNo);
    if (len != CARD_NO_LEN ) {
        printf("卡号必须是%d位数字！\n", CARD_NO_LEN);
        return FALSE;
    }

    for (int i = 0; i < len; i++) {
        if (!isdigit(pCardNo[i])) {
            printf("卡号必须为纯数字！\n");
            return FALSE;
        }
    }
    return TRUE;
}

// 函数功能：验证密码格式（数字+字母，6-16位）
int validatePassword(const char* pPwd) {
    if (pPwd == NULL) return FALSE;

    int len = strlen(pPwd);
    if (len < PWD_MIN_LEN || len > PWD_MAX_LEN) {
        printf("密码长度必须在%d-%d位之间！\n", PWD_MIN_LEN, PWD_MAX_LEN);
        return FALSE;
    }

    int hasDigit = 0, hasAlpha = 0;
    for (int i = 0; i < len; i++) {
        if (isdigit(pPwd[i])) {
            hasDigit = 1;
        }
        else if (isalpha(pPwd[i])) {
            hasAlpha = 1;
        }
        else {
            printf("密码只能包含数字和字母！\n");
            return FALSE;
        }
    }

    if (!hasDigit || !hasAlpha) {
        printf("密码必须同时包含数字和字母！\n");
        return FALSE;
    }
    return TRUE;
}

// 函数功能：获取当前时间字符串
void getCurrentTimeStr(char* pBuf) {
    time_t now = time(NULL);
    timeToString(now, pBuf);
}

// 函数功能：从时间戳中提取年份和月份
void getYearMonth(time_t t, int* pYear, int* pMonth) {
    struct tm* pTm = localtime(&t);
    if (pTm != NULL) {
        *pYear = pTm->tm_year + 1900;
        *pMonth = pTm->tm_mon + 1;
    }
}

// 函数功能：判断是否在指定月份内
int isInMonth(time_t t, int year, int month) {
    int y, m;
    getYearMonth(t, &y, &m);
    return (y == year && m == month);
}