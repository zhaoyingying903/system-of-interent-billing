#pragma once
#pragma once                      // 防止头文件被重复包含
#ifndef TOOL_H                    // 如果未定义TOOL_H宏
#define TOOL_H                    // 则定义TOOL_H宏

#include <time.h>                 // 包含时间函数头文件

// 函数声明：将time_t时间戳转换为格式化的时间字符串
void timeToString(time_t t, char* pBuf);

// 函数声明：将时间字符串转换为time_t时间戳
time_t stringToTime(char* pTime);

// 函数声明：验证卡号格式是否合法
int validateCardNo(const char* pCardNo);

// 函数声明：验证密码格式是否合法
int validatePassword(const char* pPwd);

// 函数声明：获取当前时间字符串
void getCurrentTimeStr(char* pBuf);

// 函数声明：从时间戳中提取年份和月份
void getYearMonth(time_t t, int* pYear, int* pMonth);

// 函数声明：判断指定时间是否在给定的年月内
int isInMonth(time_t t, int year, int month);

#endif