#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "model.h"
#include "golbal.h"
#include "billing.file.h"

// 保存账单
int saveBilling(const Billing* pBilling, const char* pPath) {
    if (pBilling == NULL || pPath == NULL) return FALSE;
    FILE* fp = fopen(pPath, "ab");
    if (fp == NULL) {
        fp = fopen(pPath, "wb");
        if (fp == NULL) return FALSE;
    }
    if (fwrite(pBilling, sizeof(Billing), 1, fp) != 1) {
        fclose(fp);
        return FALSE;
    }
    fclose(fp);
    return TRUE;
}

// 读取账单
int readBillings(Billing* pBilling, const char* pPath, int count) {
    if (pBilling == NULL || pPath == NULL || count <= 0) return FALSE;
    FILE* fp = fopen(pPath, "rb");
    if (fp == NULL) return FALSE;
    size_t read = fread(pBilling, sizeof(Billing), count, fp);
    fclose(fp);
    return (read == (size_t)count) ? TRUE : FALSE;
}

// 获取账单数量
int getBillingCount(const char* pPath) {
    if (pPath == NULL) return 0;
    FILE* fp = fopen(pPath, "rb");
    if (fp == NULL) return 0;
    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return 0;
    }
    long fileSize = ftell(fp);
    fclose(fp);
    if (fileSize <= 0) return 0;
    return (int)(fileSize / sizeof(Billing));
}

// 更新账单
int updateBilling(const Billing* pBilling, const char* pPath, int index) {
    if (pBilling == NULL || pPath == NULL || index < 0) return FALSE;

    int total = getBillingCount(pPath);
    if (index >= total) return FALSE;

    Billing* all = (Billing*)malloc(sizeof(Billing) * total);
    if (all == NULL) return FALSE;

    if (readBillings(all, pPath, total) == FALSE) {
        free(all);
        return FALSE;
    }

    all[index] = *pBilling;

    FILE* fp = fopen(pPath, "wb");
    if (fp == NULL) {
        free(all);
        return FALSE;
    }

    size_t written = fwrite(all, sizeof(Billing), total, fp);
    fclose(fp);
    free(all);

    return (written == (size_t)total) ? TRUE : FALSE;
}