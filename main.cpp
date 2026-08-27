#include "Classes/Bank/Bank.h"
#include "Classes/User/User.h"
#include "Classes/Date/Date.h"
#include "Classes/Employee/Employee.h"
#include "Classes/TerminalUI/TerminalUI.h"
#include "Classes/BankCard/BankCard.h"
#include "Classes/ATM/ATM.h"
#include "Enums/Currency.h"

using namespace std;

int main (){
	double amount=0;
	int operation=0;
	Bank bank;
	Date date;
	bank.accounts.reserve(1000);
	bank.loans.reserve(1000);
	date.something = [&bank] (Date& date) {
		bank.payLoans(date);
		bank.saveDatas(date);
	};
	thread timeThread(&Date::timeSystem, &date);
	string myName;
	string myPw;
	string myCards;
	Employee emp;
	TerminalUI ui;
	User* costumer = nullptr;
	bool running = true;
	bool doesBankHave = false;
	bool doesHaveAccount = false;
	string password;
	bool areMatched = false;
	bank.loadDatas(date);
	ATM atm1(7000, 7000, Currency::GBP, "London");
	ATM atm2(10000, 10000, Currency::USD, "Washington");
	ATM atm3(12500, 12500, Currency::EUR, "Berlin");
	ATM atm4(15000, 15000, Currency::TRY, "Ankara");
	bank.ATMs.push_back(atm1);
	bank.ATMs.push_back(atm2);
	bank.ATMs.push_back(atm3);
	bank.ATMs.push_back(atm4);
	do{
		ui.mainMenu();
		cin >> operation;
		switch (operation){
			case 1: {
				operation = 0;
				ui.bankMenuUI();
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
							bank.saveDatas(date);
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
					case 3: {
							running = false;
							bank.saveDatas(date);
							break;
						}
					default : {
						ui.printTitle("Invalid Option!");
						break;
					}
				}
				break;
			}
			case 2: {
				operation = 0;
				ui.askATMLocation(bank);
				cin >> operation;
				int currentATM;
				if (operation > bank.ATMs.size()){
					ui.printTitle("Invalid Option");
					continue;
				} else {
					currentATM = --operation;
				}
				bool doesCardExist = false;
				int currentCard;
				ui.askCard();
				cin.ignore();
				getline(cin, myCards);
				for (int i = 0; i < bank.cards.size(); i++){
					if (myCards == bank.cards[i].cardNumber || myCards == bank.cards[i].getCardNumber()){
						doesCardExist = true;
						currentCard = i;
						break;
					}
				}
				if(doesCardExist){
					ui.askCardPIN();
					cin >> operation;
					if (operation == bank.cards[currentCard].PIN){
						ui.ATMMenuUI();
						operation = 0;
						cin >> operation;
						switch (operation){
							case 1: {
									amount = 0;
									std::cout << "How much money do you want to withdraw?" << "\n";
									cin >> amount;
									Results r1 = bank.ATMs[currentATM].withdraw(amount, bank.cards[currentCard].userID, bank, date);
									ui.showResult(r1);
									bank.saveDatas(date);
								break;
							}
							case 2: {
									amount = 0;
									std::cout << "How much money do you want to deposit?" << "\n";
									cin >> amount;
									Results r1 = bank.ATMs[currentATM].deposit(amount, bank.cards[currentCard].userID, bank, date);
									ui.showResult(r1);
									bank.saveDatas(date);
								break;
							}
							case 3: {
								running = false;
								bank.saveDatas(date);
								break;
							}
							default: {
								ui.printTitle("Invalid Option!");
								break;
							}
						}
					}
				} else {
					ui.showResult(Results::NoCard);
				}
				break;
			}
			case 3:{
				running = false;
				bank.saveDatas(date);
				break;
			}
			default: {
				ui.printTitle("Invalid Option!");
				break;
			}
		}
	}while (costumer == nullptr && running);
	timeThread.detach();
	do {
		if (!running) break;
		cout << date.getDate() << "\n";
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
				bank.saveDatas(date);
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
									Results result = costumer->userAccounts[i]->withdraw(amount, date);
									ui.showResult(result);
									if (result == Results::Success){
										bank.saveDatas(date);
									}
									amount = 0;
									break;
								} 
								case 2: {
									amount = ui.withdraw_and_deposit(costumer->userAccounts[i]->getBalance(), costumer->userAccounts[i]->type_of_account());
									Results result = costumer->userAccounts[i]->deposit(amount, date);
									ui.showResult(result);
									if (result == Results::Success){
										bank.saveDatas(date);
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
												Results result = bank.Transfer(*costumer->userAccounts[i], *costumer->userAccounts[j], amount, date);
												ui.showResult(result);
												if (result == Results::Success){
													bank.saveDatas(date);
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
													Currency myCurrency = costumer->userAccounts[i]->getCurrency();
													for (int h = 0; h < bank.users[k].userAccounts.size(); h++){
														Currency myCurrency1 = bank.users[k].userAccounts[h]->getCurrency();
														if (myCurrency == myCurrency1){
															doesHaveAccount = true;
															ui.printTitle("Enter Amount");
															ui.showCurrentBalance(costumer->userAccounts[i]->getBalance(), costumer->userAccounts[i]->type_of_account());
															ui.divider(1);
															cin >> amount;
															Results result = bank.Transfer(*costumer->userAccounts[i], *bank.users[k].userAccounts[h], amount, date);
															ui.showResult(result);
															if (result == Results::Success){
																bank.saveDatas(date);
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
																	Results result = bank.Transfer(*costumer->userAccounts[i], *bank.users[k].userAccounts[0], amount, date);
																	ui.showResult(result);
																	if (result == Results::Success){
																		bank.saveDatas(date);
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
								ui.showTransactions(costumer->userAccounts[i]->transactions[j].id, costumer->userAccounts[i]->transactions[j].type, costumer->userAccounts[i]->transactions[j].amount, costumer->userAccounts[i]->type_of_account(), costumer->userAccounts[i]->transactions[j].date.getDate());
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
						ui.showLoans(costumer->userLoans[i]->id, costumer->userLoans[i]->status, costumer->userLoans[i]->principalAmount, costumer->userLoans[i]->totalDebt, costumer->userLoans[i]->interestRate, costumer->userLoans[i]->time, costumer->userLoans[i]->monthlyPayment, costumer->userLoans[i]->remainingDebt, costumer->userLoans[i]->remainingInstallments, costumer->userLoans[i]->nextPayment);
					}
				}
				break;
			}
			case 5 : {
				operation = 0;
				ui.askBankCard();
				cin >> operation;
				switch (operation){
					case 1: {
						operation = 0;
						ui.askPIN();
						cin >> operation;
						emp.createCard(*costumer, operation, date, bank);
						ui.showBankCard(*costumer);
						break;
					}
					case 2: {
						if (costumer->userCards.size() == 0){
							ui.showResult(Results::NoCard);
							break;
						} else {
							ui.showBankCard(*costumer);
							break;
						}
					}
					case 3: continue; break;
				}
				break;
			}
			case 6 : {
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
			case 7: {
				if (costumer->userAccounts.size() == 0){
					cout << "Create an account first" << "\n";
				}
				else {
					operation = 0;
					ui.printTitle("LOAN");
					cout << "How much dollars do you want to take a loan" << "\n";
					cin >> amount;
					emp.evaluateLoan(*costumer, bank, amount, date);
				}
				bank.saveDatas(date);
				continue;
			}
			case 8: {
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
