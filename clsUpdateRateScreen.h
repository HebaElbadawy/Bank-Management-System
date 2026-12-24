#pragma once
#include<iostream>
#include"clsCurrency.h"
#include"clsScreen.h"
using namespace std;
class clsUpdateRateScreen : protected clsScreen
{
private:
    static void _PrintCurrency(clsCurrency Currency)
    {
        cout << "\n\nCurrency Card:\n";
        cout << "_____________________________\n";
        cout << "\nCountry    : " << Currency.Country();
        cout << "\nCode       : " << Currency.CurrencyCode();
        cout << "\nName       : " << Currency.CurrencyName();
        cout << "\nRate(1$) = : " << Currency.Rate();

        cout << "\n_____________________________\n";
    }
    
public:
    static void UpdateRate()
    {
        string CurrencyCode;
        _DrawScreenHeader("\t\t  UpdateRate");
        cout << "Please Enter Currency Code\n";
        cin >> CurrencyCode;
        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            cout << "\nCurrency Code Is Not Found Enter Anther one\n";
            cin >> CurrencyCode;
        }
       clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
       _PrintCurrency(Currency);
        string Answer = "";
        cout << "Are You Sure To Want Update The Rate of This Currency y/n\n";
        cin >> Answer;
        if (Answer == "y" || "Y")
        {
            float Rate;
            cout << "Update Currency Rate :\n";
            cout << "--------------------\n";
            cout << "Enter New Rate : \n";
            cin >> Rate;
            Currency.UpdateRate(Rate);
            cout << "\nCurrency Rate Updated Successfully :-)\n";
            _PrintCurrency(Currency);
        }
    }
};

