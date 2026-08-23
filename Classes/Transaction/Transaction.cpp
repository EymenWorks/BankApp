#include "Transaction.h"

#include <string>

Transaction::Transaction (int ID, double Amount, std::string type, int dateMonth, int dateYear){
	id = ID;
	date.setMonth(dateMonth);
	date.setYear(dateYear);
	amount = Amount;
	this->type = type;
}

Transaction::Transaction (int* nextID){
	id = *nextID;
	(*nextID)++;
}
