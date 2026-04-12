#pragma once
#include <iostream>
using namespace std;
class clsDate {

public:
static string getCurrentDate()
	{
		// الحصول على الوقت الحالي
		time_t now = time(0);
		tm *ltm = localtime(&now);
	
		// استخراج السنة والشهر واليوم وتنسيقها كـ "YYYY-MM-DD"
		int year = 1900 + ltm->tm_year;
		int month = 1 + ltm->tm_mon;
		int day = ltm->tm_mday;
	
		// تحويل القيم إلى نص منسق
		char dateStr[11];
		sprintf(dateStr, "%04d-%02d-%02d", year, month, day);
		
		return std::string(dateStr);
	}
static string GetSystemDateTimeString()
	{
		//system datetime string
		time_t t = time(0);
		tm* now = localtime(&t);

		short Day, Month, Year,Hour,Minute,Second;

		Year = now->tm_year + 1900;
		Month = now->tm_mon + 1;
		Day = now->tm_mday;
		Hour = now->tm_hour;
		Minute = now->tm_min;
		Second = now->tm_sec;

		return (to_string(Day) + "/" + to_string(Month) + "/"
			+ to_string(Year) + " - "
			+ to_string(Hour) + ":" + to_string(Minute)
			+ ":" + to_string(Second));

	}
};
