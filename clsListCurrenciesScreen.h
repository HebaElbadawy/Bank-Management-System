#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsCurrency.h"
#include <iomanip>
class clsListCurrenciesScreen :protected clsScreen
{
private:
    static void _PrintCurrency(clsCurrency Currency)
    {
        cout << setw(8) << left << "" << "| " << setw(35) << left << Currency.Country();
        cout << "| " << setw(25) << left << Currency.CurrencyCode();
        cout << "| " << setw(35) << left << Currency.CurrencyName() ;
        cout << "| " << setw(20) << left <<Currency.Rate();

    }
public:
    static void ListCurrencies()
    {
        vector <clsCurrency> vCurrency = clsCurrency::GetListCurrencies();
        string Title = "\t  List Currencies";
        string SubTitle = "\T   ( " + to_string(vCurrency.size()) + ") .Currency(s)";
        _DrawScreenHeader(Title ,SubTitle);
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(35) << "Country";
        cout << "| " << left << setw(25) << "Currency Code";
        cout << "| " << left << setw(35) << "Currency Name";
        cout << "| " << left << setw(20) << "Rate";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;
        if (vCurrency.size() == 0)
        {
            cout << "\t\t\t\t No Currencies Available In The System\n";
        }
        else
        {
            for (clsCurrency Currency : vCurrency)
            {
                _PrintCurrency(Currency);
                cout << endl;
            }
        }
    }
};

