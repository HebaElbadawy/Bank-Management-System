#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsCurrency.h"
#include"clsInputValidate.h"
#include"clsListCurrenciesScreen.h"
#include"clsFindCurrencyScreen.h"
#include"clsUpdateRateScreen.h"
#include"clsCurrrencyCalculatorScreen.h"
#include <iomanip>
using namespace std;
class clsCurrencyExchangeScreen : protected clsScreen 
{
private:
    enum enCurrencyOptions
    {
        eListCurrencies = 1, eFindCurrency = 2, eUpdateRate = 3,
        eCurrencyCalculactor = 4, eMainMenue = 5,
    };
    static short _ReadCurrencyExchangeOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 5]? ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 5, "Enter Number between 1 to 5? ");
        return Choice;
    }
    static  void _GoBackToCurrencyMenue()
    {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Currency Exchange Menue...\n";
        system("pause>0");
        ShowCurrencyExchangeScreen();
    }
    static void _ShowListCurrenciesScreen()
    {
       clsListCurrenciesScreen ::ListCurrencies() ;
    }
    static void _ShowFindCurrencyScreenn()
    {
        clsFindCurrencyScreen::FindCurrency();
    }
    static void _ShowUpdataRateScreen()
    {
        clsUpdateRateScreen::UpdateRate();
    }
    static void _ShowCurrencyCalculactorScreen()
    {
        clsCurrrencyCalculatorScreen::CurrencyCalculator();
    }
    
    static void _PerfromCurrencyExchangeOption(enCurrencyOptions CurrencyOption)
    {
        switch (CurrencyOption)
        {
        case clsCurrencyExchangeScreen::eListCurrencies:
        {
            system("cls");
            _ShowListCurrenciesScreen();
            _GoBackToCurrencyMenue();
            break;
        }
        case clsCurrencyExchangeScreen::eFindCurrency:
        {
            system("cls");
            _ShowFindCurrencyScreenn();
            _GoBackToCurrencyMenue();
            break;
        }
        case clsCurrencyExchangeScreen::eUpdateRate:
            system("cls");
            _ShowUpdataRateScreen();
            _GoBackToCurrencyMenue();
            break;
        case clsCurrencyExchangeScreen::eCurrencyCalculactor:
        {
            system("cls");
            _ShowCurrencyCalculactorScreen();
            _GoBackToCurrencyMenue();
            break;
        }
        case clsCurrencyExchangeScreen::eMainMenue:
        {


            break;
        }
        }
    }
public:
    static void ShowCurrencyExchangeScreen()
    {
        system("cls");
        _DrawScreenHeader("\t Currency Exchange Menue Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t  Currency Exchange Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Currencies.\n";
        cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
        cout << setw(37) << left << "" << "\t[3] Updta Rate.\n";
        cout << setw(37) << left << "" << "\t[4] Currency Calculactor.\n";
        cout << setw(37) << left << "" << "\t[5] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerfromCurrencyExchangeOption((enCurrencyOptions)_ReadCurrencyExchangeOption());
    
    }
};

