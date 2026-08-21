#ifndef LOAN_H
#define LOAN_H

#include "../User/User.h"
#include "../../Enums/Status.h"
#include "../../Enums/Currency.h"
#include "../Account/Account.h"
#include "../Bank/Bank.h"
#include "../Date/Date.h"
#include <string>

class Bank;
class User;
class Date;

class Loan{
	
	public:
	int id = 1;
	int paidMonths = 0;
	double max_amount;
	double principalAmount;
	double interestRate;
	double remainingDebt;
	double totalDebt;
	int	remainingInstallments;
	int	time;
	double monthlyPayment;
	Date nextPayment;
	Status status;
	std::string nextPayment2 = "Finished!";
	void payInstallment(User& user, Bank& bank, Date& date);
	double calculateInterest(double principalAmount, int creditScore);
	double calculateMonthlyPayment(double totalDebt, int time);
	double calculateLoan(int creditScore);
	Loan (int* loanID);
	Loan (int loanID);
	void calculateRemainings();
	void setStatus(Status status);
	void calculateNextPaymentDate(Date& currentDate);
};

#endif
