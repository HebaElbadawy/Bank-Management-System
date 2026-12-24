#pragma once
#include <sstream>
#include <iostream>
#include <string>
using namespace std;
class ClsDate
{
private:
	short _Day = 0;
	short _Month = 0;
	short _Year = 0;
public:
	ClsDate()
	{
		time_t  t = time(0);
		struct tm  Timenow;
		localtime_s(&Timenow, &t);
		_Year = Timenow.tm_year + 1900;
		_Month = Timenow.tm_mon + 1;
		_Day = Timenow.tm_mday;
	}

	ClsDate(short Day, short Month, short Year)
	{
		_Day = Day;
		_Month = Month;
		_Year = Year;
	}

	ClsDate(short NumberOfDay, short Year)
	{
		sDate Date = ReadDate(NumberOfDay, Year)
			; this->_Day = Date.Days;
		; this->_Month = Date.Month;
		; this->_Year = Date.Year;

	}

	ClsDate(string Date)
	{
		stringstream ss(Date);
		string Part;
		getline(ss, Part, '/');
		this->_Day = stoi(Part);
		getline(ss, Part, '/');
		this->_Month = stoi(Part);
		getline(ss, Part, '/');
		this->_Year = stoi(Part);

	}
	void SetDay(short Day)
	{
		_Day = Day;
	}
	short GetDay()
	{
		return _Day;
	}
	__declspec(property(get = GetDay, put = SetDay)) short
		Day;

	void SetMonth(short Month)
	{
		_Month = Month;
	}
	short GetMonth()
	{
		return _Month;
	}
	__declspec(property(get = GetMonth, put = SetMonth)) short
		Month;

	void SetYear(short Year)
	{
		_Year = Year;
	}
	short GetYear()
	{
		return _Year;
	}
	__declspec(property(get = GetYear, put = SetYear)) short
		Year;

	void setDate(short Day, short Month, short Year)
	{
		_Day = Day;
		_Month = Month;
		_Year = Year;

	}
	void Print()
	{
		cout << _Day << "/" << _Month << "/" << _Year << endl;

	}
	static bool IsleapYear(short Year)
	{
		if ((Year % 400 == 0) || (Year % 4 == 0 && Year % 100 != 0))
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	static short NumberOfDaysInMonth(short Year, short Month)
	{

		if (Month <= 0 || Month > 12)
		{
			return 0;
		}
		short NumberOfDays[12] = { 31 , 28 , 31 , 30 , 31 , 30 ,31, 31 , 30 , 31 , 30 ,31 };
		return (Month == 2) ? (IsleapYear(Year) ? 29 : 28) : NumberOfDays[Month - 1];
	}
	static short ReadDaysOrderInYear(short Year, short Month, short Day)
	{
		short Days = 0;

		for (short i = 1; i < Month; i++)
		{
			Days = Days + NumberOfDaysInMonth(Year, i);
		}
		Days = Days + Day;
		return Days;
	}
	static struct sDate
	{
		short Year;
		short Month;
		short Days;
	};
	static sDate ReadDate(short DaysOrderInYear, short Year)
	{
		sDate Date;
		short RemainingDays = DaysOrderInYear;
		short MonthsDays = 0;
		Date.Year = Year;
		Date.Month = 1;
		while (true)
		{
			MonthsDays = NumberOfDaysInMonth(Year, Date.Month);
			if (RemainingDays > MonthsDays)
			{
				RemainingDays -= MonthsDays;
				Date.Month++;
			}
			else
			{
				Date.Days = RemainingDays;
				break;
			}
		}
		return Date;

	}
	static short NumberOfDaysInYear(short Year)
	{
		return IsleapYear(Year) ? 366 : 356;
	}
	static short ReadNumberOfHours(short Year)
	{
		return NumberOfDaysInYear(Year) * 24;
	}

	static  int ReadNumberOfMintues(short Year)
	{
		return NumberOfDaysInYear(Year) * 24 * 60;
	}
	static int ReadNumberOfSeconds(short Year)
	{
		return NumberOfDaysInYear(Year) * 24 * 60 * 60;

	}
	static void printYear(short Year)
	{
		cout << "Number Of Days    in Year [ " << Year << " ] is " << NumberOfDaysInYear(Year) << endl;
		cout << "Number Of Hours    in Year [ " << Year << " ] is " << ReadNumberOfHours(Year) << endl;
		cout << "Number Of Mintues  in Year [ " << Year << " ] is " << ReadNumberOfMintues(Year) << endl;
		cout << "Number Of Seconds  in Year [ " << Year << " ] is " << ReadNumberOfSeconds(Year) << endl;
	}

	void PrintYear()
	{
		printYear(this->_Year);
	}

	static short ReadNumberOfHours(short Year, short Month)
	{
		return NumberOfDaysInMonth(Year, Month) * 24;
	}

	static int ReadNumberOfMintues(short Year, short Month)
	{
		return ReadNumberOfHours(Year, Month) * 60;
	}

	static int ReadNumberOfSeconds(short Year, short Month)
	{
		return ReadNumberOfMintues(Year, Month) * 60;

	}
	static void printYearMonth(short Year, short Month)
	{
		cout << "Number Of Days  in Year [ " << Year << "  ] is ";
		cout << NumberOfDaysInYear(Year) << endl;
		cout << "Number Of Days  in Month [ " << Month << "  ] is ";
		cout << NumberOfDaysInMonth(Year, Month) << endl;
		cout << "Number Of Hours  in Month [ " << Month << " ] is ";
		cout << ReadNumberOfHours(Year, Month) << endl;
		cout << "Number Of Mintues  in Month [ " << Month << " ] is ";
		cout << ReadNumberOfMintues(Year, Month) << endl;
		cout << "Number Of Seconds  in Month [ " << Month << " ] is ";
		cout << ReadNumberOfSeconds(Year, Month) << endl;

	}
	void PrintYearMonth()
	{
		printYearMonth(this->_Year, this->_Month);
	}

	static short NumberOfDayInWeek(short Year, short Month, short Day)
	{
		short a = (14 - Month) / 12;
		short y = Year - a;
		short m = Month + 12 * a - 2;
		short d = (Day + y + (y / 4) - (y / 100) + (y / 400) + (31 * m / 12)) % 7;
		return d;
	}
	static string DayNameOfWeek(short d)
	{
		string arrDayNameOfWeek[] = { "Subday" , "Monday" , "Tuouesday" ,"Websday" , "Therday","Friday" , "Starday" };
		return arrDayNameOfWeek[d];
	}

	string DayNameOfWeek()
	{
		return DayNameOfWeek(NumberOfDayInWeek(this->_Year, this->_Month, this->_Day));
	}

	static string DateToString(ClsDate Date)
	{
		return to_string(Date .Day) + " / " + to_string(Date .Month) + " / " + to_string(Date .Year);
	}

	string DateToString()
	{
		return DateToString(*this);
	}
	static enum enDateCompare { Befor = -1, Equal = 0, After = 1 };

	static bool IsDate1BeforDate2(ClsDate Date1, ClsDate Date2)
	{
		return (Date1.Year < Date2.Year) ? true : ((Date1.Year == Date2.Year) ?
			(Date1.Month < Date2.Month ? true :
				(Date1.Month == Date2.Month ? Date1.Day < Date2.Day : false)) : false);
	}

	bool IsDate1BeforDate2(ClsDate Date2)
	{
		return IsDate1BeforDate2(*this, Date2);
	}

	static bool IsDate1EqualsDate2(ClsDate Date1, ClsDate Date2)
	{
		return (Date1.Year == Date2.Year && Date1.Month == Date2.Month && Date1.Day == Date2.Day);

		/* return (Date1.Year == Date2.Year ) ? ((Date1.Month == Date2.Month) ?
		((Date1.Day == Date2.Day)? true : false): false ) : false  ; */
	}

	bool IsDate1EqualsDate2(ClsDate Date2)
	{
		return IsDate1EqualsDate2(*this, Date2);
	}

	static bool IsDate1AfterDate2(ClsDate Date1, ClsDate Date2)
	{
		// return (!IsDate1EqualsDate2(Date1 ,Date2)&& !IsDate1BeforDate2(Date1 , Date2)) ;

		return (Date1.Year > Date2.Year) ? true : ((Date1.Year == Date2.Year) ?
			(Date1.Month > Date2.Month ? true :
				(Date1.Month == Date2.Month ? Date1.Day > Date2.Day : false)) : false);
	}

	bool sDate1AfterDate2(ClsDate Date2)
	{
		return IsDate1AfterDate2(*this, Date2);
	}
	static enDateCompare CompareDates(ClsDate Date1, ClsDate Date2)
	{

		if (IsDate1BeforDate2(Date1, Date2))
		{
			return enDateCompare::Befor;
		}

		else  if (IsDate1EqualsDate2(Date1, Date2))
		{
			return enDateCompare::Equal;
		}

		//else if(IsDate1AfterDate2(Date1 ,Date2))

		return enDateCompare::After;

	}

	static bool IsDateBetween2(ClsDate Date, ClsDate Date1, ClsDate Date2)
	{
		if (CompareDates(Date, Date1) == Befor || CompareDates(Date
			, Date2) == After)
		{

			return false;
		}
		return true;
	}

	bool IsDateBetween(ClsDate Date, ClsDate Date1, ClsDate Date2)
	{
		return IsDateBetween2(Date, Date1, Date2);
	}
	static string GetSystemDateTimeString()
	{
		//system datetime string
		time_t t = time(0);
		struct tm  Timenow;
		localtime_s(&Timenow, &t);

		short Day, Month, Year, Hour, Minute, Second;

		Year = Timenow.tm_year + 1900;
		Month= Timenow.tm_mon + 1;
		Day =  Timenow.tm_mday;
		Hour = Timenow.tm_hour;
		Minute = Timenow.tm_min;
		Second = Timenow.tm_sec;

		return (to_string(Day) + "/" + to_string(Month) + "/"
			+ to_string(Year) + " - "
			+ to_string(Hour) + ":" + to_string(Minute)
			+ ":" + to_string(Second));

	}
};