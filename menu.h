#pragma once

// 函数声明（8个主要功能）
void addCardFunc(void);           // 1.添加卡
void queryCardFunc(void);         // 2.查询卡
void cancelCardFunc(void);        // 3.注销卡/恢复卡
void logonFunc(void);             // 4.上机
void settleFunc(void);            // 5.下机
void addMoneyFunc(void);          // 6.充值
void refundMoneyFunc(void);       // 7.退费
void queryStatFunc(void);         // 8.查询统计

// 辅助函数
void queryBillingRecordFunc(void);     // 查询消费记录
void queryTotalProfitFunc(void);       // 统计营业额
void queryMonthlyProfitFunc(void);     // 统计月营业额
void showMainMenu(void);               // 显示主菜单
void showStatSubMenu(void);            // 显示统计子菜单