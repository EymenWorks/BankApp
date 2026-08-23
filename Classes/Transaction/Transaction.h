#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include "../Date/Date.h"

class Transaction{
	public:
	int id;
	double amount;
	Date date;
	std::string type;
	Transaction (int ID, double Amount, std::string type, int dateMonth, int dateYear);
	Transaction (int* nextID);
};

#endif
