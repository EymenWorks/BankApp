#ifndef ACCOUNT_H
#define ACCOUNT_H

#include "../../Enums/Results.h"
#include "../../Enums/Currency.h"
#include "../Transaction/Transaction.h"
#include "../Date/Date.h"
#include <vector>

class Account{
	public:
	int transactionCounter = 1;
	double balance;
	int id;
	Currency currency;
	std::vector<Transaction> transactions;
	
	void freezeAcc();
	void unfreezeAcc();
	Account (int currencyDecision, int* nextID);
	Account (int accountID, int currencyDecision, double Balance);
	Results withdraw(double amount, Date& currentDate);
	Results deposit(double amount, Date& currentDate);
	void billPayment();
	double getBalance();
	void adjustBalance(double amount);
	std::string type_of_account();
	Currency getCurrency();
	int getID();
	void setCounter(int value);
};

#endif
