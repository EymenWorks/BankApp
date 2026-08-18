#ifndef BANK_H
#define BANK_H

#include <map>
#include <chrono>
#include <thread>
#include <iostream>
#include <fstream>
#include "../../Enums/Currency.h"
#include "../../Enums/Status.h"
#include "../Transaction/Transaction.h"
#include "../Account/Account.h"
#include "../Loan/Loan.h"
#include "../Employee/Employee.h"
#include "../User/User.h"

class User;
class Loan;
class Employee;

class Bank{
	int currentMonth = 1;
	std::map <Currency, double> exchange;
	public:
	Bank();
	double convertCurrency(Currency currencyFrom, Currency currencyTo, double amount);
	std::vector<User> users;
	std::vector<Employee> employees;
	std::vector<Transaction> transactions;
	std::vector<Account> accounts;
	std::vector<Loan> loans;
	void nextMonth();
	const std::chrono::minutes MONTH_DURATION = std::chrono::minutes(2);
	void timeSystem ();
	Results Transfer(Account& from,Account& to, double amount);
	void saveDatas();
	void loadDatas();
};

#endif
