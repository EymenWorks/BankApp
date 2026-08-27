#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "../Bank/Bank.h"
#include "../Loan/Loan.h"
#include "../User/User.h"
#include "../BankCard/BankCard.h"
#include "../Date/Date.h"

class User;
class Bank;
class Loan;
class Date;

class Employee{
	public:
	int operation = 0;
	int input;
	void approveLoan (User& currentUser, Bank& bank, double requestedAmount, Loan loan, int Time, Date& date);
	void evaluateLoan(User& user, Bank& bank, double requestedAmount, Date& date);
	void createAccount(Bank& bank,User& user, int i, int* nextID);
	void closeAccount();
	void closeCard();
	void createCard(User& currentUser, int PIN, Date& date, Bank& bank);
};

#endif
