#ifndef BANKCARD_H
#define BANKCARD_H

class BankCard{
	std::string cardNumber;
	std::string cvv;
	std::string expiry;
	bool isBlocked;
	void block();
	void activate();
};

#endif
