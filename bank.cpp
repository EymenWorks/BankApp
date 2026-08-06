#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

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

class terminalUI {
	public:
	void showResult (Results result){
		switch (result){
		case Results::Success: printTitle("Completed successfully!"); break;
		case Results::InvalidAmount: printTitle("Enter only digits"); break;
		case Results::InsufficientFunds: printTitle("You dont have enough money"); break;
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
		cout << "|" << " 4: Exit" << right << setw(33) << "|" << "\n";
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
	void withdraw_or_deposit(){
		printTitle("BANK");
		cout << "|" << " 1: Withdraw" << right << setw(29) << "|" << "\n";
		cout << "|" << " 2: Deposit" << right << setw(30) << "|" << "\n";
		divider (1);
	}
	void showCurrentBalance(double i){
		string s = to_string(i);
		cout << "|" << " Current balance: " << i << right << setw(30-s.length()) << "|" << "\n";
	}
	double withdraw_and_deposit(double balance){
		double amount;
		divider(1);
		showCurrentBalance(balance);
		printTitle("Enter amount to withdraw/deposit");
		cin >> amount;
		return amount;
	}
	void showTransactions(int id, string type, double amount){
		string s = to_string(id);
		string str = to_string(amount);
		printTitle("Transaction");
		cout << "|" << " ID: " << id  << right << setw(36-s.length()) << "|" << "\n";
		cout << "|" << " Type: " << type  << right << setw(34-type.length()) << "|" << "\n";
		cout << "|" << " Amount: " << amount << right << setw(39-str.length()) << "|" << "\n";
		divider(1);
	}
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
		vector<Account*> userAccounts;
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
	bank.accounts.push_back(newAccount);
	user.userAccounts.push_back(&bank.accounts.back());
}

int main (){
	
	double amount=0;
	int operation=0;
	Bank bank;
	bank.accounts.reserve(1000);
	string myName;
	Employee emp;
	terminalUI ui;
	User* costumer = nullptr;
	bool running = true;
	do{
		ui.mainMenu();
		cin >> operation;
		switch (operation){
			case 1: {
					ui.askName();
					cin.ignore();
					getline(cin, myName);
					User newUser(myName);
					bank.users.push_back((newUser));
					costumer = &bank.users.back();
					operation = 0; break;
				}	
			case 2: {
					if (bank.users.size() == 0){
						operation = 0;
						cout << "Please sign up first!" << "\n";
						continue;
					} else {
						for (int i = 0; i < bank.users.size(); i++){
							ui.printUsers(bank.users[i].Name, bank.users[i].id);
						}
						ui.printTitle("Please enter user id to log in");
						operation = 0;
						cin >> operation;
						for (int i = 0; i < bank.users.size(); i++){
							if (bank.users[i].id == operation){
								operation = 0;
								costumer = &bank.users[i];
								break;
							}
						}
						break;
					}			 
				}
				default : {
					ui.printTitle("Invalid Option!");
					break;
				}
		}
	}while (costumer == nullptr);
	do {
		ui.askTransaction();
		cin >> operation;
		switch (operation){
			operation = 0;
			case 1: {
				ui.askAccountType();
				cin >> operation;
				emp.createAccount(bank, *costumer, operation, &costumer->accountCounter);
				ui.printTitle("Created Successfully!");
				cout << "\n";
				operation = 0;
				continue;
				break;
			}
			case 2: {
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
							ui.withdraw_or_deposit();
							cin >> operation;
							switch (operation){
								case 1: {
									amount = ui.withdraw_and_deposit(costumer->userAccounts[i]->getBalance());
									Results result = costumer->userAccounts[i]->withdraw(amount);
									ui.showResult(result);
									amount = 0;
									break;
								} 
								case 2: {
									amount = ui.withdraw_and_deposit(costumer->userAccounts[i]->getBalance());
									Results result = costumer->userAccounts[i]->deposit(amount);
									ui.showResult(result);
									break;
								}
								default : {
									ui.printTitle("Invalid Option!");
									break;
								} 
							}
						}
					}
					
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
								ui.showTransactions(costumer->userAccounts[i]->transactions[j].id, costumer->userAccounts[i]->transactions[j].type, costumer->userAccounts[i]->transactions[j].amount);
							}
							break;
						}
					}
				break;
			}
			case 4: {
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
