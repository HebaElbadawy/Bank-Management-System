#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsCurrency.h"
#include"clsInputValidate.h"
using namespace std;
class clsCurrrencyCalculatorScreen : protected clsScreen
{
private:
    static float _ReadAmount()
    {
        cout << "\nEnter Amount to Exchange: ";
        float Amount = 0;

        Amount = clsInputValidate::ReadFloatNumber();
        return Amount;
    }
    static void _PrintCurrencyCard(clsCurrency Currency , string Title = "Currency Card : ")
    {
        cout << "\n" << Title << "\n";
        cout << "_____________________________\n";
        cout << "\nCountry    : " << Currency.Country();
        cout << "\nCode       : " << Currency.CurrencyCode();
        cout << "\nName       : " << Currency.CurrencyName();
        cout << "\nRate(1$) = : " << Currency.Rate();

        cout << "\n_____________________________\n";
    }
    static clsCurrency GetCurrency(string Message)
    {
        string CurrencyCode;
        cout << Message << endl;

        CurrencyCode = clsInputValidate::ReadString();

        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            cout << "\nCurrency is not found, choose another one: ";
            CurrencyCode = clsInputValidate::ReadString();
        }

        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
        return Currency;

    }
    static void _PrintCalculationsResults(float Amount, clsCurrency Currency1, clsCurrency Currency2)
    {
        _PrintCurrencyCard(Currency1 , "Currency From : ");
        float AmountInUSD = Currency1.ConvertToUSD(Amount);
        cout << "\n" << Amount << " " << Currency1.CurrencyCode() << " = " << AmountInUSD << " USD\n\n";
        if (Currency2.CurrencyCode() == "USD")
        {
            return;
        }

        cout << "\nConverting from USD to:\n";
        float AmountInCurrency2 = Currency1.ConvertToantherCurrency(Amount,Currency2);
        _PrintCurrencyCard(Currency2, "Currency To : ");

        cout << "\n" << Amount << " " << Currency1.CurrencyCode() << " = ";
        cout << AmountInCurrency2   << " " << Currency2.CurrencyCode() << endl;
    }
public:
    static void CurrencyCalculator()
    {
       
        string Answer = "";

        do
        {
            system("cls");
            _DrawScreenHeader("\t Currency Calculator Screen ");
            clsCurrency CurrencyFrom = GetCurrency("Please Enter Currency1 Code");
            clsCurrency CurrencyTo = GetCurrency("Please Enter Currency2 Code");
            float Amount = _ReadAmount() ;
            _PrintCalculationsResults(Amount, CurrencyFrom, CurrencyTo);
                      
            cout << "\n\nAre You Sure To Perform Anther Calculator y/n \n";
            cin >> Answer;
        } while (Answer == "y" || Answer == "Y");

    }
};

