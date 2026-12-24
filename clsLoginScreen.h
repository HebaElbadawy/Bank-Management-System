#pragma once
#include<iostream>
#include "clsUser.h"
#include"clsGolbal.h"
#include"clsScreen.h"
#include"clsMainScreen.h"
using namespace std;
class clsLoginScreen :protected clsScreen
{
private:
	static bool _Login()
	{
		bool LoginFaild = false;
		string Username;
		string Password;
		short FaildLoginCount = 0;

		do
		{
			if (LoginFaild)
			{
				FaildLoginCount++;
				cout << "\n InValid UserName / Password \n\n";
				cout << "\n You have " << (3 - FaildLoginCount) << "Trail(s) To Login\n";
			}

			if (FaildLoginCount == 3)
			{
				cout << "\nYour are Locked after 3 faild trails \n\n";
				return false;
			}
			cout << "Enter Username? ";
			cin >> Username;

			cout << "Enter Password? ";
			cin >> Password;

			CurrentUser = clsUser::Find(Username, Password);
			LoginFaild = CurrentUser.IsEmpty();

		} while (LoginFaild);
		CurrentUser.RegstirLoginFile();
		clsMainScreen::ShowMainMenue();
		return true;
	}
public:
	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("\t  Login Screen");
		return _Login();

	}
};

