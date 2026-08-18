#include "User.h"

int User::nextID = 1;

User::User (std::string name, std::string password){
	Name = name;
	id = nextID;
	Password = password;
	nextID++;
}

User::User (int ID, std::string name, std::string password, int creditScore){
	Name = name;
	id = ID;
	Password = password;
	this->creditScore = creditScore;
	nextID = ++ID;
}
