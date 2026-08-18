#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

class Transaction{
	public:
	int id;
	double amount;
	int date;
	std::string type;
	Transaction (int ID, double Amount, std::string type);
	Transaction (int* nextID);
};

#endif
