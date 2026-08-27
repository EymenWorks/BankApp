#include "Bank.h"

Bank::Bank(){
	exchange.insert({Currency::USD, 1.0});
	exchange.insert({Currency::EUR, 1.16});
	exchange.insert({Currency::GBP, 1.35});
	exchange.insert({Currency::TRY, 0.021});
}

double Bank::convertCurrency(Currency currencyFrom, Currency currencyTo, double amount){
	if (currencyFrom == currencyTo) return amount;
	double amountInUsd = amount * exchange[currencyFrom];
	double converted = amountInUsd / exchange[currencyTo];
	return converted;
}

Results Bank::Transfer(Account& from,Account& to, double amount, Date& currentDate){
	if (from.id == to.id) return Results::SameAccountTransfer;
	else {
		if (amount > 0){
			if (from.getBalance() >= amount){
				from.adjustBalance(-amount);
				Transaction transaction(&from.transactionCounter);
				transaction.amount = amount;
				transaction.type = "Transfer Out";
				transaction.date.setMonth(currentDate.getMonth());
				transaction.date.setYear(currentDate.getYear());
				from.transactions.push_back(transaction);
				amount = convertCurrency(from.getCurrency(),to.getCurrency(), amount);
				to.adjustBalance(amount);
				Transaction transaction1(&to.transactionCounter);
				transaction1.amount = amount;
				transaction1.type = "Transfer In";
				to.transactions.push_back(transaction1);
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
}

void Bank::payLoans(Date& date){
	for (int i = 0; i < users.size(); i++){
		if (users[i].userLoans.size() == 0){
			continue;
		} else {
			for (int j = 0; j < users[i].userLoans.size(); j++){
				if (users[i].userLoans[j]->status == Status::Active){
					users[i].userLoans[j]->payInstallment(users[i], *this, date);
				} else {
					continue;
				}
			}
		}
	}
}

void Bank::saveDatas(Date& currentDate){
	std::ofstream save_datas("Datas.txt");
	save_datas << currentDate.getMonth() << "\n"; // Date
	save_datas << currentDate.getYear() << "\n";
	for (int i = 0; i < users.size(); i++){ // Users
		save_datas << users[i].id << "\n";
		save_datas << users[i].Name << "\n";
		save_datas << users[i].Password << "\n";
		save_datas << users[i].creditScore << "\n";
		int size_of_cards = users[i].userCards.size(); // User's BankCards
		save_datas << size_of_cards << "\n";
		for (int cardCount = 0; cardCount < users[i].userCards.size(); cardCount++){
			save_datas << users[i].userCards[cardCount].userID << "\n";
			save_datas << users[i].userCards[cardCount].cardNumber << "\n";
			save_datas << users[i].userCards[cardCount].cvv << "\n";
			save_datas << users[i].userCards[cardCount].expiry << "\n";
			save_datas << users[i].userCards[cardCount].PIN << "\n";
		}
		int number_of_loans = users[i].userLoans.size();
		save_datas << number_of_loans << "\n";
		for (int loanCount = 0; loanCount < users[i].userLoans.size(); loanCount++){ // User's loans
			save_datas << users[i].userLoans[loanCount]->id << "\n";
			int convertStatus = static_cast<int>(users[i].userLoans[loanCount]->status);
			save_datas << convertStatus << "\n";
			save_datas << users[i].userLoans[loanCount]->principalAmount << "\n";
			save_datas << users[i].userLoans[loanCount]->interestRate << "\n";
			save_datas << users[i].userLoans[loanCount]->totalDebt << "\n";
			save_datas << users[i].userLoans[loanCount]->time << "\n";
			save_datas << users[i].userLoans[loanCount]->monthlyPayment << "\n";
			save_datas << users[i].userLoans[loanCount]->remainingDebt << "\n";
			save_datas << users[i].userLoans[loanCount]->remainingInstallments << "\n";
			save_datas << users[i].userLoans[loanCount]->paidMonths << "\n";
		}
		int number_of_accounts = users[i].userAccounts.size();
		save_datas << number_of_accounts << "\n";
		for (int j = 0; j < users[i].userAccounts.size(); j++){  // User's Accounts
			save_datas << users[i].userAccounts[j]->id << "\n";
			int currencyDecision = static_cast<int>(users[i].userAccounts[j]->getCurrency());
			save_datas << currencyDecision << "\n";
			save_datas << users[i].userAccounts[j]->balance << "\n";
			int number_of_transactions = users[i].userAccounts[j]->transactions.size();
			save_datas << number_of_transactions << "\n";
			for (int k = 0; k < users[i].userAccounts[j]->transactions.size(); k++){ // User's Account's Transactions
				save_datas << users[i].userAccounts[j]->transactions[k].id << "\n";
				save_datas << users[i].userAccounts[j]->transactions[k].date.getMonth() << "\n";
				save_datas << users[i].userAccounts[j]->transactions[k].date.getYear() << "\n";
				save_datas << users[i].userAccounts[j]->transactions[k].amount << "\n";
				save_datas << users[i].userAccounts[j]->transactions[k].type << "\n";
			}
		}
	}
}

void Bank::loadDatas(Date& date){
	std::ifstream load_datas("Datas.txt");
	if (load_datas.is_open()){
		int thatDateMonth = 1;
		int thatDateYear = 2000;
		int userID;
		std::string userName;
		int accountNumber;
		int	loanNumber;
		int transactionNumber;
		int accountID;
		int transactionID;
		int loanID;
		int accountCurrency;
		int creditScore;
		std::string transactionType;
		double accountBalance;
		double transactionAmount;
		std::string myPassword;
		int transactionMonth;
		int transactionYear;
		int cardSize;
		load_datas >> thatDateMonth;
		load_datas >> thatDateYear;
		date.setMonth(thatDateMonth);
		date.setYear(thatDateYear);
		while (load_datas >> userID){
			load_datas.ignore();
			getline (load_datas, userName);
			load_datas >> myPassword;
			load_datas >> creditScore;
			User u1 (userID,userName,myPassword, creditScore);
			users.push_back(u1);
			load_datas >> cardSize;
			for (int i = 0; i < cardSize; i++){
				BankCard newCard;
				load_datas >> newCard.userID;
				load_datas >> newCard.cardNumber;
				load_datas >> newCard.cvv;
				load_datas >> newCard.expiry;
				load_datas >> newCard.PIN;
				users.back().userCards.push_back(newCard);
				cards.push_back(newCard);
			}
			load_datas >> loanNumber;
			for (int i = 0; i < loanNumber; i++){
				load_datas >> loanID;
				Loan newLoan(loanID);
				int convertStatus; 
				load_datas >> convertStatus;
				newLoan.status = static_cast<Status>(convertStatus);
				load_datas >> newLoan.principalAmount;
				load_datas >> newLoan.interestRate;
				load_datas >> newLoan.totalDebt;
				load_datas >> newLoan.time;
				load_datas >> newLoan.monthlyPayment;
				load_datas >> newLoan.remainingDebt;
				load_datas >> newLoan.remainingInstallments;
				load_datas >> newLoan.paidMonths;
				loans.push_back(newLoan);
				users.back().userLoans.push_back(&loans.back());
			}
			load_datas >> accountNumber;
			for (int i = 0; i < accountNumber; i++){
				load_datas >> accountID;
				load_datas >> accountCurrency;
				load_datas >> accountBalance;
				Account newAccount(accountID, accountCurrency, accountBalance);
				accounts.push_back(newAccount);
				users.back().userAccounts.push_back(&accounts.back());
				load_datas >> transactionNumber;
				for (int j = 0; j < transactionNumber; j++){
					load_datas >> transactionID;
					load_datas >> transactionMonth;
					load_datas >> transactionYear;
					load_datas >> transactionAmount;
					load_datas.ignore();
					getline(load_datas, transactionType);
					Transaction newTransaction(transactionID, transactionAmount, transactionType, transactionMonth, transactionYear);
					transactions.push_back(newTransaction);
					users.back().userAccounts[i]->transactions.push_back(newTransaction);
				}
				if (transactionNumber > 0){
					users.back().userAccounts[i]->setCounter(++transactionID);
				} else {
					users.back().userAccounts[i]->setCounter(1);
				}
			}
		}
	}
	else {
		saveDatas(date);
	}
}
