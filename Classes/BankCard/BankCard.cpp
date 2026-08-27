#include "BankCard.h"

void BankCard::generateCardNumber(){
	std::srand(std::time(nullptr));
	const int totalCardNumbers = 16;
	for (int i = 0; i < totalCardNumbers; i++){
		cardNumber.push_back('0' + rand() % 10);
	}
}

void BankCard::generateCVV(){
	const int totalCVVNumbers = 3;
	for (int i = 0; i < totalCVVNumbers; i++){
		cvv.push_back('0' + rand() % 10);
	}
}

void BankCard::generateExpiry(Date& date){
	int currentMonth;
	int nextFiveYear;
	currentMonth = date.getMonth();
	nextFiveYear = date.getYear() + 5;
	nextFiveYear = nextFiveYear % 100;
	std::string convertedYear = std::to_string(nextFiveYear);
	std::string convertedMonth = std::to_string(currentMonth); 
	if (currentMonth < 10){
		expiry.append("0");
		expiry.append(convertedMonth);
		expiry.append("/");
	} else {
		expiry.append(convertedMonth);
		expiry.append("/");
	}
	if (nextFiveYear < 10){
		expiry.append("0");
		expiry.append(convertedYear);
	} else {
		expiry.append(convertedYear);
	}
}

std::string BankCard::getCardNumber(){
	std::string convertedCardNumber;
	convertedCardNumber = cardNumber.substr(0, 4) + " " + cardNumber.substr(4, 4) + " " + cardNumber.substr(8, 4) + " " + cardNumber.substr(12,4);
	return convertedCardNumber;
}

void BankCard::generateCard(Date& date, int userID){
	this->userID = userID;
	generateCardNumber();
	generateCVV();
	generateExpiry(date);
}

void BankCard::setPIN(int PIN){
	this->PIN = PIN;
}
