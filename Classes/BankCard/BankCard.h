#ifndef BANKCARD_H
#define BANKCARD_H

#include <cstdlib>
#include <ctime>
#include <string>
#include "../Date/Date.h"

class BankCard{
	public:
	int userID;
	std::string cardNumber;
	std::string cvv;
	std::string expiry;
	int PIN;
	bool isBlocked;
	void block();
	void activate();
	void generateCard(Date& date, int userID);
	void generateCardNumber();
	void generateCVV();
	void generateExpiry(Date& date);
	std::string getCardNumber();
	void setPIN(int PIN);
};

#endif
