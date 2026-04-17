#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "model.h"
#include "golbal.h"
#include "billing.file.h"
#include "billing.service.h"
#include "tool.h"

// 添加账单
int addBilling(Billing billing) {
    return saveBilling(&billing, BILLINGPAYH);
}

// 查询账单
Billing* queryBilling(const char* pCardName, int* pIndex) {
    if (pCardName == NULL) return NULL;

    int count = getBillingCount(BILLINGPAYH);
    if (count <= 0) return NULL;

    Billing* all = (Billing*)malloc(sizeof(Billing) * count);
    if (all == NULL) return NULL;

    if (readBillings(all, BILLINGPAYH, count) == FALSE) {
        free(all);
        return NULL;
    }

    for (int i = 0; i < count; ++i) {
        if (all[i].nDel == 0 && strcmp(all[i].aCardName, pCardName) == 0) {
            Billing* res = (Billing*)malloc(sizeof(Billing));
            if (res == NULL) {
                free(all);
                return NULL;
            }
            *res = all[i];
            if (pIndex) *pIndex = i;
            free(all);
            return res;
        }
    }
    free(all);
    return NULL;
}

// 按时间范围查询账单
Billing* queryBillingsInRange(const char* pCardName, time_t tStart, time_t tEnd, int* pCount) {
    if (pCount) *pCount = 0;
    int total = getBillingCount(BILLINGPAYH);
    if (total <= 0) return NULL;

    Billing* all = (Billing*)malloc(sizeof(Billing) * total);
    if (!all) return NULL;
    if (readBillings(all, BILLINGPAYH, total) == FALSE) {
        free(all);
        return NULL;
    }

    int matches = 0;
    for (int i = 0; i < total; ++i) {
        if (all[i].nDel != 0) continue;
        if (all[i].tEnd < tStart || all[i].tStart > tEnd) continue;
        if (pCardName && strcmp(all[i].aCardName, pCardName) != 0) continue;
        matches++;
    }
    if (matches == 0) { free(all); return NULL; }

    Billing* res = (Billing*)malloc(sizeof(Billing) * matches);
    if (!res) { free(all); return NULL; }
    int idx = 0;
    for (int i = 0; i < total; ++i) {
        if (all[i].nDel != 0) continue;
        if (all[i].tEnd < tStart || all[i].tStart > tEnd) continue;
        if (pCardName && strcmp(all[i].aCardName, pCardName) != 0) continue;
        res[idx++] = all[i];
    }
    if (pCount) *pCount = matches;
    free(all);
    return res;
}

// 查询盈利
float queryMerchantProfit(time_t tStart, time_t tEnd, int* pCount) {
    if (pCount) *pCount = 0;
    int total = getBillingCount(BILLINGPAYH);
    if (total <= 0) return 0.0f;

    Billing* all = (Billing*)malloc(sizeof(Billing) * total);
    if (!all) return 0.0f;
    if (readBillings(all, BILLINGPAYH, total) == FALSE) {
        free(all);
        return 0.0f;
    }

    float sum = 0.0f;
    int matches = 0;
    for (int i = 0; i < total; ++i) {
        if (all[i].nDel != 0) continue;
        if (all[i].nStatus != 1) continue;
        if (all[i].tEnd < tStart || all[i].tStart > tEnd) continue;
        sum += all[i].fAmount;
        matches++;
    }
    if (pCount) *pCount = matches;
    free(all);
    return sum;
}

// 获取资金记录
int getMoneyRecordsInRange(int nType, time_t tStart, time_t tEnd, MoneyRecord** ppRecords, int* pCount) {
    if (ppRecords == NULL || pCount == NULL) return FALSE;
    *pCount = 0;
    *ppRecords = NULL;

    FILE* fp = fopen(MONEYRECORD_PATH, "r");
    if (fp == NULL) return FALSE;

    MoneyRecord* records = NULL;
    int capacity = 0;
    int count = 0;
    char line[256];

    while (fgets(line, sizeof(line), fp)) {
        line[strcspn(line, "\n")] = '\0';
        if (strlen(line) == 0) continue;

        MoneyRecord record = { 0 };
        long tTime = 0;
        sscanf(line, "%19[^#]##%d##%f##%ld", record.aCardName, &record.nType, &record.fAmount, &tTime);
        record.tTime = (time_t)tTime;

        if ((nType == -1 || record.nType == nType) && record.tTime >= tStart && record.tTime <= tEnd) {
            if (count >= capacity) {
                capacity = capacity == 0 ? 10 : capacity * 2;
                MoneyRecord* newRecords = (MoneyRecord*)realloc(records, sizeof(MoneyRecord) * capacity);
                if (newRecords == NULL) {
                    if (records) free(records);
                    fclose(fp);
                    return FALSE;
                }
                records = newRecords;
            }
            records[count++] = record;
        }
    }
    fclose(fp);
    *ppRecords = records;
    *pCount = count;
    return TRUE;
}

// 获取统计信息
StatInfo getStatInfo(time_t tStart, time_t tEnd) {
    StatInfo stat = { 0 };

    stat.fTotalBilling = queryMerchantProfit(tStart, tEnd, &stat.nBillingCount);

    MoneyRecord* records = NULL;
    int count = 0;
    if (getMoneyRecordsInRange(0, tStart, tEnd, &records, &count)) {
        for (int i = 0; i < count; i++) {
            stat.fTotalRecharge += records[i].fAmount;
            stat.nRechargeCount++;
        }
        free(records);
    }

    if (getMoneyRecordsInRange(1, tStart, tEnd, &records, &count)) {
        for (int i = 0; i < count; i++) {
            stat.fTotalRefund += records[i].fAmount;
            stat.nRefundCount++;
        }
        free(records);
    }

    stat.fNetCashFlow = stat.fTotalRecharge - stat.fTotalRefund;
    return stat;
}

// 获取月度统计
MonthlyStat* getMonthlyStats(int year, int* pCount) {
    if (pCount == NULL) return NULL;
    *pCount = 0;

    MonthlyStat monthly[12] = { 0 };
    for (int i = 0; i < 12; i++) {
        monthly[i].nYear = year;
        monthly[i].nMonth = i + 1;
    }

    int total = getBillingCount(BILLINGPAYH);
    if (total > 0) {
        Billing* all = (Billing*)malloc(sizeof(Billing) * total);
        if (all && readBillings(all, BILLINGPAYH, total)) {
            for (int i = 0; i < total; i++) {
                if (all[i].nDel == 0 && all[i].nStatus == 1) {
                    int y, m;
                    getYearMonth(all[i].tEnd, &y, &m);
                    if (y == year && m >= 1 && m <= 12) {
                        monthly[m - 1].fBilling += all[i].fAmount;
                        monthly[m - 1].nBillingCount++;
                    }
                }
            }
            free(all);
        }
    }

    FILE* fp = fopen(MONEYRECORD_PATH, "r");
    if (fp) {
        char line[256];
        while (fgets(line, sizeof(line), fp)) {
            line[strcspn(line, "\n")] = '\0';
            char name[20] = { 0 };
            int type = 0;
            float amount = 0;
            long tTime = 0;
            sscanf(line, "%19[^#]##%d##%f##%ld", name, &type, &amount, &tTime);

            int y, m;
            getYearMonth((time_t)tTime, &y, &m);
            if (y == year && m >= 1 && m <= 12) {
                if (type == 0) {
                    monthly[m - 1].fRecharge += amount;
                }
                else {
                    monthly[m - 1].fRefund += amount;
                }
            }
        }
        fclose(fp);
    }

    *pCount = 12;
    MonthlyStat* result = (MonthlyStat*)malloc(sizeof(MonthlyStat) * 12);
    if (result) {
        memcpy(result, monthly, sizeof(MonthlyStat) * 12);
    }
    return result;
}
