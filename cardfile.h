#pragma once
#pragma once                      // 防止头文件被重复包含
#ifndef CARD_FILE_H               // 如果未定义CARD_FILE_H宏
#define CARD_FILE_H               // 则定义CARD_FILE_H宏

#include "model.h"                // 包含数据模型定义

// 保存卡片到文件（追加模式）
int saveCard(const Card* pCard, const char* pPath);

// 从文件读取所有卡片
int readCard(Card* pCard, const char* pPath);

// 解析一行文本为Card结构体
Card parseCard(char* pBuf);

// 获取卡片数量
int getCardCount(const char* pPath);

// 更新指定索引的卡片
int updateCard(const Card* pCard, const char* pPath, int nIndex);

// 按时间范围查询卡号
int getCardsByTimeRange(time_t tStart, time_t tEnd, char** pCardNames, int maxCount);

#endif