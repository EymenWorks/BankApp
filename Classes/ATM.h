#ifndef ATM_H
#define ATM_H

class ATM{
	double cash;
	std::string location;
	void withdraw();
	void deposit();
	void printReceipt();
};

#endif
