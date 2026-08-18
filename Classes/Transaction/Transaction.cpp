#include "Transaction.h"

#include <string>

Transaction::Transaction (int ID, double Amount, std::string type){
	id = ID;
	amount = Amount;
	this->type = type;
}

Transaction::Transaction (int* nextID){
	id = *nextID;
	(*nextID)++;
}
