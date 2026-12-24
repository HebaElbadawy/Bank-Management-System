#pragma once
#include<iostream>
using namespace std;
#include "ClsBankClient.h"
#include "clsInputValidate.h"
#include"clsScreen.h"
#include"clsDeposit.h"
#include"clsWithdrawScreen.h"
#include"clsTotalBalancesScreen.h"
#include"clsTransferScreen.h"
#include"clsTransferListScreen.h"
#include <iomanip>

class clsTransactionsScreen : protected clsScreen 
{
private:
    enum enTransactionsMenueOptions 
    {
        eDeposit = 1, eWithdraw = 2,
        eShowTotalBalance = 3, eShowTransfer = 4, eTransferList = 5, eShowMainMenue = 6
    };
    static short ReadTransactionsMenueOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 4]? ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 6, "Enter Number between 1 to 4? ");
        return Choice;
    }
    static void _GoBackToTransactionsMenue()
    {
        cout << "\n\nPress any key to go back to Transactions Menue...";
        system("pause>0");
        ShowTransactionsScreen();
    }
    static void _ShowDepositScreen()
    {
        clsDeposit::ShowDepositScreen();
    }
    static void _ShowWithdraw()
    {
        clsWithdrawScreen::ShowWithdrawScreen();
    }
    static void _ShowTotalBalance()
    {
        clsTotalBalancesScreen::ShowTotalBalances();
    }
    static void _ShowTransfer()
    {
        clsTransferScreen ::ShowTransferScreen() ;
    }
    static void _ShowTransferList()
    {
        clsTransferListScreen::ShowTransferRegisterRecordScreen();
    }
    static void _PerformTransactionsMenueOption(enTransactionsMenueOptions TransactionsMenueOption)
    {
        switch (TransactionsMenueOption)
        {
        case enTransactionsMenueOptions::eDeposit:
        {
            system("cls");
            _ShowDepositScreen();
            _GoBackToTransactionsMenue();
            break;
        }
        case enTransactionsMenueOptions::eWithdraw:
        {
            system("cls");
            _ShowWithdraw();
            _GoBackToTransactionsMenue();
            break;
        }
        case enTransactionsMenueOptions::eShowTotalBalance:
        {
            system("cls");
            _ShowTotalBalance();
            _GoBackToTransactionsMenue();
            break;
        }
        case enTransactionsMenueOptions::eShowTransfer:
        {
            system("cls");
            _ShowTransfer();
            _GoBackToTransactionsMenue();
            break;
        }
        case enTransactionsMenueOptions::eTransferList:
        {
            system("cls");
            _ShowTransferList();
            _GoBackToTransactionsMenue();
            break;
        }
        case enTransactionsMenueOptions::eShowMainMenue :
        {
           
        }
        }
    }

public :
	static void ShowTransactionsScreen()
	{
        if (!CheckAccessRights(clsUser::enPermissions::pTranactions))
        {
            return;// this will exit the function and it will not continue
        }
        system("cls");
        _DrawScreenHeader("\t\tTransactionsScreen");
        
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\tTransaction Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Deposit.\n";
        cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
        cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
        cout << setw(37) << left << "" << "\t[4] Transfer.\n";
        cout << setw(37) << left << "" << "\t[5] Transfer List.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";
        _PerformTransactionsMenueOption((enTransactionsMenueOptions)ReadTransactionsMenueOption());
	}
};

