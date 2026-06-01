#pragma once
#include <string>
#include <vector>

//交易记录
struct Transaction {
    std::string time;             // 交易时间
    std::string type;             // 存款 / 取款 / 转账转出 / 转账转入
    double amount;                // 交易金额
    Transaction* next;            // 指向下一笔交易
};

// 银行账户结构体
struct Account {
    std::string accountNumber;    // 账号
    std::string password;         // 密码
    std::string name;             // 户主姓名
    double balance;               // 当前余额
    bool isFrozen;                // 是否冻结（true=冻结）
    Transaction* transHead;       // 交易记录链表的头
};

// 1. 交易流水管理
void initTransactionList(Account* acc);                                   // 初始化空链表
void addTransaction(Account* acc, const std::string& type, double amount);
void showTransactions(Account* acc);                                      // 打印交易流水
void freeTransactions(Account* acc);                                      // 释放链表内存

// 2. 冻结状态管理
void freezeAccount(Account* acc);
void unfreezeAccount(Account* acc);
bool isFrozen(Account* acc);                                              // 返回 true 表示冻结

// 3. 持久化（文件读写）
void saveAccountsToFile( const std::vector<Account*>& accounts);
void loadAccountsFromFile(std::vector<Account*>& accounts);

std::string getTime();