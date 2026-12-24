#pragma once
#include<iostream>
using namespace std;
#include "clsDate.h"
class clsInputValidate
{
public:
	static string ReadString()
	{
		string S1 = "";
		getline(cin >> ws, S1);
		return S1;
	}
	static bool IsNumberBetween(int Number, int From, int To)
	{
		return (Number >= From && Number <= To);
	}

	static bool IsNumberBetween(double Number, double From, double To)
	{
		return (Number >= From && Number <= To);
	}


	static bool IsDateBetween(ClsDate Date, ClsDate StartDate, ClsDate EndDate)
	{
		if ((ClsDate::IsDate1AfterDate2(Date, StartDate) || ClsDate::IsDate1EqualsDate2(Date, StartDate))
			&&
			(ClsDate::IsDate1BeforDate2(Date, EndDate) || ClsDate::IsDate1EqualsDate2(Date, EndDate)))
		{
			return true;
		}
		if ((ClsDate::IsDate1AfterDate2(Date, EndDate) || ClsDate::IsDate1EqualsDate2(Date, EndDate))
			&&
			(ClsDate::IsDate1BeforDate2(Date, StartDate) || ClsDate::IsDate1EqualsDate2(Date, StartDate)))
		{
			return true;
		}
		return false;
	}

	static int ReadIntegNumber()
	{
		string ErrorMessage = "Invalid Number!,Enter again\n";
		int Number = 0;
		cout << "Please Enter an Integ Number \n";
		while (!(cin >> Number))
		{
			cout << ErrorMessage;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "\n";
		}
		return Number;
	}
	static int ReadIntegNumber(int From, int To)
	{
		string ErrorMessage = "Invalid Number!,Enter again\n";
		int Number = 0;
		cout << "Please Enter an Integ Number Between " << From << " : " << To << "\n";
		while (!(cin >> Number) || (Number < From || Number > To))
		{
			cout << ErrorMessage;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
		return Number;
	}
	static int ReadIntegerNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		int Number;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static int ReadIntegerNumberBetween(int From, int To, string ErrorMessage = "Number is not within range, Enter again:\n")
	{
		int Number = ReadIntegerNumber();

		while (!IsNumberBetween(Number, From, To))
		{
			cout << ErrorMessage;
			Number = ReadIntegerNumber();
		}
		return Number;
	}


	static double ReadDblNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		double Number;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static double ReadDblNumberBetween(double From, double To, string ErrorMessage = "Number is not within range, Enter again:\n")
	{
		double Number = ReadDblNumber();

		while (!IsNumberBetween(Number, From, To)) {
			cout << ErrorMessage;
			Number = ReadDblNumber();
		}
		return Number;
	}

	static float ReadFloatNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		float Number;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static short ReadShortNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		short Number;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}

	static short ReadShortNumberBetween(short From, short To, string ErrorMessage = "Number is not within range, Enter again:\n")
	{
		short Number = ReadShortNumber();

		while (!IsNumberBetween(Number, From, To))
		{
			cout << ErrorMessage;
			Number = ReadShortNumber();
		}
		return Number;
	}
};