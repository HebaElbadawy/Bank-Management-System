#pragma once
#include<iostream>
#include"clsScreen.h"
#include"ClsBankClient.h"
using namespace std;
class clsAddNewClientScreen : protected clsScreen
{
private:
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
   static void  ReadClientInfo(ClsBankClient& Client)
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
public:
   static void AddNewClient()
   {
       if (!CheckAccessRights(clsUser::enPermissions::pAddNewClient))
       {
           return;// this will exit the function and it will not continue
       }
        string AccountNumber = "";
        _DrawScreenHeader("\t  Add New Client Screen");
         cout << "\nPlease Enter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();
        while (ClsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number Is Already Used, Choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        ClsBankClient NewClient = ClsBankClient::GetAddNewClientObject(AccountNumber);


        ReadClientInfo(NewClient);

        ClsBankClient::enSaveResults SaveResult;

        SaveResult = NewClient.Save();

        switch (SaveResult)
        {
        case  ClsBankClient::enSaveResults::svSucceeded:
        {
            cout << "\nAccount Addeded Successfully :-)\n";
            _Print(NewClient);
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

};

