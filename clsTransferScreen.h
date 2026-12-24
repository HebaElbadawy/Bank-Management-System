#pragma once
#include<iostream>
#include"clsScreen.h"
#include"ClsBankClient.h"
//#include"clsGolbal.h"
#include"clsInputValidate.h"
class clsTransferScreen : protected clsScreen 
{
private:
	static void _PrintClient(ClsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFull Name   : " << Client.FullName();
		cout << "\nAcc. Number : " << Client.AccountNumber();
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n___________________\n";

	}
	static string _ReadAccountNumber(string Massage)
	{
		string AccountNumber = "";
		cout <<Massage ;
		cin >> AccountNumber;
		while (!ClsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
			AccountNumber = _ReadAccountNumber("\n Enter Anther one\n");
		}
		return AccountNumber;
	}
	static double _ReadAmount(ClsBankClient SourceClient)
	{
		double Amount = 0;
		cout << "\nPlease Enter Transfer Amount? ";
		Amount = clsInputValidate::ReadDblNumber();
		if (Amount > SourceClient.AccountBalance)
		{
			cout << "Amount Exceed InValid Balance Enter Anther one\n";
			Amount = clsInputValidate::ReadDblNumber();
		}
		return Amount;
	}
public:
	static void ShowTransferScreen()
	{
		_DrawScreenHeader("\t   Transfer Screen");
		string TransferFrom = _ReadAccountNumber("\nPlease enter AccountNumber To Transfer From?\n");
		
		ClsBankClient  SourceClient = ClsBankClient::Find(TransferFrom);
		_PrintClient(SourceClient);

		string TransferTo = _ReadAccountNumber("\nPlease enter AccountNumber To Transfer To?\n");
		ClsBankClient DestinationClient = ClsBankClient::Find(TransferTo);
		_PrintClient(DestinationClient);
		
		double Amount = _ReadAmount(SourceClient);
		cout << "\nAre you sure you want to perform this transaction? ";
		char Answer = 'n';
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			if (SourceClient.Transfer(Amount, DestinationClient, CurrentUser.UserName))
			{
				cout << "\nTransfer done successfully\n";
			}
			else
			{
				cout << "\nTransfer Faild \n";
			}
		}
			_PrintClient(SourceClient);
			_PrintClient(DestinationClient);
		
	}
};

