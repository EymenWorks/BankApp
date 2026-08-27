#ifndef ATM_H
#define ATM_H

#include "../BankCard/BankCard.h"
#include "../../Enums/Results.h"
#include "../../Enums/Currency.h"
#include "../Account/Account.h"
#include "../User/User.h"
#include "../Bank/Bank.h"
#include <string>
#include "../Transaction/Transaction.h"
#include "../Date/Date.h"

class ATM{
	public:
	ATM(double max_cc, double cash, Currency currency, std::string location);
	double maximum_cash_capacity;
	double cash;
	Currency currency_type;
	std::string location;
	Results withdraw(double amount, int userID, Bank& bank, Date& date);
	Results deposit(double amount, int userID, Bank& bank, Date& date);
	void printReceipt(std::string decision, double amount, Date& date, Bank& bank, int userID, int thatAccount);
	std::string getLocation();
};

#endif
