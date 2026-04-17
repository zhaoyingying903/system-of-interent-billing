#define _CRT_SECURE_NO_WARNINGS
#include "cardfile.h"
#include "model.h"
#include "golbal.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define CARDCHARNUM 1024          // 读取行缓冲大小

// 保存卡片到文件
int saveCard(const Card* pCard, const char* pPath) {
    FILE* fp = NULL;
    if (pCard == NULL || pPath == NULL) return FALSE;

	fp = fopen(pPath, "a");       // 追加模式打开文件
    if (fp == NULL) {
        fp = fopen(pPath, "w");   // 创建新文件
    }
    if (fp == NULL) {
        printf("文件打开失败\n");
        return FALSE;
    }

    // 格式：卡号##密码##状态##开卡时间##有效期##累计消费##最后使用时间##使用次数##余额##删除标记##注销时间
    fprintf(fp, "%s##%s##%d##%ld##%ld##%.2f##%ld##%d##%.2f##%d##%ld\n",
        pCard->aName, pCard->aPwd, pCard->nStatus, (long)pCard->tStart,
        (long)pCard->tEnd, pCard->fTotaluse, (long)pCard->tLastuse,
		pCard->nUseCount, pCard->fBalance, pCard->nDel, (long)pCard->tCancel);// 写入文件
    fclose(fp);
    return TRUE;
}

// 从文件读取所有卡片
int readCard(Card* pCard, const char* pPath) {
    FILE* fp = NULL;
    char aBuf[CARDCHARNUM] = { 0 };
    int nIndex = 0;

    if (pCard == NULL || pPath == NULL) return FALSE;
    fp = fopen(pPath, "r");
    if (fp == NULL) return FALSE;

    while (fgets(aBuf, CARDCHARNUM, fp) != NULL) {
        if (strlen(aBuf) > 0) {
            aBuf[strcspn(aBuf, "\n")] = '\0';
            pCard[nIndex] = parseCard(aBuf);
            nIndex++;
        }
        memset(aBuf, 0, CARDCHARNUM);
    }
    fclose(fp);
    return TRUE;
}

// 解析一行文本为Card结构体
Card parseCard(char* pBuf) {
    Card card = { 0 };
    const char* delima = "##";
    char flag[15][64] = { 0 };
    int Index = 0;
    char* str = NULL;

    str = strtok(pBuf, delima);
    while (str != NULL && Index < 15) {
        strncpy(flag[Index], str, sizeof(flag[Index]) - 1);
        flag[Index][sizeof(flag[Index]) - 1] = '\0';
        Index++;
        str = strtok(NULL, delima);
    }

    if (Index >= 9) {
        strncpy(card.aName, flag[0], sizeof(card.aName) - 1);
        strncpy(card.aPwd, flag[1], sizeof(card.aPwd) - 1);
        card.nStatus = atoi(flag[2]);
        card.tStart = (time_t)atol(flag[3]);
        card.tEnd = (time_t)atol(flag[4]);
        card.fTotaluse = (float)atof(flag[5]);
        card.tLastuse = (time_t)atol(flag[6]);
        card.nUseCount = atoi(flag[7]);
        card.fBalance = (float)atof(flag[8]);
        card.nDel = (Index > 9) ? atoi(flag[9]) : 0;
        card.tCancel = (Index > 10) ? (time_t)atol(flag[10]) : 0;
    }
    return card;
}

// 获取卡片数量
int getCardCount(const char* pPath) {
    FILE* fp = NULL;
    char aBuf[CARDCHARNUM] = { 0 };
    int nCount = 0;
    if (pPath == NULL) return 0;
    fp = fopen(pPath, "r");
    if (fp == NULL) return 0;

    while (fgets(aBuf, CARDCHARNUM, fp) != NULL) {
        if (strlen(aBuf) > 0) {
            nCount++;
        }
        memset(aBuf, 0, CARDCHARNUM);
    }
    fclose(fp);
    return nCount;
}

// 更新指定索引的卡片
int updateCard(const Card* pCard, const char* pPath, int nIndex) {
    if (pCard == NULL || pPath == NULL || nIndex < 0) return FALSE;

    int total = getCardCount(pPath);
    if (nIndex >= total) return FALSE;

    Card* allCards = (Card*)malloc(total * sizeof(Card));
    if (allCards == NULL) return FALSE;

    if (FALSE == readCard(allCards, pPath)) {
        free(allCards);
        return FALSE;
    }

    allCards[nIndex] = *pCard;

    FILE* fp = fopen(pPath, "w");
    if (fp == NULL) {
        free(allCards);
        return FALSE;
    }

    for (int i = 0; i < total; i++) {
        fprintf(fp, "%s##%s##%d##%ld##%ld##%.2f##%ld##%d##%.2f##%d##%ld\n",
            allCards[i].aName, allCards[i].aPwd, allCards[i].nStatus,
            (long)allCards[i].tStart, (long)allCards[i].tEnd, allCards[i].fTotaluse,
            (long)allCards[i].tLastuse, allCards[i].nUseCount, allCards[i].fBalance,
            allCards[i].nDel, (long)allCards[i].tCancel);
    }
    fclose(fp);
    free(allCards);
    return TRUE;
}

// 按时间范围查询卡号
int getCardsByTimeRange(time_t tStart, time_t tEnd, char** pCardNames, int maxCount) {
    int total = getCardCount(CARDPATH);
    if (total <= 0) return 0;

    Card* all = (Card*)malloc(sizeof(Card) * total);
    if (all == NULL) return 0;

    if (!readCard(all, CARDPATH)) {
        free(all);
        return 0;
    }

    int found = 0;
    for (int i = 0; i < total && found < maxCount; i++) {
        if (all[i].nDel == 0 && all[i].tStart >= tStart && all[i].tStart <= tEnd) {
            strcpy(pCardNames[found], all[i].aName);
            found++;
        }
    }
    free(all);
    return found;
}