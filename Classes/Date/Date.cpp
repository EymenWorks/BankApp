#include "Date.h"

Date::Date(){
	day = 1;
	month = 1;
	year = 2000;
}

void Date::nextMonth(){
	month++;
	if(month > 12){
		month = 1;
		year++;
	}
	something(*this);
}

void Date::timeSystem (){
	while(true){
		std::this_thread::sleep_for(MONTH_DURATION);
		std::cout << "One month has been passed!" << "\n";
		nextMonth();
	}
}

std::string Date::getDate(){
	std::string currentMonth;
	switch (month){
		case 1: currentMonth = " Jan "; break;
		case 2: currentMonth = " Feb "; break;
		case 3: currentMonth = " Mar "; break;
		case 4: currentMonth = " Apr "; break;
		case 5: currentMonth = " May "; break;
		case 6: currentMonth = " Jun "; break;
		case 7: currentMonth = " Jul "; break;
		case 8: currentMonth = " Aug "; break;
		case 9: currentMonth = " Sep "; break;
		case 10: currentMonth = " Oct "; break;
		case 11: currentMonth = " Nov "; break;
		case 12: currentMonth = " Dec "; break;
	}
	std::string currentDay = std::to_string(day);
	std::string currentYear = std::to_string(year);
	return currentDay + currentMonth + currentYear;
}

int Date::getMonth(){
	return month;
}

int Date::getYear(){
	return year;
}

void Date::setMonth(int months){
	month = months;
	if (month > 12){
		month = 1;
		year++;
	}
}

void Date::setYear(int years){
	year = years;
}
