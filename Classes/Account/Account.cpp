#include "Account.h"

Account::Account (int currencyDecision, int* nextID){
	id = *nextID;
	balance = 0.0;
	currency = static_cast<Currency>(currencyDecision);
	(*nextID)++;
}

Account::Account (int accountID, int currencyDecision, double Balance){
	id = accountID;
	balance = Balance;
	currency = static_cast<Currency>(currencyDecision);
}

Results Account::withdraw(double amount, Date& currentDate){
	if (amount > 0){
		if (balance >= amount){
			balance -= amount;
			Transaction transaction(&transactionCounter);
			transaction.amount = amount;
			transaction.type = "withdraw";
			transaction.date.setMonth(currentDate.getMonth());
			transaction.date.setYear(currentDate.getYear());
			transactions.push_back(transaction);
			return Results::Success;
		}
		else {
			return Results::InsufficientFunds;
		}
	} 
	else {
		return Results::InvalidAmount;
	}
}

Results Account::deposit(double amount, Date& currentDate){
	if (amount > 0){
		balance += amount;
		Transaction transaction(&transactionCounter);
		transaction.amount = amount;
		transaction.type = "deposit";
		transaction.date.setMonth(currentDate.getMonth());
		transaction.date.setYear(currentDate.getYear());
		transactions.push_back(transaction);
		return Results::Success;
	} else {
		return Results::InvalidAmount;
	}
}

double Account::getBalance(){
	return balance;
}

void Account::adjustBalance(double amount){
	balance += amount;	
}

std::string Account::type_of_account(){
	std::string type_of_currency;
	switch (currency){
		case Currency::USD: type_of_currency = "USD"; break;
		case Currency::EUR: type_of_currency = "EUR"; break;
		case Currency::GBP: type_of_currency = "GBP"; break;
		case Currency::TRY: type_of_currency = "TRY"; break;
	}
	return type_of_currency;	
}

Currency Account::getCurrency(){
	return currency;
}

void Account::setCounter(int value){
	transactionCounter = value;
}

int Account::getID(){
	return id;
}
