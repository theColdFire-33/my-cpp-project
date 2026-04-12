#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsClientsListScreen.h"
#include "clsAddClientScreen.h"
#include "clsDeleteClient.h"
#include "clsUpdateClient.h"
#include "clsFindClientScreen.h"
#include "clsTransScreen.h"
#include "clsManageUsersScreen.h"
#include "clsCurrencyExchange.h"
#include "clsLoginRegister.h"
#include "Global.h"
#include <iomanip>
using namespace std;

class clsMainScreen :protected clsScreen
{

private:
enum enMainMenueOptions
{
    eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
    eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6,
    eManageUsers = 7, eLoginRegiser = 8, eExchangeCurrency = 9,eExit = 10
};

static short _ReadMainMenueOption()
{
    cout <<setw(37) << left << ""<< "Choose what do you want to do? [1 to 9]? ";
    short Choice = clsInputValidate::ReadShortNumberBetween(1,10,"Enter Number between 1 to 10? ");
    return Choice;
}
static void _GoBackToMainMenue()
{
    cout << setw(37) << left << ""<<"\n\tPress any key to go back to Main Menue...\n";
    cin.ignore();
    cin.get();
    ShowMainMenue();
}

static void _ShowAllClientsScreen()
{
    // cout << "\nClient List Screen Will be here...\n";
    clsClientsListScreen::ShowClientsList();
}

static void _ShowAddNewClientsScreen()
{
    // cout << "\nAdd New Client Screen Will be here...\n";
    clsAddClientScreen::AddNewClient();
}

static void _ShowDeleteClientScreen()
{
    // cout << "\nDelete Client Screen Will be here...\n";
    clsDeleteClient::DeleteClient();
}

static void _ShowUpdateClientScreen()
{
    // cout << "\nUpdate Client Screen Will be here...\n";
    clsUpdateClient::UpdateClient();
}

static void _ShowFindClientScreen()
{
    // cout << "\nFind Client Screen Will be here...\n";
    clsFindClient::FindClient();
}

static void _ShowTransactionsMenue()
{
    // cout << "\nTransactions Menue Will be here...\n";
    clsTransactionsScreen::ShowTransactionsMenue();
}

static void _ShowManageUsersMenue()
{
    // cout << "\nUsers Menue Will be here...\n";
    clsMangerUsersScreen::ShowManageUserScreen();
    
}

static void _ShowLoginRegiserMenue()
{
    // login register will be here
    clsLoginRegister::ShowLoginRegisterScreen();
}

static void _ShowCurrencyScreen()
{
    // cout << "Currency Screen Will Be Here";
    clsCurrencyExchangeMainScreen::ShowCurrenciesMenue();
}

static void _Logout()
    {
        // cout << "\nEnd Screen Will be here...\n";
        CurrentUser = clsUser::Find("", "");

    }

static void _PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
{
    switch (MainMenueOption)
    {
    case enMainMenueOptions::eListClients:
    {
        system("clear");
        _ShowAllClientsScreen();
        _GoBackToMainMenue();
        break;
    }
    case enMainMenueOptions::eAddNewClient:
        system("clear");
        _ShowAddNewClientsScreen();
        _GoBackToMainMenue();
        break;
    case enMainMenueOptions::eDeleteClient:
        system("clear");
        _ShowDeleteClientScreen();
        _GoBackToMainMenue();
        break;
    case enMainMenueOptions::eUpdateClient:
        system("clear");
        _ShowUpdateClientScreen();
        _GoBackToMainMenue();
        break;
    case enMainMenueOptions::eFindClient:
        system("clear");
        _ShowFindClientScreen();
        _GoBackToMainMenue();
        break;
    case enMainMenueOptions::eShowTransactionsMenue:
        system("clear");
        _ShowTransactionsMenue();
        _GoBackToMainMenue();
        break;
    case enMainMenueOptions::eManageUsers:
        system("clear");
        _ShowManageUsersMenue();
        _GoBackToMainMenue();
        break;
    case enMainMenueOptions::eLoginRegiser:
        system("clear");
        _ShowLoginRegiserMenue();
        _GoBackToMainMenue();
        break;
    case enMainMenueOptions::eExchangeCurrency:
        system("clear");
        _ShowCurrencyScreen();
        _GoBackToMainMenue();
        break;
    case enMainMenueOptions::eExit:
        system("clear");
        // _ShowEndScreen();
        //Login();
        _Logout();
        break;
    }
}

public:
static void ShowMainMenue()
    {
        system("clear");
        _DrawScreenHeader("\t\tMain Screen");

        cout << setw(37) << left <<""<< "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\tMain Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
        cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
        cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
        cout << setw(37) << left << "" << "\t[4] Update Client Info.\n";
        cout << setw(37) << left << "" << "\t[5] Find Client.\n";
        cout << setw(37) << left << "" << "\t[6] Transactions.\n";
        cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
        cout << setw(37) << left << "" << "\t[8] Login Register.\n";
        cout << setw(37) << left << "" << "\t[9] Currencys Screen\n";
        cout << setw(37) << left << "" << "\t[10] Logout.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerfromMainMenueOption((enMainMenueOptions)_ReadMainMenueOption());
    }
};
