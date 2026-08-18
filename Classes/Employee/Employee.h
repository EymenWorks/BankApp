#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "../Bank/Bank.h"
#include "../Loan/Loan.h"
#include "../User/User.h"

class Employee{
	public:
	int operation = 0;
	int input;
	void approveLoan (User& currentUser, Bank& bank, double requestedAmount, Loan loan, int Time);
	void evaluateLoan(User& user, Bank& bank, double requestedAmount);
	void createAccount(Bank& bank,User& user, int i, int* nextID);
	void closeAccount();
	void createCard();
	void closeCard();
};

#endif
