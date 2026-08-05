#include <iostream>
#include <string>
#include <vector>

using namespace std;

enum class Results{
	Success,
	AccountFrozen,
	InvalidAmount,
	InsufficientFunds,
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
	NoOutstandingDebt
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
	void showTransaction (){
		cout << "Transaction" << "\n";
		cout << "ID: " << id << "\n";
		cout << "Type: " << type << "\n";
		cout << "Amount: " << amount << "\n\n";
	}
};

class Account{
	public:
	int transactionCounter = 1;
	int id;
	double balance;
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
		Account (int i1, int* nextID){
			id = *nextID;
			balance = 0.0;
			currency = static_cast<Currency>(i1);
			(*nextID)++;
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
		void transfer();
		void billPayment();
		double getBalance(){
			return balance;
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
};

class BankCard{
	string cardNumber;
	string cvv;
	string expiry;
	bool isBlocked;
	void block();
	void activate();
};

class Loan{
	double interestRate;
	double remainingDebt;
	double monthlyPayment;
	void payInstallment();
	double calculateInterest();
};

class User{
	public:
	int accountCounter = 1;
	static int nextID;
	int id;
	string Name;
	User (string name){
		Name = name;
		id = nextID;
		nextID++;
	}
		vector<Account> userAccounts;
		vector<BankCard> userCards;
		vector<Loan> userLoans;
		double creditScore;
};

int User::nextID = 1;

class Bank;

class Employee{
	public:
	void approveLoan();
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
	public:
	vector<User> users;
	vector<Employee> employees;
	vector<Transaction> transactions;
	vector<Account> accounts; // there is a bug here.
};

void Employee::createAccount(Bank& bank, User& user, int i, int* nextID){
	Account newAccount(i, nextID);
	user.userAccounts.push_back(newAccount);
	bank.accounts.push_back(newAccount);
}

int main (){
	
	double operation=0;
	Bank bank;
	string myName;
	Employee emp;
	User* costumer = nullptr;
	do{
		cout << "Welcome to the bank!" << "\n";
		cout << "1:Sign up\t2:Log in as existing" << "\n";
		cin >> operation;
		if (operation == 1){
			cout << "What is your name?" << "\n";
			cin >> myName;
			User newUser(myName);
			bank.users.push_back(newUser);
			costumer = &bank.users.back();
			operation = 0;
		} else {
			if (bank.users.size() == 0){
				operation = 0;
				cout << "Please sign up first!" << "\n";
				continue;
			} else {
				operation = 0;
				for (int i = 0; i < bank.users.size(); i++){
					cout << "User Name:" << bank.users[i].Name << "\n";
					cout << "User ID:" << bank.users[i].id << "\n\n";
				}
				cout << "Please enter user id to log in" << "\n";
				cin >> operation;
				for (int j = 0; j < bank.users.size(); j++){
					if (bank.users[j].id == operation){
						operation = 0;
						costumer = &bank.users[j];
						break;
					}
				}
				break;
			}
		}
	}while (true);
	do {
		 // All of these outputs for control. I ll delete them later and i know there is at least one bug. I am deferring them for now :)
		cout << "Choose what do you want do(1:Create an account, 2:Exit, 3:Use your account, 4:Show IDs, 5:Show Transaction Logs)" << "\n";
		cin >> operation;
		if (operation == 1){
			operation = 0;
			cout << "What type of account do you want to create?" << "\n";
			cout << "Options:" << "1.USD\t2.EUR\t3.GBP\t4.TRY." << "\n";
			cin >> operation;
			emp.createAccount(bank, *costumer, operation, &costumer->accountCounter);
			cout << "Your account has been created successfully!" << "\n";
			operation = 0;
			continue;
		} 
		else if (operation == 3){
			if (costumer->userAccounts.size() == 0){
				cout << "Please create an account first!" << "\n";
				continue;
			}
			else {
				cout << "Which account do you want to use:" << "\n";
				for (int i = 0; i < costumer->userAccounts.size(); i++){
				cout << "Account(" << costumer->userAccounts[i].type_of_account() <<") id: " << costumer->userAccounts[i].id << "\n";
				}
				cout << "Please enter account id to use." << "\n";
				cin >> operation;
				for (int i = 0; i < costumer->userAccounts.size(); i++){
					if (costumer->userAccounts[i].id == operation){
						operation = 0;
						cout << "Choose what do you want to do(1:withdraw, 2:deposit)" << "\n";
						cin >> operation;
						if (operation == 1){
							operation = 0;
							cout << "You have " << costumer->userAccounts[i].getBalance() << " cash." << "\n";
							cout << "How much do you want to withdraw" << "\n";
							cin >> operation;
							Results result = costumer->userAccounts[i].withdraw(operation);
							switch (result){
								case Results::Success: cout << "You withdrawed " << operation << " cash." << "\n";
									cout << "Your current balance is " << costumer->userAccounts[i].getBalance() << " cash." << "\n"; break;
								case Results::InvalidAmount: cout << "Please enter only digits!" << "\n"; break;
								case Results::InsufficientFunds: cout << "You do not have enough balance to withdraw!" << "\n"; break;
							}
							operation = 0;
						} 
						else if (operation == 2){
							operation = 0;
							cout << "You have " << costumer->userAccounts[i].getBalance() << " cash." << "\n";
							cout << "How much do you want to deposit?" << "\n";
							cin >> operation;
							Results result = costumer->userAccounts[i].deposit(operation);
							switch (result){
								case Results::Success: cout << "You deposited " << operation << " cash." << "\n";
									cout << "Your current balance is " << costumer->userAccounts[i].getBalance() << " cash." << "\n"; break;
								case Results::InvalidAmount: cout << "Please enter only digits!" << "\n"; break;
								case Results::InsufficientFunds: cout << "You do not have enough balance to withdraw!" << "\n"; break;
							}
							operation = 0;
						}
						break;
					}
				}
			}
		}
		else if(operation == 4){
			operation = 0;
			cout << "User id: " << costumer->id << "\n";
			for (int i = 0; i < costumer->userAccounts.size(); i++){
				cout << "Account(" << costumer->userAccounts[i].type_of_account() <<") id: " << costumer->userAccounts[i].id << "\n";
			}
			continue;
		}
		else if (operation == 5){
			operation = 0;
			cout << "Which account's transaction do you want to see." << "\n";
			for (int i = 0; i < costumer->userAccounts.size(); i++){
				cout << "Account(" << costumer->userAccounts[i].type_of_account() <<") id: " << costumer->userAccounts[i].id << "\n";
				}
			cout << "Please enter account id to use." << "\n";
			cin >> operation;
			for (int i = 0; i < costumer->userAccounts.size(); i++){
				if (costumer->userAccounts[i].id == operation){
					for (int j = 0; j < costumer->userAccounts[i].transactions.size(); j++){
						costumer->userAccounts[i].transactions[j].showTransaction();
					}
					break;
				}
			}
		} else {
			break;
		}
	} while (true);
	return 0;
}
