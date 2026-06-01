#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include "bank.h"
#include<ctime>
#include<fstream>
using namespace std;

void initTransactionList(Account* acc) {
	if (acc != NULL)
		acc->transHead = NULL;
}

void addTransaction(Account* acc, const string& type, double amount) {
	if (acc == nullptr) return;

	string time = getTime();

	Transaction* Newtran = new Transaction;
	Newtran->time = time;
	Newtran->type = type;
	Newtran->amount = amount;
	Newtran->next = acc->transHead;
	acc->transHead = Newtran;
}

void showTransactions(Account* acc) {
	if (acc == NULL || acc->transHead == NULL) {
		cout << "该账户无交易记录。"<<endl;
		return;
	}

	Transaction* p = acc->transHead;
	cout << "======== 账户 " << acc->accountNumber << " 交易流水 ========"<<endl;

	while (p != NULL) {
		cout << "交易时间: " << p->time << "交易类型: " << p->type
			<< "交易金额: " << p->amount << endl;
		p = p->next;
	}

	cout << "========================================="<<endl;
}

void freeTransactions(Account* acc) {
	if (acc == NULL) return;

	Transaction* p = acc->transHead;
	while (p != NULL) {
		Transaction* next = p->next;
		delete p;
		p = next;
	}
	
	acc->transHead = NULL;
}

void freezeAccount(Account* acc) {
	if(acc != NULL)
		acc->isFrozen = true;
}

void unfreezeAccount(Account* acc) {
	if (acc != NULL)
		acc->isFrozen = false;
}

bool isFrozen(Account* acc) {
	return acc->isFrozen;
}

void saveAccountsToFile(const vector<Account*>& accounts) {
	ofstream ofs("transaction_history.txt");

	if (!ofs) {
		cout << "文件打开失败" << endl;
		return;
	}

	for (int i = 0;i <(int)accounts.size();i++) {
		Account* acc = accounts[i];

		ofs << acc->accountNumber << " "
			<< acc->name << " "
			<< acc->password << " "
			<< acc->balance << " "
			<< (acc->isFrozen ? true : false) << endl;

		Transaction* p = acc->transHead;
		int transactionnum = 0;

		while (p != NULL) {
			transactionnum++;

			p = p->next;
		}
		ofs << transactionnum << endl;

		p = acc->transHead;
		while (p != nullptr) {
			ofs << p->time << " "
				<< p->type << " "
				<< p->amount << endl;
			p = p->next;
		}
	}
	ofs.close();
}

void loadAccountsFromFile(vector<Account*>& accounts) {
	ifstream ifs("transaction_history.txt");
	if (!ifs) {
		return;
	}

	for (int i = 0;i < (int)accounts.size();i++) {
		freeTransactions(accounts[i]);
		delete accounts[i];
	}
	accounts.clear();

	Account* acc = nullptr;
	string accNum;
	while (ifs >> accNum) {
		acc = new Account;
		acc->accountNumber = accNum;

		ifs >> acc->name >> acc->password >> acc->balance;
		int frozenFlag;
		ifs >> frozenFlag;
		acc->isFrozen = (frozenFlag != 0);
		acc->transHead = nullptr;

		int transCount;
		ifs >> transCount;

		for (int i = 0; i < transCount; ++i) {
			Transaction* trans = new Transaction();
			ifs >> trans->time >> trans->type >> trans->amount;

			trans->next = acc->transHead;
			acc->transHead = trans;
		}

		accounts.push_back(acc);
	}
	ifs.close();
}

string getTime() {
	time_t now = std::time(nullptr);
	string s = std::ctime(&now);
	if (!s.empty()) s.pop_back();
	return s;
}