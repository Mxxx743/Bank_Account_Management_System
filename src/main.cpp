#include "bank.h"
#include <iostream>
#include <algorithm>
#include <string>
using namespace std;

vector<Account*>accounts;

Account* findAccount(const string& number);
void createAccount(const string& number, const string& password,
    const string& name, double initBalance);
void deleteAccount(Account* acc);
void deposit(Account* acc, double amount);
void withdraw(Account* acc, double amount);
bool transfer(Account* from, Account* to, double amount);
void printAccountInfo(Account* acc);

int main() {
    // 启动时加载持久化数据
    loadAccountsFromFile(accounts);

    int choice;
    string accNum,pwd, name, destNum;
    double amount;
    Account* acc = nullptr;
    Account* dest = nullptr;

    while (true) {
        cout << "\n========== 银行账户管理系统 ==========" << endl;
        cout << "1. 开户" << endl;
        cout << "2. 存款" << endl;
        cout << "3. 取款" << endl;
        cout << "4. 转账" << endl;
        cout << "5. 销户" << endl;
        cout << "6. 冻结账户" << endl;
        cout << "7. 解冻账户" << endl;
        cout << "8. 查看账户信息（含交易流水）" << endl;
        cout << "9. 查看所有账户列表" << endl;
        cout << "0. 退出并保存" << endl;
        cout << "请选择: ";
        cin >> choice;

        switch (choice) {
        case 1: { // 开户
            cout << "请输入账号: ";
            cin >> accNum;
            cout << "请输入密码: ";
            cin >> pwd;
            cout << "请输入姓名: ";
            cin >> name;
            cout << "请输入初始余额: ";
            cin >> amount;
            createAccount(accNum, pwd, name, amount);
            break;
        }
        case 2: { // 存款
            cout << "请输入账号: ";
            cin >> accNum;
            acc = findAccount(accNum);
            if (!acc) {
                cout << "账号不存在！" << endl;
                system("pause");
                system("cls");
                break;
            }
            cout << "请输入密码: ";
            cin >> pwd;
            if (acc->password != pwd) {
                cout << "密码错误！" << endl;
                system("pause");
                system("cls");
                break;
            }
            cout << "请输入存款金额: ";
            cin >> amount;
            deposit(acc, amount);
            break;
        }
        case 3: { // 取款
            cout << "请输入账号: ";
            cin >> accNum;
            acc = findAccount(accNum);
            if (!acc) {
                cout << "账号不存在！" << endl;
                system("pause");
                system("cls");
                break;
            }
            cout << "请输入密码: ";
            cin >> pwd;
            if (acc->password != pwd) {
                cout << "密码错误！" << endl;
                system("pause");
                system("cls");
                break;
            }
            cout << "请输入取款金额: ";
            cin >> amount;
            withdraw(acc, amount);
            break;
        }
        case 4: { // 转账
            cout << "请输入转出账号: ";
            cin >> accNum;
            acc = findAccount(accNum);
            if (!acc) {
                cout << "转出账号不存在！" << endl;
                system("pause");
                system("cls");
                break;
            }
            cout << "请输入密码: ";
            cin >> pwd;
            if (acc->password != pwd) {
                cout << "密码错误！" << endl;
                system("pause");
                system("cls");
                break;
            }
            cout << "请输入转入账号: ";
            cin >> destNum;
            dest = findAccount(destNum);
            if (!dest) {
                cout << "转入账号不存在！" << endl;
                system("pause");
                system("cls");
                break;
            }
            cout << "请输入转账金额: ";
            cin >> amount;
            transfer(acc, dest, amount);
            break;
        }
        case 5: { // 销户
            cout << "请输入账号: ";
            cin >> accNum;
            acc = findAccount(accNum);
            if (!acc) {
                cout << "账号不存在！" << endl;
                system("pause");
                system("cls");
                break;
            }
            cout << "请输入密码: ";
            cin >> pwd;
            if (acc->password != pwd) {
                cout << "密码错误！" << endl;
                system("pause");
                system("cls");
                break;
            }
            deleteAccount(acc);
            break;
        }
        case 6: { // 冻结
            cout << "请输入账号: ";
            cin >> accNum;
            acc = findAccount(accNum);
            if (!acc) {
                cout << "账号不存在！" << endl;
                system("pause");
                system("cls");
                break;
            }
            cout << "请输入密码: ";
            cin >> pwd;
            if (acc->password != pwd) {
                cout << "密码错误！" << endl;
                system("pause");
                system("cls");
                break;
            }
            freezeAccount(acc);
            cout << "账户已冻结。" << endl;
            system("pause");
            system("cls");
            break;
        }
        case 7: { // 解冻
            cout << "请输入账号: ";
            cin >> accNum;
            acc = findAccount(accNum);
            if (!acc) {
                cout << "账号不存在！" << endl;
                system("pause");
                system("cls");
                break;
            }
            cout << "请输入密码: ";
            cin >> pwd;
            if (acc->password != pwd) {
                cout << "密码错误！" << endl;
                system("pause");
                system("cls");
                break;
            }
            unfreezeAccount(acc);
            cout << "账户已解冻。" << endl;
            system("pause");
            system("cls");
            break;
        }
        case 8: { // 查看账户详情
            cout << "请输入账号: ";
            cin >> accNum;
            acc = findAccount(accNum);
            if (!acc) {
                cout << "账号不存在！" << endl;
                system("pause");
                system("cls");
                break;
            }
            cout << "请输入密码: ";
            cin >> pwd;
            if (acc->password != pwd) {
                cout << "密码错误！" << endl;
                system("pause");
                system("cls");
                break;
            }
            printAccountInfo(acc);
            break;
        }
        case 9: { // 查看所有账户列表
            if (accounts.empty()) {
                cout << "当前没有任何账户。" << endl;
                system("pause");
                system("cls");
            }
            else {
                cout << "\n====== 所有账户列表 ======" << endl;
                for (Account* a : accounts) {
                    cout << "账号: " << a->accountNumber << " 姓名: " << a->name
                        << " 余额: " << a->balance << " 状态: "
                        << (a->isFrozen ? "冻结" : "正常") << endl;
                }
            }
            system("pause");
            system("cls");
            break;
        }
        case 0: { // 退出并保存
            saveAccountsToFile(accounts);
            cout << "数据已保存，系统退出。" << endl;
            // 释放所有账户内存（防止泄漏）
            for (Account* a : accounts) {
                freeTransactions(a);
                delete a;
            }
            accounts.clear();
            return 0;
        }
        default:
            cout << "无效选择，请重新输入。" << endl;
            system("pause");
            system("cls");
        }
    }
    return 0;
}

Account* findAccount(const string& number) {
    for (Account* acc : accounts) {
        if (acc->accountNumber == number) {
            return acc;
        }
    }
    return nullptr;
}

void createAccount(const string& number, const string& password,
    const string& name, double initBalance) {
    if (findAccount(number) != nullptr) {
        cout << "开户失败: 账号 " << number << " 已存在！" << endl;
        system("pause");
        system("cls");
        return;
    }
    if (initBalance < 0) {
        cout << "开户失败: 初始余额不能为负数！" << endl;
        system("pause");
        system("cls");
        return;
    }
    Account* newAcc = new Account;
    newAcc->accountNumber = number;
    newAcc->password = password;
    newAcc->name = name;
    newAcc->balance = initBalance;
    newAcc->isFrozen = false;
    initTransactionList(newAcc);
    accounts.push_back(newAcc);
    system("pause");
    system("cls");
}

void deleteAccount(Account* acc) {
    if (acc == nullptr) return;
    if (acc->balance != 0) {
        cout << "销户失败: 账户余额不为0（当前余额 " << acc->balance
            << "），无法注销！" << endl;
        system("pause");
        system("cls");
        return;
    }
    // 从vector中移除
    auto it = find(accounts.begin(), accounts.end(), acc);
    if (it != accounts.end()) {
        accounts.erase(it);
    }
    // 释放交易链表内存
    freeTransactions(acc);
    delete acc;
    cout << "销户成功！" << endl;
    system("pause");
    system("cls");
}

void deposit(Account* acc, double amount) {
    if (acc == nullptr) {
        cout << "存款失败: 账户不存在！" << endl;
        system("pause");
        system("cls");
        return;
    }
    if (isFrozen(acc)) {
        cout << "存款失败: 账户已被冻结！" << endl;
        system("pause");
        system("cls");
        return;
    }
    if (amount <= 0) {
        cout << "存款金额必须大于0！" << endl;
        system("pause");
        system("cls");
        return;
    }
    acc->balance += amount;
    // 记录交易流水
    addTransaction(acc, "存款", amount);
    cout << "存款成功! 当前余额: " << acc->balance << endl;
    system("pause");
    system("cls");
}

void withdraw(Account* acc, double amount) {
    if (acc == nullptr) {
        cout << "取款失败: 账户不存在！" << endl;
        system("pause");
        system("cls");
        return;
    }
    if (isFrozen(acc)) {
        cout << "取款失败: 账户已被冻结！" << endl;
        system("pause");
        system("cls");
        return;
    }
    if (amount <= 0) {
        cout << "取款金额必须大于0！" << endl;
        system("pause");
        system("cls");
        return;
    }
    if (acc->balance < amount) {
        cout << "取款失败: 余额不足！当前余额: " << acc->balance
            << "，请求金额: " << amount << endl;
        system("pause");
        system("cls");
        return;
    }
    acc->balance -= amount;
    // 记录交易流水
    addTransaction(acc, "取款", amount);
    cout << "取款成功! 当前余额: " << acc->balance << endl;
    system("pause");
    system("cls");
}

bool transfer(Account* from, Account* to, double amount) {
    if (from == nullptr || to == nullptr) {
        cout << "转账失败: 转出账户或转入账户不存在！" << endl;
        system("pause");
        system("cls");
        return false;
    }
    if (from->accountNumber == to->accountNumber) {
        cout << "转账失败: 不能给自己转账！" << endl;
        system("pause");
        system("cls");
        return false;
    }
    if (isFrozen(from)) {
        cout << "转账失败: 转出账户已被冻结！" << endl;
        system("pause");
        system("cls");
        return false;
    }
    if (isFrozen(to)) {
        cout << "转账失败: 转入账户已被冻结！" << endl;
        system("pause");
        system("cls");
        return false;
    }
    if (amount <= 0) {
        cout << "转账金额必须大于0！" << endl;
        system("pause");
        system("cls");
        return false;
    }
    if (from->balance < amount) {
        cout << "转账失败: 余额不足！当前余额: " << from->balance
            << "，转账金额: " << amount << endl;
        system("pause");
        system("cls");
        return false;
    }
    from->balance -= amount;
    to->balance += amount;
    addTransaction(from, "转账转出", amount);
    addTransaction(to, "转账转入", amount);
    cout << "转账成功！从 " << from->accountNumber << " 向 "
        << to->accountNumber << " 转账 " << amount << " 元。" << endl;
    system("pause");
    system("cls");
    return true;
}

void printAccountInfo(Account* acc) {
    if (acc == nullptr) {
        cout << "账户不存在！" << endl;
        system("pause");
        system("cls");
        return;
    }
    cout << "\n========== 账户详情 ==========" << endl;
    cout << "账号: " << acc->accountNumber << endl;
    cout << "姓名: " << acc->name << endl;
    cout << "余额: " << acc->balance << endl;
    cout << "状态: " << (acc->isFrozen ? "冻结" : "正常") << endl;
    cout << "========== 交易流水 ==========" << endl;
    showTransactions(acc);
    cout << "===============================" << endl;
    system("pause");
    system("cls");
}
