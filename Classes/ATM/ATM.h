#ifndef ATM_H
#define ATM_H

#include <string>

class ATM{
	double cash;
	std::string location;
	void withdraw();
	void deposit();
	void printReceipt();
};

#endif
