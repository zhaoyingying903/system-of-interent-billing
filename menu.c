#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "model.h"
#include "golbal.h"
#include "tool.h"
#include "cardservice.h"
#include "billing.service.h"

void showMainMenu(void) {
    printf("---------------------------------------\n");
    printf("欢迎进入计费管理系统ヾ(≧▽≦*)o\n");
    printf("---------------------------------------\n");
    printf("  1.添加卡\n");
    printf("  2. 查询卡\n");
    printf("  3. 注销卡/恢复卡\n");
    printf("  4. 上机\n");
    printf("  5. 下机\n");
    printf("  6. 充值\n");
    printf("  7. 退费\n");
    printf("  8. 查询统计\n");
    printf("  0. 退出系统\n");
    printf("---------------------------------------\n");
    printf("请选择：");
}

void showStatSubMenu(void) {
    printf("\n-------- 查询统计 --------\n");
    printf("1. 查询消费记录\n");
    printf("2. 统计营业额\n");
    printf("3. 统计月营业额\n");
    printf("0. 返回上级\n");
    printf("请选择：");
}

// 添加卡 
void addCardFunc() {
    Card card = { 0 };

    printf("\n---------- 添加卡 ----------\n");

    printf("请输入卡号（6位数字）：");
	if (scanf("%19s", card.aName) != 1) // 读取卡号输入,确保输入成功
    {
        while (getchar() != '\n');
        printf("输入失败\n");
        return;
    }
    while (getchar() != '\n');
	if (!validateCardNo(card.aName)) return;// 验证卡号为6位数字
	Card* existing = queryCard(card.aName);// 检查卡号是否已存在
    if (existing != NULL) {
        free(existing);
        printf("卡号已存在！\n");
        return;
    }

    printf("请输入密码（6-16位，数字+字母组合）：");
    if (scanf("%19s", card.aPwd) != 1) {
        while (getchar() != '\n');
        printf("输入失败\n");
        return;
	}// 验证密码格式正确
    while (getchar() != '\n');
    if (!validatePassword(card.aPwd)) return;

    printf("请输入开卡金额（元）：");
    if (scanf("%f", &card.fBalance) != 1) {
        while (getchar() != '\n');
        printf("金额输入失败\n");
        return;
    }
    while (getchar() != '\n');
    if (card.fBalance <= 0) {
        printf("开卡金额必须大于0！\n");
        return;
    }
    if (card.fBalance > MAX_BALANCE) {
        printf("开卡金额不能超过%.2f元！\n", MAX_BALANCE);
        return;
    }

    if (addCard(card)) {
        printf("添加成功！\n");
    }
    else {
        printf("添加失败！\n");
    }
	printf("请按任意键继续...\n");
	getchar();
}

// 查询卡 
void queryCardFunc(void) {
    printf("\n---------- 查询卡 ----------\n");
    printf("1. 精确查询（按卡号）\n");
    printf("2. 模糊查询（按卡号关键字）\n");
    printf("3. 按开卡时间范围查询\n");
    printf("请选择：");

    int choice = -1;
    if (scanf("%d", &choice) != 1) {
        while (getchar() != '\n');
        printf("输入错误\n");
        return;
    }
    while (getchar() != '\n');

    if (choice == 1) {
        char name[32] = { 0 };
        printf("请输入卡号：");
        if (scanf("%31s", name) != 1) {
            while (getchar() != '\n');
            return;
        }
        while (getchar() != '\n');

        Card* pCard = queryCard(name);
        if (pCard == NULL) {
            printf("未找到卡片：%s\n", name);
            return;
        }

        printf("\n---------- 卡片信息 ----------\n");
        printf("卡号：%s\n", pCard->aName);
        printf("状态：%s\n",
            pCard->nStatus == CARD_STATUS_IDLE ? "空闲" : pCard->nStatus == CARD_STATUS_USING ? "上机中" : "已注销");
        printf("余额：%.2f元\n", pCard->fBalance);
        printf("累计消费：%.2f元\n", pCard->fTotaluse);
        printf("使用次数：%d次\n", pCard->nUseCount);

        char timeStr[32];
        timeToString(pCard->tLastuse, timeStr);
        printf("最后使用时间：%s\n", timeStr);
        timeToString(pCard->tStart, timeStr);
        printf("开卡时间：%s\n", timeStr);
        if (pCard->nStatus == CARD_STATUS_CANCELLED) {
            timeToString(pCard->tCancel, timeStr);
            printf("注销时间：%s\n", timeStr);
        }
        printf("请按任意键继续...\n");
        getchar();
        free(pCard);
    }
    else if (choice == 2) {
        char keyword[32] = { 0 };
        printf("请输入关键字：");
        if (scanf("%31s", keyword) != 1) {
            while (getchar() != '\n');
            return;
        }
        while (getchar() != '\n');

        int count = 0;
        Card* cards = queryCards(keyword, &count);
        if (cards == NULL || count == 0) {
            printf("未找到匹配的卡片\n");
            return;
        }

        printf("\n找到 %d 张卡片：\n", count);
        printf("%-20s %-8s %-10s %-12s %-10s\n",
            "卡号", "状态", "余额(元)", "累计消费(元)", "使用次数");
        for (int i = 0; i < count; i++) {
            printf("%-20s %-8s %-10.2f %-12.2f %-10d\n",cards[i].aName, cards[i].nStatus == CARD_STATUS_IDLE ? "空闲" :cards[i].nStatus == CARD_STATUS_USING ? "上机中" : "已注销",cards[i].fBalance, cards[i].fTotaluse, cards[i].nUseCount);
        }
        printf("请按任意键继续...\n");
        getchar();
        free(cards);
    }
    else if (choice == 3) {
        char startStr[32] = { 0 }, endStr[32] = { 0 };
        printf("请输入开始日期 (YYYY-MM-DD)：");
        fgets(startStr, sizeof(startStr), stdin);
        startStr[strcspn(startStr, "\n")] = '\0';
        printf("请输入结束日期 (YYYY-MM-DD)：");
        fgets(endStr, sizeof(endStr), stdin);
        endStr[strcspn(endStr, "\n")] = '\0';

        // 将日期字符串补充时间为00:00:00和23:59:59
        char startDateTime[64] = { 0 };
        char endDateTime[64] = { 0 };
        sprintf(startDateTime, "%s 00:00", startStr);
        sprintf(endDateTime, "%s 23:59", endStr);

        time_t tStart = stringToTime(startDateTime);
        time_t tEnd = stringToTime(endDateTime);

        int count = 0;
        Card* cards = queryCardsByTimeRange(tStart, tEnd, &count);
        if (cards == NULL || count == 0) {
            printf("未找到该时间段内开的卡\n");
            return;
        }

        printf("\n时间段内共开卡 %d 张：\n", count);
        for (int i = 0; i < count; i++) {
            char timeStr[32];
            timeToString(cards[i].tStart, timeStr);
            printf("  %s - 开卡时间：%s\n", cards[i].aName, timeStr);
        }
        printf("请按任意键继续...\n");
        getchar();
        free(cards);
    }
    else {
        printf("无效选项\n");
    }
}

// 功能3：注销卡/恢复卡 
void cancelCardFunc(void) {
    printf("\n---------- 卡管理 ----------\n");
    printf("1. 注销卡\n");
    printf("2. 恢复注销卡\n");
    printf("请选择：");

    int choice = -1;
    if (scanf("%d", &choice) != 1) {
        while (getchar() != '\n');
        printf("输入错误\n");
        return;
    }
    while (getchar() != '\n');

    if (choice == 1) {
        char name[32] = { 0 }, pwd[32] = { 0 };
        printf("请输入卡号：");
        if (scanf("%31s", name) != 1) {
            while (getchar() != '\n');
            return;
        }
        while (getchar() != '\n');
        printf("请输入密码：");
        if (scanf("%31s", pwd) != 1) {
            while (getchar() != '\n');
            return;
        }
        while (getchar() != '\n');
		cancelCard(name, pwd);// 注销卡
        printf("请按任意键继续...\n");
        getchar();
    }
    else if (choice == 2) {
        char name[32] = { 0 };
        printf("请输入要恢复的卡号：");
        if (scanf("%31s", name) != 1) {
            while (getchar() != '\n');
            return;
        }
        while (getchar() != '\n');
		restoreCard(name);// 恢复卡
        printf("请按任意键继续...\n");
        getchar();
    }
    else {
        printf("无效选项\n");
        printf("请按任意键继续...\n");
        getchar();
    }
}

//上机
void logonFunc(void) {
    char name[32] = { 0 }, pwd[32] = { 0 };
    LogonInfo info = { 0 };

    printf("\n---------- 上机 ----------\n");
    printf("请输入卡号：");
    if (scanf("%31s", name) != 1) {
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');
    printf("请输入密码：");
    if (scanf("%31s", pwd) != 1) {
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

	doLogon(name, pwd, &info);// 上机
    printf("请按任意键继续...\n");
    getchar();
}

// 下机
void settleFunc(void) {
    char name[32] = { 0 }, pwd[32] = { 0 };
    SettleInfo info = { 0 };

    printf("\n---------- 下机 ----------\n");
    printf("请输入卡号：");
    if (scanf("%31s", name) != 1) {
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');
    printf("请输入密码：");
    if (scanf("%31s", pwd) != 1) {
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

	int result = doSettle(name, pwd, &info);// 下机
    if (result == 1) {
        char startStr[32], endStr[32];
        timeToString(info.tStart, startStr);
        timeToString(info.tEnd, endStr);
        printf("消费：%.2f元，剩余余额：%.2f元\n", info.fAmount, info.fBalance);
        printf("上机时间：%s\n", startStr);
        printf("下机时间：%s\n", endStr);
    }
    else if (result == 2) {
        printf("余额不足，无法下机！\n");
    }
    printf("请按任意键继续...\n");
    getchar();
}

// 充值 
void addMoneyFunc(void) {
    doAddMoney();
    printf("请按任意键继续...\n");
    getchar();
}

// 退费
void refundMoneyFunc(void) {
    doRefundMoney();
    printf("请按任意键继续...\n");
    getchar();
}

// 查询消费记录
void queryBillingRecordFunc(void) {
    char name[32] = { 0 };
    char startDate[32] = { 0 }, endDate[32] = { 0 };

    printf("\n---------- 消费记录查询 ----------\n");
    printf("请输入卡号（留空表示所有卡）：");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("请输入开始日期 (YYYY-MM-DD)：");
    fgets(startDate, sizeof(startDate), stdin);
    startDate[strcspn(startDate, "\n")] = '\0';

    printf("请输入结束日期 (YYYY-MM-DD)：");
    fgets(endDate, sizeof(endDate), stdin);
    endDate[strcspn(endDate, "\n")] = '\0';

    // 将日期转换为完整的时间范围
    char startDateTime[64] = { 0 };
    char endDateTime[64] = { 0 };
    sprintf(startDateTime, "%s 00:00", startDate);
    sprintf(endDateTime, "%s 23:59", endDate);

    time_t tStart = stringToTime(startDateTime);
    time_t tEnd = stringToTime(endDateTime);

    int count = 0;
    Billing* list = queryBillingsInRange((strlen(name) == 0) ? NULL : name, tStart, tEnd, &count);

    if (!list || count == 0) {
        printf("未找到符合条件的账单\n");
        if (list) free(list);
        return;
    }

    printf("\n共找到 %d 条记录：\n", count);
    printf("%-20s %-20s %-20s %-10s\n", "卡号", "上机时间", "下机时间", "金额(元)");
    for (int i = 0; i < count; i++) {
        char ts[32] = { 0 }, te[32] = { 0 };
        timeToString(list[i].tStart, ts);
        timeToString(list[i].tEnd, te);
        printf("%-20s %-20s %-20s %-10.2f\n", list[i].aCardName, ts, te, list[i].fAmount);
    }
    printf("请按任意键继续...\n");
    getchar();
    free(list);
}

// 统计营业额
void queryTotalProfitFunc(void) {
    char startDate[32] = { 0 }, endDate[32] = { 0 };
    printf("\n---------- 统计营业额 ----------\n");
    printf("请输入开始日期 (YYYY-MM-DD)：");
    fgets(startDate, sizeof(startDate), stdin);
    startDate[strcspn(startDate, "\n")] = '\0';
    printf("请输入结束日期 (YYYY-MM-DD)：");
    fgets(endDate, sizeof(endDate), stdin);
    endDate[strcspn(endDate, "\n")] = '\0';

    // 将日期转换为完整的时间范围
    char startDateTime[64] = { 0 };
    char endDateTime[64] = { 0 };
    sprintf(startDateTime, "%s 00:00", startDate);
    sprintf(endDateTime, "%s 23:59", endDate);

    time_t tStart = stringToTime(startDateTime);
    time_t tEnd = stringToTime(endDateTime);

    StatInfo stat = getStatInfo(tStart, tEnd);

    printf("\n========== 统计结果 ==========\n");
    printf("统计时间段：%s 至 %s\n", startDate, endDate);
    printf("总营业额：%.2f元（共%d笔）\n", stat.fTotalBilling, stat.nBillingCount);
    printf("总充值金额：%.2f元（共%d笔）\n", stat.fTotalRecharge, stat.nRechargeCount);
    printf("总退费金额：%.2f元（共%d笔）\n", stat.fTotalRefund, stat.nRefundCount);
    printf("净现金流：%.2f元\n", stat.fNetCashFlow);
    printf("请按任意键继续...\n");
    getchar();
}

//统计月营业额 
void queryMonthlyProfitFunc(void) {
    int year = 0;
    printf("\n---------- 统计月营业额 ----------\n");
    printf("请输入年份（如2026）：");
    if (scanf("%d", &year) != 1) {
        while (getchar() != '\n');
        printf("输入错误\n");
        return;
    }
    while (getchar() != '\n');

    int count = 0;
	MonthlyStat* monthly = getMonthlyStats(year, &count);// 获取月度统计数据

    if (monthly == NULL || count == 0) {
        printf("暂无数据\n");
        if (monthly) free(monthly);
        return;
    }

    printf("\n-----------%d年月度统计 -----------\n", year);
    printf("%-10s %-12s %-8s %-12s %-8s\n","月份", "营业额(元)", "账单数", "充值(元)", "退费(元)");
    for (int i = 0; i < count; i++) {
        if (monthly[i].fBilling > 0 || monthly[i].fRecharge > 0 || monthly[i].fRefund > 0) {
            printf("%d年%02d月  %-12.2f %-8d %-12.2f %-8.2f\n", monthly[i].nYear, monthly[i].nMonth,monthly[i].fBilling, monthly[i].nBillingCount,monthly[i].fRecharge, monthly[i].fRefund);
        }
    }
    printf("请按任意键继续...\n");
    getchar();
    free(monthly);
}


// 查询统计
void queryStatFunc(void) {
    int subChoice = -1;

    do {
        showStatSubMenu();

        if (scanf("%d", &subChoice) != 1) {
            while (getchar() != '\n');
            printf("输入错误\n");
            continue;
        }
        while (getchar() != '\n');

        switch (subChoice) {
		case 1: queryBillingRecordFunc(); break;// 查询消费记录
		case 2: queryTotalProfitFunc(); break;// 统计营业额
		case 3: queryMonthlyProfitFunc(); break;// 统计月营业额
        case 0: break;
        default: printf("无效选项！\n");
        }
    } while (subChoice != 0);
    printf("请按任意键继续...\n");
    getchar();
}