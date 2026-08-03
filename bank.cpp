#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Transaction{
	public:
	int id;
	Transaction (int* nextID){
		id = *nextID;
		*nextID++;
	}
	double amount;
	int date;
	int type;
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
		bool withdraw(double amount){
			if (amount > 0){
				if (balance >= amount){
					balance -= amount;
					return true;
				}
				else {
					return false;
				}
			} 
			else {
				return false;
			}
		}
		bool deposit(double amount){
			if (amount > 0){
				balance += amount;
				return true;
			} else {
				return false;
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
	User (){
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
	vector<Account> accounts;
};

void Employee::createAccount(Bank& bank, User& user, int i, int* nextID){
	Account newAccount(i, nextID);
	user.userAccounts.push_back(newAccount);
	bank.accounts.push_back(newAccount);
}

int main (){
	
	double operation=0;
	Bank bank;
	User costumer;
	Employee emp;
	do {
		cout << "Welcome the bank!" << "\n"; // All of these outputs for control. I ll delete them later and i know there is at least one bug. I am deferring them for now :)
		cout << "Choose what do you want do(1:Create an account, 2:Exit)" << "\n";
		cin >> operation;
		if (operation == 1){
			operation = 0;
			cout << "What type of account do you want to create?" << "\n";
			cout << "Options:" << "1.USD\t2.EUR\t3.GBP\t4.TRY." << "\n";
			cin >> operation;
			emp.createAccount(bank, costumer, operation, &costumer.accountCounter);
			cout << "Your account has been created successfully!" << "\n";
			operation = 0;
		} else {
			break;
		}
		cout << "Choose what do you want do(1:withdraw, 2:deposit, 3:showIDs)" << "\n";
		cin >> operation;
		if (operation == 1){
			operation = 0;
			cout << "You have " << costumer.userAccounts[0].getBalance() << " cash." << "\n";
			cout << "How much do you want to withdraw" << "\n";
			cin >> operation;
			costumer.userAccounts[0].withdraw(operation);
			cout << "You withdrawed " << operation << " cash." << "\n";
			cout << "Your current balance is " << costumer.userAccounts[0].getBalance() << " cash." << "\n";
			operation = 0;
		}
		else if (operation == 2){
			operation = 0;
			cout << "You have " << costumer.userAccounts[0].getBalance() << " cash." << "\n";
			cout << "How much do you want to deposit" << "\n";
			cin >> operation;
			costumer.userAccounts[0].deposit(operation);
			cout << "You deposited " << operation << " cash." << "\n";
			cout << "Your current balance is " << costumer.userAccounts[0].getBalance() << " cash." << "\n";
			operation = 0;
		}
		else if (operation == 3){
			operation = 0;
			cout << "User id: " << costumer.id << "\n";
			for (int i = 0; i < costumer.userAccounts.size(); i++){
				cout << "Account(" << costumer.userAccounts[i].type_of_account() <<") id: " << costumer.userAccounts[i].id << "\n";
			}
		}
	} while (true);
	return 0;
}
