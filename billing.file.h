#pragma once
#ifndef BILLING_FILE_H
#define BILLING_FILE_H

#include "model.h"

// 保存账单（追加，二进制）
int saveBilling(const Billing* pBilling, const char* pPath);

// 读取账单
int readBillings(Billing* pBilling, const char* pPath, int count);

// 获取账单数量
int getBillingCount(const char* pPath);

// 更新账单
int updateBilling(const Billing* pBilling, const char* pPath, int index);

#endif