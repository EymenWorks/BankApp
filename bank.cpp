#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <map>
#include <fstream>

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
	NoOutstandingDebt,
	InvalidID,
	Cancelled,
	NoAccount,
	InvalidPassword,
	NoUser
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
	string Password;
	string Name;
	User (string name, string password){
		Name = name;
		id = nextID;
		Password = password;
		nextID++;
	}
	User (int ID, string name, string password){
		Name = name;
		id = ID;
		Password = password;
		nextID = ++ID;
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
			int transactionNumber;
			int accountID;
			int transactionID;
			int accountCurrency;
			string transactionType;
			double accountBalance;
			double transactionAmount;
			string myPassword;
			while (load_datas >> userID){
				load_datas.ignore();
				getline (load_datas, userName);
				load_datas >> myPassword;
				User u1 (userID,userName,myPassword);
				users.push_back(u1);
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
		cout << "|" << " 4: Change user" << right << setw(26) << "|" << "\n";
		cout << "|" << " 5: Exit" << right << setw(33) << "|" << "\n";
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
	do {
		ui.askTransaction();
		cin >> operation;
		switch (operation){
			case 1: {
				operation = 0;
				ui.askAccountType();
				cin >> operation;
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
			case 5: {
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
