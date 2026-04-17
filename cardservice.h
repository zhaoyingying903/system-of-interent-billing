#pragma once
#pragma once
#ifndef CARD_SERVICE_H
#define CARD_SERVICE_H

#include "model.h"

extern IpCardNode cardList;       // 卡片链表头指针

// 初始化卡片链表
int initCardList();

// 释放卡片链表内存
void releaseCardList();

// 添加卡片
int addCard(Card card);

// 精确查询卡片
Card* queryCard(const char* pName);

// 模糊查询卡片
Card* queryCards(const char* pName, int* pIndex);

// 按开卡时间范围查询
Card* queryCardsByTimeRange(time_t tStart, time_t tEnd, int* pCount);

// 刷新链表
int getCard();

// 上机
int doLogon(const char* pName, const char* pPwd, LogonInfo* pLogonInfo);

// 下机（返回值：1成功，0失败，2余额不足）
int doSettle(const char* pName, const char* pPwd, SettleInfo* pSettleInfo);

// 充值
void doAddMoney(void);

// 退费
void doRefundMoney(void);

// 注销卡
int cancelCard(const char* pName, const char* pPwd);

// 恢复注销卡
int restoreCard(const char* pName);

#endif