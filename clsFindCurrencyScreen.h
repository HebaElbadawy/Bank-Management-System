#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsCurrency.h"
#include"clsInputValidate.h"
class clsFindCurrencyScreen : protected clsScreen  
{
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
    static void _ShowResault(clsCurrency Currency)
    {
        if (!Currency.IsEmpty())
        {
            cout << "\nCurrency Found\n";
                _PrintCurrency(Currency);
        }
        else
        {
            cout << "\nCurrency Not Found\n";
        }
    }

 public:
    static void FindCurrency()
    {
          _DrawScreenHeader("\t\t  Find Currency");
          int Answer = 0; 
          cout << "\nFind By :[1]Currency Code or [2]Country ?\n";
          cin >> Answer;
          if (Answer == 1)
          {
              string CurrencyCode;
              cout << "Enter Currency Code \n";
              cin >> CurrencyCode;
              while (!clsCurrency::IsCurrencyExist(CurrencyCode))
              {
                  cout << "\nCurrency Code Is Not Found Enter Anther one\n";
                  cin >> CurrencyCode;
              }
              clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
              _ShowResault(Currency);
          }
          else if (Answer == 2)
          {
              string CountryName;
              cout << "Entry Country Name \n";
              cin >> CountryName;
              while (!clsCurrency::IsCurrencyExistByCountry(CountryName))
              {
                  cout << "Country Name Not Found Enter Anther one \n";
                  cin >> CountryName;
              }
              clsCurrency Currency = clsCurrency::FindByCountry(CountryName);
              _ShowResault(Currency);
          }

    }
};

