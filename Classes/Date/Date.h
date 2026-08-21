#ifndef DATE_H
#define DATE_H

#include <chrono>
#include <thread>
#include <iostream>
#include <string>
#include <functional>

class Date {
	int day;
	int month;
	int year;
	
	public:
		Date();
		void nextMonth();
		const std::chrono::minutes MONTH_DURATION = std::chrono::minutes(2);
		void timeSystem ();
		std::string getDate();
		std::function<void(Date&)> something;
		int getMonth();
		int getYear();
		void setMonth(int months);
		void setYear(int years);
};


#endif
