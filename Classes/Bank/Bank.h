#ifndef BANK_H
#define BANK_H

#include <map>
#include <iostream>
#include <fstream>
#include <functional>
#include "../../Enums/Currency.h"
#include "../../Enums/Status.h"
#include "../Transaction/Transaction.h"
#include "../Account/Account.h"
#include "../Loan/Loan.h"
#include "../Employee/Employee.h"
#include "../User/User.h"
#include "../Date/Date.h"
#include "../BankCard/BankCard.h"
#include "../ATM/ATM.h"

class User;
class Loan;
class Employee;
class ATM;

class Bank{
	std::map <Currency, double> exchange;
	public:
	Bank();
	double convertCurrency(Currency currencyFrom, Currency currencyTo, double amount);
	std::vector<User> users;
	std::vector<Employee> employees;
	std::vector<Transaction> transactions;
	std::vector<Account> accounts;
	std::vector<Loan> loans;
	std::vector<BankCard> cards;
	std::vector<ATM> ATMs;
	Results Transfer(Account& from,Account& to, double amount, Date& currentDate);
	void payLoans(Date& date);
	void saveDatas(Date& date);
	void loadDatas(Date& date);
};

#endif
