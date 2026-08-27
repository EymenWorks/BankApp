#include "TerminalUI.h"

void TerminalUI::showResult (Results result){
	switch (result){
		case Results::Success: printTitle("Completed successfully!"); break;
		case Results::InvalidAmount: printTitle("Enter only digits"); break;
		case Results::InsufficientFunds: printTitle("You dont have enough money"); break;
		case Results::SameAccountTransfer: printTitle("Dont select current account"); break;
		case Results::InvalidID: printTitle("ID not found"); break;
		case Results::Cancelled: printTitle("Cancelled"); break;
		case Results::NoAccount: printTitle("Account not found"); break;
		case Results::InvalidPassword: printTitle("Wrong password"); break;
		case Results::NoUser: printTitle("User not found"); break;
		case Results::NoCard: printTitle("Card not found"); break;
		case Results::CashDepositNotAllowed: printTitle("Deposit Not Allowed!"); break;
	}
}

void TerminalUI::mainMenu (){
	printTitle("WELCOME");
	std::cout << "|" << " 1:Bank" << std::right << std::setw(34) << "|" << "\n";
	std::cout << "|" << " 2:ATM" << std::right << std::setw(35) << "|" << "\n";
	std::cout << "|" << " 3:Exit" << std::right << std::setw(34) << "|" << "\n";
	divider(1);
}

void TerminalUI::bankMenuUI(){
	printTitle("BANK");
	std::cout << "|" << " 1:Sign up" << std::right << std::setw(31) << "|" << "\n";
	std::cout << "|" << " 2:Log in" << std::right << std::setw(32) << "|" << "\n";
	std::cout << "|" << " 3:Exit" << std::right << std::setw(34) << "|" << "\n";
	divider(1);
}
void TerminalUI::ATMMenuUI(){
	printTitle("ATM");
	std::cout << "|" << " 1: Withdraw" << std::right << std::setw(29) << "|" << "\n";
	std::cout << "|" << " 2: Deposit" << std::right << std::setw(30) << "|" << "\n";
	std::cout << "|" << " 3: Exit" << std::right << std::setw(33) << "|" << "\n";
	divider(1);
}

void TerminalUI::printTitle (std::string title){
	int width = 40, leftPadding=0, rightPadding=0;
	if (title.length() % 2 == 0){
		leftPadding = (width - title.length()) / 2 + title.length();
		rightPadding = (width - leftPadding) + 1;
	} else {
		leftPadding = (width - (title.length()-1)) / 2 + title.length();
		rightPadding = (width - leftPadding + 1);	
	}
	divider(1);
	std::cout << "|" << std::right << std::setw(leftPadding) << title;
	std::cout << std::right << std::setw(rightPadding) << "|" << "\n";
	divider(1);
}

void TerminalUI::divider (int type) {
	switch (type){
		case 1: for (int i=0; i<42; i++){
					if (i==0 || i==41){
						std::cout << "+";
					} else {
						std::cout << "-";
					}
				} std::cout << "\n"; break;
		case 2: for (int i=0; i<42; i++){
					std::cout << "-";
				} std::cout << "\n"; break;
	}
}

void TerminalUI::askName(){
	printTitle("BANK");
	std::cout << "|" << " What is your name?" << std::right << std::setw(22) << "|" << "\n";
	divider(1);
}

void TerminalUI::printUsers(std::string Name, int id){
	int j=0;
	if (id / 10 == 0){
		j=1;
	} else if (id / 10 == 1){
		j=2;
	}
	printTitle("BANK");
	std::cout << "|" << " User Name: " << Name << std::right << std::setw(29-Name.length()) << "|" << "\n";
	std::cout << "|" << " User ID: "  << id << std::right << std::setw(31-j) << "|" << "\n";
	divider(1);
}

void TerminalUI::askTransaction (){
	printTitle("BANK");
	std::cout << "|" << " 1: Create an account" << std::right << std::setw(20) << "|" << "\n";
	std::cout << "|" << " 2: Use your account" << std::right << std::setw(21) << "|" << "\n";
	std::cout << "|" << " 3: Show transaction log" << std::right << std::setw(17) << "|" << "\n";
	std::cout << "|" << " 4: Show loans" << std::right << std::setw(27) << "|" << "\n";
	std::cout << "|" << " 5: Get a card" << std::right << std::setw(27) << "|" << "\n";
	std::cout << "|" << " 6: Change user" << std::right << std::setw(26) << "|" << "\n";
	std::cout << "|" << " 7: Take a loan" << std::right << std::setw(26) << "|" << "\n";
	std::cout << "|" << " 8: Exit" << std::right << std::setw(33) << "|" << "\n";
	divider(1);
}

void TerminalUI::askAccountType(){
	printTitle("BANK");
	std::cout << "|" << " 1: USD" << std::right << std::setw(34) << "|" << "\n";
	std::cout << "|" << " 2: EUR" << std::right << std::setw(34) << "|" << "\n"; 
	std::cout << "|" << " 3: GBP" << std::right << std::setw(34) << "|" << "\n"; 
	std::cout << "|" << " 4: TRY" << std::right << std::setw(34) << "|" << "\n";
	divider(1); 
}

void TerminalUI::printAccounts(std::string type, int id){
	printTitle("BANK");
	std::cout << "|" << " Account type: " << type << std::right << std::setw(26-type.length()) << "|" << "\n";
	std::cout << "|" << " Account ID: "  << id << std::right << std::setw(28-1) << "|" << "\n";
	divider(1);
}

void TerminalUI::menuUI(){
	printTitle("BANK");
	std::cout << "|" << " 1: Withdraw" << std::right << std::setw(29) << "|" << "\n";
	std::cout << "|" << " 2: Deposit" << std::right << std::setw(30) << "|" << "\n";
	std::cout << "|" << " 3: Transfer" << std::right << std::setw(29) << "|" << "\n";
	divider (1);
}

void TerminalUI::showCurrentBalance(double i, std::string CurrencyType){
	std::string s = std::to_string(i);
	std::cout << "|" << " Current balance: " << i << " " << CurrencyType << std::right << std::setw(26-s.length()) << "|" << "\n";
}
	
double TerminalUI::withdraw_and_deposit(double balance, std::string CurrencyType){
	double amount;
	divider(1);
	showCurrentBalance(balance, CurrencyType);
	printTitle("Enter amount to withdraw/deposit");
	std::cin >> amount;
	return amount;
}

void TerminalUI::showTransactions(int id, std::string type, double amount, std::string currencyType, std::string thatDate){
	std::string s = std::to_string(id);
	std::string str = std::to_string(amount);
	int total_length  = currencyType.length() + str.length();
	printTitle("Transaction");
	std::cout << "|" << " ID: " << id  << std::right << std::setw(36-s.length()) << "|" << "\n";
	std::cout << "|" << " Date: " << thatDate << std::right << std::setw(34-thatDate.length()) << "|" << "\n";
	std::cout << "|" << " Type: " << type  << std::right << std::setw(34-type.length()) << "|" << "\n";
	std::cout << "|" << " Amount: " << amount << " " << currencyType << std::right << std::setw(38-total_length) << "|" << "\n";
	divider(1);
}

void TerminalUI::showLoans(int id, Status status, double principalAmount, double totalDebt, double interestRate, int totalInstallments, double monthlyPayment, double remainingDebt, int remainingInstallments, Date nextPayment){
	std::string myStr = std::to_string(totalInstallments);
	std::string myStr2 = std::to_string(remainingInstallments);
	std::string string1 = std::to_string(remainingDebt);
	std::string s1 = std::to_string(monthlyPayment);
	std::string my_string = std::to_string(totalDebt);
	std::string s = std::to_string(id);
	std::string str = std::to_string(interestRate);
	int myStatus = static_cast<int>(status);
	std::string currentStatus;
	switch (myStatus){
		case 1: currentStatus = "Pending"; break;
		case 2: currentStatus = "Active"; break;
		case 3: currentStatus = "Paid Off"; break;
		case 4: currentStatus = "Defaulted"; break;
		case 5: currentStatus = "Rejected"; break;
	}
	printTitle("LOAN");
	std::cout << "|" << " ID: " << id  << std::right << std::setw(36-s.length()) << "|" << "\n";
	std::cout << "|" << " Status: " << currentStatus  << std::right << std::setw(32-currentStatus.length()) << "|" << "\n";
	std::cout << "|" << " Principal: " << principalAmount << " USD" << std::right << std::setw(32) << "|" << "\n";
	std::cout << "|" << " Interest Rate: " << interestRate << "%" << std::right << std::setw(30-str.length()) << "|" << "\n";
	std::cout << "|" << " Total Payment: " << totalDebt << " USD" << std::right << std::setw(21-my_string.length()) << "|" << "\n";
	divider(1);
	std::cout << "|" << " Installments: " << totalInstallments << " Months" << std::right << std::setw(19-myStr.length()) << "|" << "\n";
	std::cout << "|" << " Monthly Payment: " << monthlyPayment << " USD" << std::right << std::setw(19-s1.length()) << "|" << "\n";
	std::cout << "|" << " Remaining Debt: " << remainingDebt << " USD" << std::right << std::setw(21-string1.length()) << "|" << "\n";
	std::cout << "|" << " Remaining Installments: " << remainingInstallments << " Months" << std::right << std::setw(9-myStr2.length()) << "|" << "\n";
	std::cout << "|" << " Next Payment: " << nextPayment.getDate() << std::right << std::setw(26-nextPayment.getDate().length()) << "|" << "\n";
	divider(1);
	std::cout << "|" << " 1: Pay Installment" << std::right << std::setw(22) << "|" << "\n";
	std::cout << "|" << " 2: Back" << std::right << std::setw(33) << "|" << "\n";
	divider(1);
}

void TerminalUI::askTransfer(){
	printTitle("BANK");
	std::cout << "|" << " 1: Transfer between accounts" << std::right << std::setw(12) << "|" << "\n";
	std::cout << "|" << " 2: Transfer between users" << std::right << std::setw(15) << "|" << "\n";
	divider (1);
}
void TerminalUI::confirmTransfer(Account& from, Account& to){
	printTitle("TRANSFER");
	std::cout << "|" << " User doesnt have " << from.type_of_account() << " account" << std::right << std::setw(12) << "|" << "\n";
	std::cout << "|" << " User has " << to.type_of_account() << " account" << std::right << std::setw(20) << "|" << "\n";
	divider (1);
	std::cout << "|" << " 1: Convert and send" << std::right << std::setw(21) << "|" << "\n";
	std::cout << "|" << " 2: Cancel" << std::right << std::setw(29) << "|" << "\n";
	divider (1);
}

void TerminalUI::askBankCard(){
	printTitle("CARD");
	std::cout << "|" << " 1:Create a new card" << std::right << std::setw(21) << "|" << "\n";
	std::cout << "|" << " 2:Look at your card" << std::right << std::setw(21) << "|" << "\n";
	std::cout << "|" << " 3:Cancel" << std::right << std::setw(32) << "|" << "\n";
	divider(1);
}

void TerminalUI::showBankCard(User& currentUser){
	printTitle("CARD");
	std::cout << "|" << " " << currentUser.userCards[0].getCardNumber() << std::right << std::setw(21) << "|" << "\n";
	std::cout << "|" << " CVV: " << currentUser.userCards[0].cvv << std::right << std::setw(32) << "|" << "\n";
	std::cout << "|" << " Expiry: " << currentUser.userCards[0].expiry << std::right << std::setw(27) << "|" << "\n";
	divider(1);
}

void TerminalUI::askPIN(){
	printTitle("BANK");
	std::cout << "|" << " Set a PIN!" << std::right << std::setw(30) << "|" << "\n";
	divider(1);
}

void TerminalUI::askCard(){
	printTitle("ATM");
	std::cout << "|" << " Enter card number" << std::right << std::setw(23) << "|" << "\n";
	divider(1);
}

void TerminalUI::askCardPIN(){
	printTitle("ATM");
	std::cout << "|" << " Enter card PIN" << std::right << std::setw(26) << "|" << "\n";
	divider(1);
}

void TerminalUI::askATMLocation(Bank& bank){
	printTitle("ATM");
	std::cout << "|" << " Choose the ATM" << std::right << std::setw(26) << "|" << "\n";
	divider(1);
	for (int i = 0; i < bank.ATMs.size(); i++){
		std::cout << "|" << " " << i+1 << ":" << bank.ATMs[i].getLocation() << std::right << std::setw(38-bank.ATMs[i].getLocation().size()) << "|" << "\n";
	}
	divider(1);
}
