#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsDeposit.h"
#include "clsWithdraw.h"
#include "clsTotal.h"
#include "clsTransfer.h"
#include "clsTransferLog.h"
#include <iostream>
#include <iomanip>
using namespace std;

class clsTransactionsScreen :protected clsScreen
{
private:
enum enTransactionMenueOptions { eDeposit=1, eWithdraw=2, eShowTotalBalance=3,  eShowTransfer=4, enTransferLog=5, eShowMainMenue=6 };
static short _ReadTransactionMenueOption()
{
    cout << setw(37) << left << "" << "choose what do you want to do from 1 to 4: ";
    short choice = clsInputValidate::ReadShortNumberBetween(1, 6);
    return choice;
}
static void _ShowDepositScreen()
{
    // cout << "\nDeposit Screen Will Be Here";
    clsDeposit::ShowDepositScreen();
}
static void _ShowWithdrawScreen()
{
    // cout << "\nWithdraw Screen Will Be Here";
    clsWithdraw::ShowWithdrawScreen();
}
static void _ShowTotalBalanceScreen()
{
    // cout << "\nTotalBalance Screen Will Be Here";
    clsTotal::ShowTotalBalances();
}
static void _GoToTransactionsScreen()
{
    cout << "\n\nPress any key to go back to Transactions Menue...";
    cin.ignore();
    cin.get();
    ShowTransactionsMenue();
}
static void _ShowTransferScreen()
{
    clsTransfer::ShowTransferSrcreen();
}
static void _ShowTransferLogScreen()
{
    // cout << "Transfer Log Will Be Here.\n";
    clsTransferLog::ShowTransferLog();
}
static void _PerformTransactionsMenueOptions(enTransactionMenueOptions option)
{
    switch(option)
    {
        case enTransactionMenueOptions::eDeposit :
            system("clear");
            _ShowDepositScreen();
            _GoToTransactionsScreen();
            break;
        case enTransactionMenueOptions::eWithdraw :
            system("clear");
            _ShowWithdrawScreen();
            _GoToTransactionsScreen();
            break;
        case enTransactionMenueOptions::eShowTransfer :
            system("clear");
            _ShowTransferScreen();
            _GoToTransactionsScreen();
            break;
        case enTransactionMenueOptions::eShowTotalBalance :
            system("clear");
            _ShowTotalBalanceScreen();
            _GoToTransactionsScreen();
            break;
        case enTransactionMenueOptions::enTransferLog :
            system("clear");
            _ShowTransferLogScreen();
            _GoToTransactionsScreen();
            break;
        case enTransactionMenueOptions::eShowMainMenue :
            // No Code here will go to main screen otumaticly :-)
            break;
    }
}

public:
static void ShowTransactionsMenue()
{
    if(!checkAccessRights(clsUser::enPermissions::pTransactions))
    {
        return;
    }

    system("clear");
    _DrawScreenHeader("\t  Transactions Screen");
    cout << setw(37) << left << "" << "========================================\n";
    cout << setw(37) << left << "" << "\t\t   Transactions Menue\n";
    cout << setw(37) << left << "" << "========================================\n";
    cout << setw(37) << left << "" << "\t[1] Deposit Screen\n";
    cout << setw(37) << left << "" << "\t[2] Withdraw Screen\n";
    cout << setw(37) << left << "" << "\t[3] Total Balances Screen\n";
    cout << setw(37) << left << "" << "\t[4] Transfer Screen\n";
    cout << setw(37) << left << "" << "\t[5] Transfer Log\n";
    cout << setw(37) << left << "" << "\t[6] Main Menue\n";
    cout << setw(37) << left << "" << "========================================\n";
    _PerformTransactionsMenueOptions((enTransactionMenueOptions)_ReadTransactionMenueOption());
}
};
