#ifndef BANKCARD_H
#define BANKCARD_H

#include <cstdlib>
#include <ctime>
#include <string>
#include "../Date/Date.h"

class BankCard{
	public:
	std::string cardNumber;
	std::string cvv;
	std::string expiry;
	bool isBlocked;
	void block();
	void activate();
	void generateCard(Date& date);
	void generateCardNumber();
	void generateCVV();
	void generateExpiry(Date& date);
	std::string getCardNumber();
};

#endif
