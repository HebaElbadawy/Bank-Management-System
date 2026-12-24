#pragma once
#include <iostream>
#include"ClsBankClient.h"
#include"clsInputValidate.h"
#include"clsScreen.h"
class clsUpdateClientScreen :protected clsScreen
{
private:
    static void  _ReadClientInfo(ClsBankClient& Client)
    {

        cout << "\nEter Frist Name ? \n\n";
        Client.FirstName = clsInputValidate::ReadString();

        cout << "Enter Last Name ? \n\n";
        Client.LastName = clsInputValidate::ReadString();

        cout << "Enter Email ? \n\n";
        Client.Email = clsInputValidate::ReadString();

        cout << "Please enter a Phone? \n\n";
        Client.Phone = clsInputValidate::ReadString();

        cout << "Please enter a PinCode? \n\n";
        Client.PinCode = clsInputValidate::ReadString();

        cout << "Please enter a AccountBalance? \n\n";
        Client.AccountBalance = clsInputValidate::ReadFloatNumber();
    }
    static void _Print(ClsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.FirstName;
        cout << "\nLastName    : " << Client.LastName;
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nEmail       : " << Client.Email;
        cout << "\nPhone       : " << Client.Phone;
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nPassword    : " << Client.PinCode;
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";

    }
public:
   static void ShowUpdateClientScreen()
   {
       if (!CheckAccessRights(clsUser::enPermissions::pUpdateClients))
       {
           return;// this will exit the function and it will not continue
       }
       _DrawScreenHeader("\tUpdate Client Screen");
        string AccountNumber = "";

        cout << "\nPlease Enter Client Account Number: ";
        AccountNumber = clsInputValidate::ReadString();

        while (!ClsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        ClsBankClient Client1 = ClsBankClient::Find(AccountNumber);
        _Print(Client1);
        cout << "\nAre you sure you want to update this Client y/n? ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            cout << "\n\nUpdate Client Info:";
            cout << "\n____________________\n";
            _ReadClientInfo(Client1);

            ClsBankClient::enSaveResults SaveResult;

            SaveResult = Client1.Save();

            switch (SaveResult)
            {
            case  ClsBankClient::enSaveResults::svSucceeded:
            {
                cout << "\nAccount Updated Successfully :-)\n";
                _Print(Client1);
                break;
            }
            case ClsBankClient::enSaveResults::svFaildEmptyObject:
            {
                cout << "\nError account was not saved because it's Empty";
                break;

            }


            case ClsBankClient::enSaveResults::svFaildAccountNumberExists:
            {
                cout << "\nError account was not saved because account number is used!\n";
                break;

            }
            }
        }
   }
};

