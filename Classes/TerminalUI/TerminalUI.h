#include <string>
#include <iostream>
#include <iomanip>
#include "../../Enums/Results.h"
#include "../../Enums/Status.h"
#include "../Account/Account.h"

class TerminalUI {
	public:
	void showResult (Results result);
	void mainMenu ();
	void printTitle (std::string title);
	void divider (int type);
	void askName();
	void printUsers(std::string Name, int id);
	void askTransaction ();
	void askAccountType();
	void printAccounts(std::string type, int id);
	void menuUI();
	void showCurrentBalance(double i, std::string CurrencyType);
	double withdraw_and_deposit(double balance, std::string CurrencyType);
	void showTransactions(int id, std::string type, double amount, std::string currencyType);
	void showLoans(int id, Status status, double principalAmount, double totalDebt, double interestRate, int totalInstallments, double monthlyPayment, double remainingDebt, int remainingInstallments); // int nextPayment);
	void askTransfer();
	void confirmTransfer(Account& from, Account& to);
};
