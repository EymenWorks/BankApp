#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <map>
#include <fstream>
#include <chrono>
#include <thread>

using namespace std;

enum class Results{
	Success, //
	AccountFrozen,
	InvalidAmount, //
	InsufficientFunds, //
	AccountClosed, 
	DailyLimitExceed,
	TransactionLimitExceed,
	CurrencyMismatch,
	ATMOutOfCash,
	ATMUnavailable,
	CardBlocked,
	CardExpired,
	InvalidPIN,
	TooManyPINAttempts,
	CashDepositNotAllowed,
	DepositLimitExceed,
	ReceiverAccountNotFound,
	SameAccountTransfer,
	TransferNotAllowed,
	LoanNotApproved,
	InstallmentAlreadyPaid,
	NoOutstandingDebt,
	InvalidID, //
	Cancelled, //
	NoAccount, //
	InvalidPassword, //
	NoUser //
};

class Transaction{
	public:
	int id;
	Transaction (int* nextID){
		id = *nextID;
		(*nextID)++;
	}
	double amount;
	int date;
	string type;
	Transaction (int ID, double Amount, string type){
		id = ID;
		amount = Amount;
		this->type = type;
	}
};

class Account{
	public:
	int transactionCounter = 1;
	double balance;
	int id;
	enum class Currency{
		USD = 1,
		EUR,
		GBP,
		TRY
	};
	Currency currency;
	vector<Transaction> transactions;
		void freezeAcc();
		void unfreezeAcc();
		Account (int currencyDecision, int* nextID){
			id = *nextID;
			balance = 0.0;
			currency = static_cast<Currency>(currencyDecision);
			(*nextID)++;
		}
		Account (int accountID, int currencyDecision, double Balance){
			id = accountID;
			balance = Balance;
			currency = static_cast<Currency>(currencyDecision);
		}
		Results withdraw(double amount){
			if (amount > 0){
				if (balance >= amount){
					balance -= amount;
					Transaction transaction(&transactionCounter);
					transaction.amount = amount;
					transaction.type = "withdraw";
					transactions.push_back(transaction);
					return Results::Success;
				}
				else {
					return Results::InsufficientFunds;
				}
			} 
			else {
				return Results::InvalidAmount;
			}
		}
		Results deposit(double amount){
			if (amount > 0){
				balance += amount;
				Transaction transaction(&transactionCounter);
				transaction.amount = amount;
				transaction.type = "deposit";
				transactions.push_back(transaction);
				return Results::Success;
			} else {
				return Results::InvalidAmount;
			}
		}
		void billPayment();
		double getBalance(){
			return balance;
		}
		void adjustBalance(double amount){
			balance += amount;
		}
		string type_of_account(){
			string type_of_currency;
			switch (currency){
				case Currency::USD: type_of_currency = "USD"; break;
				case Currency::EUR: type_of_currency = "EUR"; break;
				case Currency::GBP: type_of_currency = "GBP"; break;
				case Currency::TRY: type_of_currency = "TRY"; break;
			}
			return type_of_currency;
		}
		Currency getCurrency(){
			return currency;
		}
		int getID(){
			return id;
		}
		void setCounter(int value){
			transactionCounter = value;
		}
};

class BankCard{
	string cardNumber;
	string cvv;
	string expiry;
	bool isBlocked;
	void block();
	void activate();
};
enum class Status {
	Pending = 1,
	Active,
	PaidOff,
	Defaulted,
	Rejected
};

class User;
class Bank;

class Loan{
	public:
	int id = 1;
	int paidMonths = 0;
	double max_amount;
	double principalAmount;
	double interestRate;
	double remainingDebt;
	double totalDebt;
	int	remainingInstallments;
	int	time;
	Status status;
	double monthlyPayment;
	int nextPayment;
	void payInstallment(User& user, Bank& bank);
	double calculateInterest(double principalAmount, int creditScore){
		if (300 < creditScore && creditScore < 450){
			return 20;
		} else if (450 <= creditScore && creditScore < 600){
			return 15;
		} else if (600 <= creditScore && creditScore < 750){
			return 10;
		} else if (750 <= creditScore && creditScore <= 850){
			return 8;
		}
	}
	double calculateMonthlyPayment(double totalDebt, int time){
		return totalDebt / time;
	}
	double calculateLoan(int creditScore){
		if (creditScore > 850){
			creditScore = 850;
		}
		
		if (300 < creditScore && creditScore < 450){
			return 10000; //USD
		}
		else if (450 <= creditScore && creditScore < 700){
			return 20000; //USD
		}
		else if (700 <= creditScore && creditScore <= 850){
			return 35000; //USD
		}
		return 0;
	}
	Loan (int* loanID){
		id = *loanID;
		(*loanID)++;
	}
	Loan (int loanID){
		id = loanID;
	}
	void calculateRemainings(){
		remainingInstallments = time - paidMonths;
		remainingDebt = remainingInstallments * monthlyPayment;
	}
	void setStatus(Status status){
		this->status = status;
	}
};

class User{
	public:
	int accountCounter = 1;
	static int nextID;
	int nextLoanID = 1;
	int id;
	int creditScore = 650;
	string Password;
	string Name;
	User (string name, string password){
		Name = name;
		id = nextID;
		Password = password;
		nextID++;
	}
	User (int ID, string name, string password, int creditScore){
		Name = name;
		id = ID;
		Password = password;
		this->creditScore = creditScore;
		nextID = ++ID;
	}
		vector<Account*> userAccounts;
		vector<BankCard> userCards;
		vector<Loan*> userLoans;
};

int User::nextID = 1;

class Employee{
	public:
	int operation = 0;
	int input;
	void approveLoan (User& currentUser, Bank& bank, double requestedAmount, Loan loan, int Time);
	void evaluateLoan(User& user, Bank& bank, double requestedAmount){
		Loan loan(&user.nextLoanID);
		if (300 >= user.creditScore){
			loan.status = Status::Rejected;
			cout << "Failed" << "\n";
			return;
		}
		else {
			loan.max_amount = loan.calculateLoan(user.creditScore);
		}
		if (requestedAmount > loan.max_amount){
			cout << "You can take " << loan.max_amount << " USD." << "\n";
		} else {
			cout << "1: Twelve Months" << "\n";
			cout << "2: Nine Months" << "\n";
			cout << "3: Six Months" << "\n";
			cout << "4: Three Months" << "\n";
			cin >> operation;
			switch (operation){
				case 1: {
					if (24000 <= requestedAmount){
						cout << "Sure? 1:Yes 2:No" << "\n";
						cin >> input;
						switch (input){
							case 1: approveLoan(user, bank, requestedAmount, loan, 12); break;
							case 2: cout << "Cancelled" << "\n"; break;
						}
					} else {
						cout << "You need take a loan which value is at least 24.000 USD" << "\n";
					}
					break;
				}
				case 2: {
					if (13500 <= requestedAmount){
						cout << "Sure? 1:Yes 2:No" << "\n";
						cin >> input;
						switch (input){
							case 1: approveLoan(user, bank, requestedAmount, loan, 9); break;
							case 2: cout << "Cancelled" << "\n"; break;
						}
					} else {
						cout << "You need take a loan which value is at least 13.500 USD" << "\n";
					}
					break;
				}
				case 3: {
					if (6000 <= requestedAmount){
						cout << "Sure? 1:Yes 2:No" << "\n";
						cin >> input;
						switch (input){
							case 1: approveLoan(user, bank, requestedAmount, loan, 6); break;
							case 2: cout << "Cancelled" << "\n"; break;
						}
					} else {
						cout << "You need take a loan which value is at least 6.000 USD" << "\n";
					}
					break;
				}
				case 4: {
					cout << "Sure? 1:Yes 2:No" << "\n";
					cin >> input;
					switch (input){
						case 1: approveLoan(user, bank, requestedAmount, loan, 3); break;
						case 2: cout << "Cancelled" << "\n"; break;
					}
					break;
				}
				default : {
					cout << "Invalid Option!" << "\n";
					break;
				}
			}
		}
	}
	void createAccount(Bank& bank,User& user, int i, int* nextID);
	void closeAccount();
	void createCard();
	void closeCard();
};

class ATM{
	double cash;
	string location;
	void withdraw();
	void deposit();
	void printReceipt();
};

class Bank{
	int currentMonth = 1;
	map <Account::Currency, double> exchange;
	public:
		Bank(){
			exchange.insert({Account::Currency::USD, 1.0});
			exchange.insert({Account::Currency::EUR, 1.16});
			exchange.insert({Account::Currency::GBP, 1.35});
			exchange.insert({Account::Currency::TRY, 0.021});
		}
	double convertCurrency(Account::Currency currencyFrom, Account::Currency currencyTo, double amount){
		if (currencyFrom == currencyTo) return amount;
		double amountInUsd = amount * exchange[currencyFrom];
		double converted = amountInUsd / exchange[currencyTo];
		return converted;
	}
	vector<User> users;
	vector<Employee> employees;
	vector<Transaction> transactions;
	vector<Account> accounts;
	vector<Loan> loans;
	void nextMonth(){
		currentMonth++;
		for (int i = 0; i < users.size(); i++){
			if (users[i].userLoans.size() == 0){
				continue;
			} else {
				for (int j = 0; j < users[i].userLoans.size(); j++){
					if (users[i].userLoans[j]->status == Status::Active){
						users[i].userLoans[j]->payInstallment(users[i], *this);
					} else {
						continue;
					}
				}
			}
		}
	}
	const std::chrono::minutes MONTH_DURATION = std::chrono::minutes(2);
	void timeSystem (){
		while(true){
			this_thread::sleep_for(MONTH_DURATION);
			cout << "One month has been passed!" << "\n";
			nextMonth();
		}
	}
	Results Transfer(Account& from,Account& to, double amount){
		if (from.id == to.id) return Results::SameAccountTransfer;
		else {
			if (amount > 0){
				if (from.getBalance() >= amount){
					from.adjustBalance(-amount);
					Transaction transaction(&from.transactionCounter);
					transaction.amount = amount;
					transaction.type = "Transfer Out";
					from.transactions.push_back(transaction);
					amount = convertCurrency(from.getCurrency(),to.getCurrency(), amount);
					to.adjustBalance(amount);
					Transaction transaction1(&to.transactionCounter);
					transaction1.amount = amount;
					transaction1.type = "Transfer In";
					to.transactions.push_back(transaction1);
					return Results::Success;
				} 
				else {
					return Results::InsufficientFunds;
				}
			} 
			else {
				return Results::InvalidAmount;
			}
		}	
	}
	void saveDatas(){
		ofstream save_datas("Datas.txt");
		for (int i = 0; i < users.size(); i++){
			save_datas << users[i].id << "\n";
			save_datas << users[i].Name << "\n";
			save_datas << users[i].Password << "\n";
			save_datas << users[i].creditScore << "\n";
			int number_of_loans = users[i].userLoans.size();
			save_datas << number_of_loans << "\n";
			for (int loanCount = 0; loanCount < users[i].userLoans.size(); loanCount++){
				save_datas << users[i].userLoans[loanCount]->id << "\n";
				int convertStatus = static_cast<int>(users[i].userLoans[loanCount]->status);
				save_datas << convertStatus << "\n";
				save_datas << users[i].userLoans[loanCount]->principalAmount << "\n";
				save_datas << users[i].userLoans[loanCount]->interestRate << "\n";
				save_datas << users[i].userLoans[loanCount]->totalDebt << "\n";
				save_datas << users[i].userLoans[loanCount]->time << "\n";
				save_datas << users[i].userLoans[loanCount]->monthlyPayment << "\n";
				save_datas << users[i].userLoans[loanCount]->remainingDebt << "\n";
				save_datas << users[i].userLoans[loanCount]->remainingInstallments << "\n";
				save_datas << users[i].userLoans[loanCount]->paidMonths << "\n";
			}
			int number_of_accounts = users[i].userAccounts.size();
			save_datas << number_of_accounts << "\n";
			for (int j = 0; j < users[i].userAccounts.size(); j++){
				save_datas << users[i].userAccounts[j]->id << "\n";
				int currencyDecision = static_cast<int>(users[i].userAccounts[j]->getCurrency());
				save_datas << currencyDecision << "\n";
				save_datas << users[i].userAccounts[j]->balance << "\n";
				int number_of_transactions = users[i].userAccounts[j]->transactions.size();
				save_datas << number_of_transactions << "\n";
				for (int k = 0; k < users[i].userAccounts[j]->transactions.size(); k++){
					save_datas << users[i].userAccounts[j]->transactions[k].id << "\n";
					save_datas << users[i].userAccounts[j]->transactions[k].amount << "\n";
					save_datas << users[i].userAccounts[j]->transactions[k].type << "\n";
				}
			}
		}
	}
	void loadDatas(){
		ifstream load_datas("Datas.txt");
		if (load_datas.is_open()){
			int userID;
			string userName;
			int accountNumber;
			int	loanNumber;
			int transactionNumber;
			int accountID;
			int transactionID;
			int loanID;
			int accountCurrency;
			int creditScore;
			string transactionType;
			double accountBalance;
			double transactionAmount;
			string myPassword;
			while (load_datas >> userID){
				load_datas.ignore();
				getline (load_datas, userName);
				load_datas >> myPassword;
				load_datas >> creditScore;
				User u1 (userID,userName,myPassword, creditScore);
				users.push_back(u1);
				load_datas >> loanNumber;
				for (int i = 0; i < loanNumber; i++){
					load_datas >> loanID;
					Loan newLoan(loanID);
					int convertStatus; 
					load_datas >> convertStatus;
					newLoan.status = static_cast<Status>(convertStatus);
					load_datas >> newLoan.principalAmount;
					load_datas >> newLoan.interestRate;
					load_datas >> newLoan.totalDebt;
					load_datas >> newLoan.time;
					load_datas >> newLoan.monthlyPayment;
					load_datas >> newLoan.remainingDebt;
					load_datas >> newLoan.remainingInstallments;
					load_datas >> newLoan.paidMonths;
					loans.push_back(newLoan);
					users.back().userLoans.push_back(&loans.back());
				}
				load_datas >> accountNumber;
				for (int i = 0; i < accountNumber; i++){
					load_datas >> accountID;
					load_datas >> accountCurrency;
					load_datas >> accountBalance;
					Account newAccount(accountID, accountCurrency, accountBalance);
					accounts.push_back(newAccount);
					users.back().userAccounts.push_back(&accounts.back());
					load_datas >> transactionNumber;
					for (int j = 0; j < transactionNumber; j++){
						load_datas >> transactionID;
						load_datas >> transactionAmount;
						load_datas.ignore();
						getline(load_datas, transactionType);
						Transaction newTransaction(transactionID, transactionAmount, transactionType);
						transactions.push_back(newTransaction);
						users.back().userAccounts[i]->transactions.push_back(newTransaction);
					}
					if (transactionNumber > 0){
						users.back().userAccounts[i]->setCounter(++transactionID);
					} else {
						users.back().userAccounts[i]->setCounter(1);
					}
				}
			}
		}
		else {
			saveDatas();
		}
	}
};

void Employee::createAccount(Bank& bank, User& user, int i, int* nextID){
	Account newAccount(i, nextID);
	bank.accounts.push_back(newAccount);
	user.userAccounts.push_back(&bank.accounts.back());
}

void Employee::approveLoan(User& currentUser, Bank& bank, double requestedAmount, Loan loan, int Time){
	int myAccount;
	bool doesExist = false;
	for (int i = 0; i < currentUser.userAccounts.size(); i++){
		if (currentUser.userAccounts[i]->getCurrency() == Account::Currency::USD){
			doesExist = true;
			myAccount = i;
			break;
		}
	}
	if (doesExist){
		Transaction myTransaction(&currentUser.userAccounts[myAccount]->transactionCounter);
		currentUser.userAccounts[myAccount]->adjustBalance(requestedAmount);
		myTransaction.amount = requestedAmount;
		myTransaction.type = "Loan";
		currentUser.userAccounts[myAccount]->transactions.push_back(myTransaction);
		bank.transactions.push_back(myTransaction);
		cout << "You just took a loan" << "\n";
	} else {
		Transaction myTransaction(&currentUser.userAccounts[0]->transactionCounter);
		loan.principalAmount = bank.convertCurrency(Account::Currency::USD, currentUser.userAccounts[0]->getCurrency(), requestedAmount);
		currentUser.userAccounts[0]->adjustBalance(loan.principalAmount);
		myTransaction.amount = loan.principalAmount;
		myTransaction.type = "Loan";
		currentUser.userAccounts[0]->transactions.push_back(myTransaction);
		bank.transactions.push_back(myTransaction);
		cout << "You just took a loan" << "\n";
		}
		loan.principalAmount = requestedAmount;
		loan.interestRate = loan.calculateInterest(requestedAmount, currentUser.creditScore);
		loan.status = Status::Active;
		loan.totalDebt = ((requestedAmount/100) * loan.interestRate) + requestedAmount;
		loan.monthlyPayment = loan.calculateMonthlyPayment(loan.totalDebt, Time);
		loan.time = Time;
		loan.calculateRemainings();
		bank.loans.push_back(loan);
		currentUser.userLoans.push_back(&bank.loans.back());
}

void Loan::payInstallment(User& user, Bank& bank){
	if (status != Status::Active) return;
	bool USDAccountExist = false;
	int Account_USD_Number;
	for (int j = 0; j < user.userAccounts.size(); j++){
		if (user.userAccounts[j]->getCurrency() == Account::Currency::USD){
			USDAccountExist = true;
			Account_USD_Number = j;
			break;
		}
	}
	if (USDAccountExist) {
		if (user.userAccounts[Account_USD_Number]->getBalance() < monthlyPayment){
			setStatus(Status::Defaulted);
			user.creditScore -= 50;
		}
		else {
			user.userAccounts[Account_USD_Number]->adjustBalance(-monthlyPayment);
			paidMonths++;
			if (paidMonths == time){
				user.creditScore += 10;
				setStatus(Status::PaidOff);
				calculateRemainings();
			} else {
				calculateRemainings();
			}
		}
	} else {
		double convertedMonthlyPayment = bank.convertCurrency(Account::Currency::USD, user.userAccounts[0]->getCurrency(), monthlyPayment);
		if (user.userAccounts[0]->getBalance() < convertedMonthlyPayment){
			setStatus(Status::Defaulted);
			user.creditScore -= 50;
		} else {
			user.userAccounts[0]->adjustBalance(-convertedMonthlyPayment);
			paidMonths++;
			if (paidMonths == time){
				user.creditScore += 10;
				setStatus (Status::PaidOff);
				calculateRemainings();
			} else {
				calculateRemainings();
			}
		}
	}
}

class terminalUI {
	public:
	void showResult (Results result){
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
		}
	}
	void mainMenu (){
		printTitle("BANK");
		cout << "|" << " 1:Sign up" << right << setw(31) << "|" << "\n";
		cout << "|" << " 2:Log in" << right << setw(32) << "|" << "\n";
		divider(1);
	}
	void printTitle (string title){
			int width = 40, leftPadding=0, rightPadding=0;
		if (title.length() % 2 == 0){
			leftPadding = (width - title.length()) / 2 + title.length();
			rightPadding = (width - leftPadding) + 1;
		} else {
			leftPadding = (width - (title.length()-1)) / 2 + title.length();
			rightPadding = (width - leftPadding + 1);	
		}
		divider(1);
		cout << "|" << right << setw(leftPadding) << title;
		cout << right << setw(rightPadding) << "|" << "\n";
		divider(1);
	}
	void divider (int type) {
		switch (type){
			case 1: for (int i=0; i<42; i++){
						if (i==0 || i==41){
							cout << "+";
						} else {
							cout << "-";
						}
					} cout << "\n"; break; 
			case 2: for (int i=0; i<42; i++){
						cout << "-";
					} cout << "\n"; break;
		}
	}
	void askName(){
		printTitle("BANK");
		cout << "|" << " What is your name?" << right << setw(22) << "|" << "\n";
		divider(1);
	}
	void printUsers(string Name, int id){
		int j=0;
		if (id / 10 == 0){
			j=1;
		} else if (id / 10 == 1){
			j=2;
		}
		printTitle("BANK");
		cout << "|" << " User Name: " << Name << right << setw(29-Name.length()) << "|" << "\n";
		cout << "|" << " User ID: "  << id << right << setw(31-j) << "|" << "\n";
		divider(1);
	}
	void askTransaction (){
		printTitle("BANK");
		cout << "|" << " 1: Create an account" << right << setw(20) << "|" << "\n";
		cout << "|" << " 2: Use your account" << right << setw(21) << "|" << "\n";
		cout << "|" << " 3: Show transaction log" << right << setw(17) << "|" << "\n";
		cout << "|" << " 4: Show loans" << right << setw(27) << "|" << "\n";
		cout << "|" << " 5: Change user" << right << setw(26) << "|" << "\n";
		cout << "|" << " 6: Take a loan" << right << setw(26) << "|" << "\n";
		cout << "|" << " 7: Exit" << right << setw(33) << "|" << "\n";
		divider(1);
	}
	void askAccountType(){
		printTitle("BANK");
		cout << "|" << " 1: USD" << right << setw(34) << "|" << "\n";
		cout << "|" << " 2: EUR" << right << setw(34) << "|" << "\n"; 
		cout << "|" << " 3: GBP" << right << setw(34) << "|" << "\n"; 
		cout << "|" << " 4: TRY" << right << setw(34) << "|" << "\n";
		divider(1); 
	}
	void printAccounts(string type, int id){
		printTitle("BANK");
		cout << "|" << " Account type: " << type << right << setw(26-type.length()) << "|" << "\n";
		cout << "|" << " Account ID: "  << id << right << setw(28-1) << "|" << "\n";
		divider(1);
	}
	void menuUI(){
		printTitle("BANK");
		cout << "|" << " 1: Withdraw" << right << setw(29) << "|" << "\n";
		cout << "|" << " 2: Deposit" << right << setw(30) << "|" << "\n";
		cout << "|" << " 3: Transfer" << right << setw(29) << "|" << "\n";
		divider (1);
	}
	void showCurrentBalance(double i, string CurrencyType){
		string s = to_string(i);
		cout << "|" << " Current balance: " << i << " " << CurrencyType << right << setw(26-s.length()) << "|" << "\n";
	}
	double withdraw_and_deposit(double balance, string CurrencyType){
		double amount;
		divider(1);
		showCurrentBalance(balance, CurrencyType);
		printTitle("Enter amount to withdraw/deposit");
		cin >> amount;
		return amount;
	}
	void showTransactions(int id, string type, double amount, string currencyType){
		string s = to_string(id);
		string str = to_string(amount);
		int total_length  = currencyType.length() + str.length();
		printTitle("Transaction");
		cout << "|" << " ID: " << id  << right << setw(36-s.length()) << "|" << "\n";
		cout << "|" << " Type: " << type  << right << setw(34-type.length()) << "|" << "\n";
		cout << "|" << " Amount: " << amount << " " << currencyType << right << setw(38-total_length) << "|" << "\n";
		divider(1);
	}
	void showLoans(int id, Status status, double principalAmount, double totalDebt, double interestRate, int totalInstallments, double monthlyPayment, double remainingDebt, int remainingInstallments){ // int nextPayment){
		string myStr = to_string(totalInstallments);
		string myStr2 = to_string(remainingInstallments);
		// string myStr3 = to_string(nextPayment);
		string string1 = to_string(remainingDebt);
		string s1 = to_string(monthlyPayment);
		string my_string = to_string(totalDebt);
		string s = to_string(id);
		string str = to_string(interestRate);
		int myStatus = static_cast<int>(status);
		string currentStatus;
		switch (myStatus){
			case 1: currentStatus = "Pending"; break;
			case 2: currentStatus = "Active"; break;
			case 3: currentStatus = "Paid Off"; break;
			case 4: currentStatus = "Defaulted"; break;
			case 5: currentStatus = "Rejected"; break;
		}
		printTitle("LOAN");
		cout << "|" << " ID: " << id  << right << setw(36-s.length()) << "|" << "\n";
		cout << "|" << " Status: " << currentStatus  << right << setw(32-currentStatus.length()) << "|" << "\n";
		cout << "|" << " Principal: " << principalAmount << " USD" << right << setw(32) << "|" << "\n";
		cout << "|" << " Interest Rate: " << interestRate << "%" << right << setw(30-str.length()) << "|" << "\n";
		cout << "|" << " Total Payment: " << totalDebt << " USD" << right << setw(21-my_string.length()) << "|" << "\n";
		divider(1);
		cout << "|" << " Installments: " << totalInstallments << " Months" << right << setw(19-myStr.length()) << "|" << "\n";
		cout << "|" << " Monthly Payment: " << monthlyPayment << " USD" << right << setw(19-s1.length()) << "|" << "\n";
		cout << "|" << " Remaining Debt: " << remainingDebt << " USD" << right << setw(21-string1.length()) << "|" << "\n";
		cout << "|" << " Remaining Installments: " << remainingInstallments << " Months" << right << setw(9-myStr2.length()) << "|" << "\n";
		cout << "|" << " Next Payment: " << right << setw(26-myStr2.length()) << "|" << "\n";
		// cout << "|" << " Next Payment: " << nextPayment << " Days Later" << right << setw(15-myStr3.length()) << "|" << "\n";
		divider(1);
		cout << "|" << " 1: Pay Installment" << right << setw(22) << "|" << "\n";
		cout << "|" << " 2: Back" << right << setw(33) << "|" << "\n";
		divider(1);
	}
	void askTransfer(){
		printTitle("BANK");
		cout << "|" << " 1: Transfer between accounts" << right << setw(12) << "|" << "\n";
		cout << "|" << " 2: Transfer between users" << right << setw(15) << "|" << "\n";
		divider (1);
	}
	void confirmTransfer(Account& from, Account& to){
		printTitle("TRANSFER");
		cout << "|" << " User doesnt have " << from.type_of_account() << " account" << right << setw(12) << "|" << "\n";
		cout << "|" << " User has " << to.type_of_account() << " account" << right << setw(20) << "|" << "\n";
		divider (1);
		cout << "|" << " 1: Convert and send" << right << setw(21) << "|" << "\n";
		cout << "|" << " 2: Cancel" << right << setw(29) << "|" << "\n";
		divider (1);
	}
};

int main (){
	
	double amount=0;
	int operation=0;
	Bank bank;
	bank.accounts.reserve(1000);
	bank.loans.reserve(1000);
	thread timeThread(&Bank::timeSystem, &bank);
	string myName;
	string myPw;
	Employee emp;
	terminalUI ui;
	User* costumer = nullptr;
	bool running = true;
	bool doesBankHave = false;
	bool doesHaveAccount = false;
	string password;
	bool areMatched = false;
	bank.loadDatas();
	do{
		ui.mainMenu();
		cin >> operation;
		switch (operation){
			case 1: {
					ui.askName();
					cin.ignore();
					getline(cin, myName);
					ui.printTitle("Set A Password");
					cin >> password;
					User newUser(myName, password); 
					bank.users.push_back((newUser));
					bank.saveDatas();
					operation = 0; break;
				}	
			case 2: {
					if (bank.users.size() == 0){
						operation = 0;
						cout << "Please sign up first!" << "\n";
						continue;
					} else {
						ui.printTitle("Enter user id");
						operation = 0;
						cin >> operation;
						ui.printTitle("Enter password");
						cin >> myPw;
						for (int i = 0; i < bank.users.size(); i++){
							if (operation == bank.users[i].id){
								doesBankHave = true;
							}
						}
						if (doesBankHave){
							for (int i = 0; i < bank.users.size(); i++){
								if (operation == bank.users[i].id && myPw == bank.users[i].Password){
									areMatched = true;
									operation = i;
									break;
								}
								else if (operation == bank.users[i].id && myPw != bank.users[i].Password){
									areMatched = false;
								}
							}
							if (areMatched){
								costumer = &bank.users[operation];
								ui.printTitle("Logged in");
							}
							else {
								ui.showResult(Results::InvalidPassword);
							}
						}
						else {
							ui.showResult(Results::NoUser);
						}
						areMatched = false;
						doesBankHave = false;
						operation = 0;
					}
					break; 
				}
				default : {
					ui.printTitle("Invalid Option!");
					break;
				}
		}
	}while (costumer == nullptr);
	timeThread.detach();
	do {
		ui.askTransaction();
		cin >> operation;
		switch (operation){
			case 1: {
				operation = 0;
				ui.askAccountType();
				cin >> operation;
				if (operation < 1 || operation > 4){
					ui.printTitle("Invalid Option!");
					continue;
				}
				emp.createAccount(bank, *costumer, operation, &costumer->accountCounter);
				bank.saveDatas();
				ui.printTitle("Created Successfully!");
				cout << "\n";
				operation = 0;
				continue;
				break;
			}
			case 2: {
				operation = 0;
				if (costumer->userAccounts.size() == 0){
					ui.printTitle("You need an account");
					continue;
				} else {
					ui.printTitle("Enter account id to use");
					for (int i = 0; i < costumer->userAccounts.size(); i++){
						ui.printAccounts(costumer->userAccounts[i]->type_of_account(), costumer->userAccounts[i]->id);
					}
					cin >> operation;
					for (int i = 0; i < costumer->userAccounts.size(); i++){
						if (costumer->userAccounts[i]->id == operation){
							operation = 0;
							ui.menuUI();
							cin >> operation;
							switch (operation){
								case 1: {
									amount = ui.withdraw_and_deposit(costumer->userAccounts[i]->getBalance(), costumer->userAccounts[i]->type_of_account());
									Results result = costumer->userAccounts[i]->withdraw(amount);
									ui.showResult(result);
									if (result == Results::Success){
										bank.saveDatas();
									}
									amount = 0;
									break;
								} 
								case 2: {
									amount = ui.withdraw_and_deposit(costumer->userAccounts[i]->getBalance(), costumer->userAccounts[i]->type_of_account());
									Results result = costumer->userAccounts[i]->deposit(amount);
									ui.showResult(result);
									if (result == Results::Success){
										bank.saveDatas();
									}
									amount = 0;
									break;
								}
								case 3: {
									ui.askTransfer();
									operation = 0;
									cin >> operation;
									switch (operation){
										case 1: {
											operation = 0;
											ui.printTitle("Enter account id to use");
											for (int j = 0; j < costumer->userAccounts.size(); j++){
												ui.printAccounts(costumer->userAccounts[j]->type_of_account(), costumer->userAccounts[j]->id);
											}
											cin >> operation;
											for (int j = 0; j < costumer->userAccounts.size(); j++){
												if (costumer->userAccounts[j]->id == operation){
												operation = 0;
												ui.printTitle("Enter Amount");
												ui.showCurrentBalance(costumer->userAccounts[i]->getBalance(), costumer->userAccounts[i]->type_of_account());
												ui.divider(1);
												cin >> amount;
												Results result = bank.Transfer(*costumer->userAccounts[i], *costumer->userAccounts[j], amount);
												ui.showResult(result);
												if (result == Results::Success){
													bank.saveDatas();
												}
												amount = 0;
												}
											}
											break;
										}
										case 2: {
											doesBankHave = false;
											doesHaveAccount = false;
											operation = 0;
											ui.printTitle("TRANSFER");
											cout << "Enter recipient ID: ";
											cin >> operation;
											ui.divider(2);
											cout << "\n";
											for (int k = 0; k < bank.users.size(); k++){
												if (bank.users[k].id == operation){
													doesBankHave = true;
													Account::Currency myCurrency = costumer->userAccounts[i]->getCurrency();
													for (int h = 0; h < bank.users[k].userAccounts.size(); h++){
														Account::Currency myCurrency1 = bank.users[k].userAccounts[h]->getCurrency();
														if (myCurrency == myCurrency1){
															doesHaveAccount = true;
															ui.printTitle("Enter Amount");
															ui.showCurrentBalance(costumer->userAccounts[i]->getBalance(), costumer->userAccounts[i]->type_of_account());
															ui.divider(1);
															cin >> amount;
															Results result = bank.Transfer(*costumer->userAccounts[i], *bank.users[k].userAccounts[h], amount);
															ui.showResult(result);
															if (result == Results::Success){
																bank.saveDatas();
															}
															amount = 0;
															operation = 0;
															break;
														}
													}
													if (!doesHaveAccount){
														if (bank.users[k].userAccounts.size() != 0){
															ui.printTitle("Enter Amount");
															ui.showCurrentBalance(costumer->userAccounts[i]->getBalance(), costumer->userAccounts[i]->type_of_account());
															ui.divider(1);
															cin >> amount;
															ui.confirmTransfer(*costumer->userAccounts[i], *bank.users[k].userAccounts[0]);
															operation = 0;
															cin >> operation;
															switch (operation){
																case 1: {
																	Results result = bank.Transfer(*costumer->userAccounts[i], *bank.users[k].userAccounts[0], amount);
																	ui.showResult(result);
																	if (result == Results::Success){
																		bank.saveDatas();
																	}
																	amount = 0;
																	operation = 0;
																	break;
																}
																case 2:{
																	ui.showResult(Results::Cancelled);
																	break;
																}
															}
														}
														else { 
															ui.showResult(Results::NoAccount);
														}
													}
												}
											}
											if (!doesBankHave){
												ui.showResult(Results::InvalidID);
											}
											break;
										}
										default : {
											ui.printTitle("Invalid Amount");
											break;
										}
									 }
									}
								}
								break;
								}
							}
							break;
						}
				break;
			}
			case 3: {
				ui.printTitle("Enter account id to see logs");
				for (int i = 0; i < costumer->userAccounts.size(); i++){
						ui.printAccounts(costumer->userAccounts[i]->type_of_account(), costumer->userAccounts[i]->id);
					}
				cin >> operation;
				for (int i = 0; i < costumer->userAccounts.size(); i++){
						if (costumer->userAccounts[i]->id == operation){
							for (int j = 0; j < costumer->userAccounts[i]->transactions.size(); j++){
								ui.showTransactions(costumer->userAccounts[i]->transactions[j].id, costumer->userAccounts[i]->transactions[j].type, costumer->userAccounts[i]->transactions[j].amount, costumer->userAccounts[i]->type_of_account());
							}
							break;
						}
					}
				break;
			}
			case 4 : {
				if (costumer->userLoans.size() == 0){
					cout << "You do not have any loans" << "\n";
				} else {
					for (int i = 0; i < costumer->userLoans.size(); i++){
						ui.showLoans(costumer->userLoans[i]->id, costumer->userLoans[i]->status, costumer->userLoans[i]->principalAmount, costumer->userLoans[i]->totalDebt, costumer->userLoans[i]->interestRate, costumer->userLoans[i]->time, costumer->userLoans[i]->monthlyPayment, costumer->userLoans[i]->remainingDebt, costumer->userLoans[i]->remainingInstallments); // costumer->userLoans[i].nextPayment);
					}
				}
				break;
			}
			case 5 : {
				ui.printTitle("Enter user id");
				operation = 0;
				cin >> operation;
				ui.printTitle("Enter password");
				cin >> myPw;
				for (int i = 0; i < bank.users.size(); i++){
					if (operation == bank.users[i].id){
						doesBankHave = true;
					}
				}
				if (doesBankHave){
					for (int i = 0; i < bank.users.size(); i++){
						if (operation == bank.users[i].id && myPw == bank.users[i].Password){
							areMatched = true;
							operation = i;
							break;
						}
						else if (operation == bank.users[i].id && myPw != bank.users[i].Password){
							areMatched = false;
						}
					}
					if (areMatched){
						costumer = &bank.users[operation];
						ui.printTitle("Logged in");
					}
					else {
						ui.showResult(Results::InvalidPassword);
					}
				}
				else {
					ui.showResult(Results::NoUser);
				}
				areMatched = false;
				doesBankHave = false;
				operation = 0;
				break;
			}
			case 6: {
				if (costumer->userAccounts.size() == 0){
					cout << "Create an account first" << "\n";
				}
				else {
					operation = 0;
					ui.printTitle("LOAN");
					cout << "How much dollars do you want to take a loan" << "\n";
					cin >> amount;
					emp.evaluateLoan(*costumer, bank, amount);
				}
				bank.saveDatas();
				continue;
			}
			case 7: {
				running = false;
				break;
			}
			default : {
				ui.printTitle("Invalid Option!");
				break;
			}
		}
	} while (running); 
	return 0;
}
