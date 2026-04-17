#pragma once
#ifndef BILLING_SERVICE_H
#define BILLING_SERVICE_H

#include "model.h"
#include <time.h>

// 添加账单
int addBilling(Billing billing);

// 查询账单
Billing* queryBilling(const char* pCardName, int* pIndex);

// 按时间范围查询账单
Billing* queryBillingsInRange(const char* pCardName, time_t tStart, time_t tEnd, int* pCount);

// 查询盈利
float queryMerchantProfit(time_t tStart, time_t tEnd, int* pCount);

// 获取资金记录
int getMoneyRecordsInRange(int nType, time_t tStart, time_t tEnd, MoneyRecord** ppRecords, int* pCount);

// 获取统计信息
StatInfo getStatInfo(time_t tStart, time_t tEnd);

// 获取月度统计
MonthlyStat* getMonthlyStats(int year, int* pCount);


#endif