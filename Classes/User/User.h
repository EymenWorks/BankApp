#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include "../BankCard/BankCard.h"
#include "../Loan/Loan.h"

class Account;
class Loan;

class User{
	public:
	int accountCounter = 1;
	static int nextID;
	int nextLoanID = 1;
	int id;
	int creditScore = 650;
	std::string Password;
	std::string Name;
	User (std::string name, std::string password);
	User (int ID, std::string name, std::string password, int creditScore);
	std::vector<Account*> userAccounts;
	std::vector<BankCard> userCards;
	std::vector<Loan*> userLoans;
};

#endif
