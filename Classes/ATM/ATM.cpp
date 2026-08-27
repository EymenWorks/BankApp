#include "ATM.h"

std::string ATM::getLocation(){
	return location;
}

void ATM::printReceipt(std::string decision, double amount, Date& date, Bank& bank, int userID, int thatAccount){
	std::cout << "Date:" << date.getDate() << "\n";
	std::cout << "Type:" << decision << "\n";
	std::cout << "Amount:" << amount << "\n";
	
	Transaction newTransaction(&bank.users[userID-1].userAccounts[thatAccount]->transactionCounter);
	newTransaction.date.setMonth(date.getMonth());
	newTransaction.date.setYear(date.getYear());
	newTransaction.amount = amount;
	newTransaction.type = decision;
	bank.users[userID-1].userAccounts[thatAccount]->transactions.push_back(newTransaction);
}

Results ATM::withdraw(double amount, int userID, Bank& bank, Date& date){
	if (bank.users[userID-1].userAccounts.size() == 0){
		return Results::NoAccount;
	}
	int thatAccount = 100;
	for (int i = 0; i < bank.users[userID-1].userAccounts.size(); i++){
		if (currency_type == bank.users[userID-1].userAccounts[i]->getCurrency()){
			thatAccount = i;
			break;
		}
	}
	if (thatAccount == 100){
		return Results::NoAccount;
	}
	if (bank.users[userID-1].userAccounts[thatAccount]->getBalance() - amount < 0){
		return Results::InsufficientFunds;
	}
	else if (amount <= cash){
		cash -= amount;
		bank.users[userID-1].userAccounts[thatAccount]->adjustBalance(-amount);
		printReceipt("withdraw", amount, date, bank, userID, thatAccount);
		return Results::Success;	
	}
	else {
		return Results::ATMOutOfCash;
	}
}

Results ATM::deposit(double amount, int userID, Bank& bank, Date& date){
	if (bank.users[userID-1].userAccounts.size() == 0){
		return Results::NoAccount;
	}
	int thatAccount = 100;
	for (int i = 0; i < bank.users[userID-1].userAccounts.size(); i++){
		if (currency_type == bank.users[userID-1].userAccounts[i]->getCurrency()){
			thatAccount = i;
			break;
		}
	}
	if (thatAccount == 100){
		return Results::NoAccount;
	}
	if (amount+cash <= maximum_cash_capacity){
		cash += amount;
		bank.users[userID-1].userAccounts[thatAccount]->adjustBalance(amount);
		printReceipt("deposit", amount, date, bank, userID, thatAccount);
		return Results::Success;
	} else {
		return Results::CashDepositNotAllowed;
	}
}
ATM::ATM(double max_cc, double cash, Currency currency, std::string location){
	maximum_cash_capacity = max_cc;
	this->cash = cash;
	currency_type = currency;
	this->location = location;
}


