#include "Loan.h"

void Loan::calculateNextPaymentDate(Date& currentDate){
	if (nextPayment.getDate() == "1 Jan 2000"){
		nextPayment.setYear(currentDate.getYear());
		nextPayment.setMonth(currentDate.getMonth()+1);
	} else {
		nextPayment.setYear(currentDate.getYear());
		nextPayment.setMonth(nextPayment.getMonth()+1);
	}
}

void Loan::payInstallment(User& user, Bank& bank, Date& date){
	if (status != Status::Active) return;
	bool USDAccountExist = false;
	int Account_USD_Number;
	for (int j = 0; j < user.userAccounts.size(); j++){
		if (user.userAccounts[j]->getCurrency() == Currency::USD){
			USDAccountExist = true;
			Account_USD_Number = j;
			break;
		}
	}
	if (USDAccountExist) {
		if (user.userAccounts[Account_USD_Number]->getBalance() < monthlyPayment){
			setStatus(Status::Defaulted);
			user.creditScore -= 50;
		}
		else {
			user.userAccounts[Account_USD_Number]->adjustBalance(-monthlyPayment);
			paidMonths++;
			if (paidMonths == time){
				user.creditScore += 10;
				setStatus(Status::PaidOff);
				calculateRemainings();
			} else {
				calculateNextPaymentDate(date);
				calculateRemainings();
			}
		}
	} else {
		double convertedMonthlyPayment = bank.convertCurrency(Currency::USD, user.userAccounts[0]->getCurrency(), monthlyPayment);
		if (user.userAccounts[0]->getBalance() < convertedMonthlyPayment){
			setStatus(Status::Defaulted);
			user.creditScore -= 50;
		} else {
			user.userAccounts[0]->adjustBalance(-convertedMonthlyPayment);
			paidMonths++;
			if (paidMonths == time){
				user.creditScore += 10;
				setStatus (Status::PaidOff);
				calculateRemainings();
			} else {
				calculateNextPaymentDate(date);
				calculateRemainings();
			}
		}
	}
}

Loan::Loan (int* loanID){
	id = *loanID;
	(*loanID)++;
}
	
Loan::Loan (int loanID){
	id = loanID;
}

void Loan::calculateRemainings(){
	remainingInstallments = time - paidMonths;
	remainingDebt = remainingInstallments * monthlyPayment;
}
void Loan::setStatus(Status status){
	this->status = status;
}

double Loan::calculateMonthlyPayment(double totalDebt, int time){
	return totalDebt / time;
}
double Loan::calculateLoan(int creditScore){
	if (creditScore > 850){
		creditScore = 850;
	}
	
	if (300 < creditScore && creditScore < 450){
		return 10000; //USD
	}
	else if (450 <= creditScore && creditScore < 700){
		return 20000; //USD
	}
	else if (700 <= creditScore && creditScore <= 850){
		return 35000; //USD
	}
	return 0;
}

double Loan::calculateInterest(double principalAmount, int creditScore){
	if (300 < creditScore && creditScore < 450){
		return 20;
	} else if (450 <= creditScore && creditScore < 600){
		return 15;
	} else if (600 <= creditScore && creditScore < 750){
		return 10;
	} else if (750 <= creditScore && creditScore <= 850){
		return 8;
	}
}

