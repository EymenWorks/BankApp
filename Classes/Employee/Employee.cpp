#include "Employee.h"

void Employee::evaluateLoan(User& user, Bank& bank, double requestedAmount, Date& date){
	Loan loan(&user.nextLoanID);
	if (300 >= user.creditScore){
		loan.status = Status::Rejected;
		std::cout << "Failed" << "\n";
		return;
	}
	else {
		loan.max_amount = loan.calculateLoan(user.creditScore);
	}
	if (requestedAmount > loan.max_amount){
		std::cout << "You can take " << loan.max_amount << " USD." << "\n";
	} else {
		std::cout << "1: Twelve Months" << "\n";
		std::cout << "2: Nine Months" << "\n";
		std::cout << "3: Six Months" << "\n";
		std::cout << "4: Three Months" << "\n";
		std::cin >> operation;
		switch (operation){
			case 1: {
				if (24000 <= requestedAmount){
					std::cout << "Sure? 1:Yes 2:No" << "\n";
					std::cin >> input;
					switch (input){
						case 1: approveLoan(user, bank, requestedAmount, loan, 12, date); break;
						case 2: std::cout << "Cancelled" << "\n"; break;
					}
				} else {
					std::cout << "You need take a loan which value is at least 24.000 USD" << "\n";
				}
				break;
			}
			case 2: {
				if (13500 <= requestedAmount){
					std::cout << "Sure? 1:Yes 2:No" << "\n";
					std::cin >> input;
					switch (input){
						case 1: approveLoan(user, bank, requestedAmount, loan, 9, date); break;
						case 2: std::cout << "Cancelled" << "\n"; break;
					}
				} else {
					std::cout << "You need take a loan which value is at least 13.500 USD" << "\n";
				}
				break;
			}
			case 3: {
				if (6000 <= requestedAmount){
					std::cout << "Sure? 1:Yes 2:No" << "\n";
					std::cin >> input;
					switch (input){
						case 1: approveLoan(user, bank, requestedAmount, loan, 6, date); break;
						case 2: std::cout << "Cancelled" << "\n"; break;
					}
				} else {
					std::cout << "You need take a loan which value is at least 6.000 USD" << "\n";
				}
				break;
			}
			case 4: {
				std::cout << "Sure? 1:Yes 2:No" << "\n";
				std::cin >> input;
				switch (input){
					case 1: approveLoan(user, bank, requestedAmount, loan, 3, date); break;
					case 2: std::cout << "Cancelled" << "\n"; break;
				}
				break;
			}
			default : {
				std::cout << "Invalid Option!" << "\n";
				break;
			}
		}
	}
}

void Employee::createAccount(Bank& bank, User& user, int i, int* nextID){
	Account newAccount(i, nextID);
	bank.accounts.push_back(newAccount);
	user.userAccounts.push_back(&bank.accounts.back());
}

void Employee::approveLoan(User& currentUser, Bank& bank, double requestedAmount, Loan loan, int Time, Date& date){
	int myAccount;
	bool doesExist = false;
	for (int i = 0; i < currentUser.userAccounts.size(); i++){
		if (currentUser.userAccounts[i]->getCurrency() == Currency::USD){
			doesExist = true;
			myAccount = i;
			break;
		}
	}
	if (doesExist){
		Transaction myTransaction(&currentUser.userAccounts[myAccount]->transactionCounter);
		currentUser.userAccounts[myAccount]->adjustBalance(requestedAmount);
		myTransaction.amount = requestedAmount;
		myTransaction.type = "Loan";
		currentUser.userAccounts[myAccount]->transactions.push_back(myTransaction);
		bank.transactions.push_back(myTransaction);
		std::cout << "You just took a loan" << "\n";
	} else {
		Transaction myTransaction(&currentUser.userAccounts[0]->transactionCounter);
		loan.principalAmount = bank.convertCurrency(Currency::USD, currentUser.userAccounts[0]->getCurrency(), requestedAmount);
		currentUser.userAccounts[0]->adjustBalance(loan.principalAmount);
		myTransaction.amount = loan.principalAmount;
		myTransaction.type = "Loan";
		currentUser.userAccounts[0]->transactions.push_back(myTransaction);
		bank.transactions.push_back(myTransaction);
		std::cout << "You just took a loan" << "\n";
		}
		loan.principalAmount = requestedAmount;
		loan.interestRate = loan.calculateInterest(requestedAmount, currentUser.creditScore);
		loan.status = Status::Active;
		loan.totalDebt = ((requestedAmount/100) * loan.interestRate) + requestedAmount;
		loan.monthlyPayment = loan.calculateMonthlyPayment(loan.totalDebt, Time);
		loan.time = Time;
		loan.calculateNextPaymentDate(date);
		loan.calculateRemainings();
		bank.loans.push_back(loan);
		currentUser.userLoans.push_back(&bank.loans.back());
}

void Employee::createCard(User& currentUser, int PIN, Date& date, Bank& bank){
	BankCard bc1;
	bc1.generateCard(date, currentUser.id);
	bc1.setPIN(PIN);
	currentUser.userCards.push_back(bc1);
	bank.cards.push_back(bc1);
}
