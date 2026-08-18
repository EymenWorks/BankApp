#ifndef LOAN_H
#define LOAN_H

#include "../User/User.h"
#include "../../Enums/Status.h"
class Bank;
class User;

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
	int nextPayment;
	Status status;
	
	void payInstallment(User& user, Bank& bank);
	double calculateInterest(double principalAmount, int creditScore);
	double calculateMonthlyPayment(double totalDebt, int time);
	double calculateLoan(int creditScore);
	Loan (int* loanID);
	Loan (int loanID);
	void calculateRemainings();
	void setStatus(Status status);
};

#endif
