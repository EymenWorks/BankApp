#ifndef RESULTS_H
#define RESULTS_H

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
	CashDepositNotAllowed, //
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
	NoUser, //
	NoCard //
};

#endif
