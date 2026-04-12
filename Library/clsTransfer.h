#pragma once
#include <iomanip>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsString.h"

class clsTransfer : protected clsScreen
{
private:
static void _Print(clsBankClient client)
{
    cout << "\nUser Card:";
    cout << "\n___________________________________________________\n";
    cout << "\nAccount Number   : " << client.AccountNumber();
    cout << "\nFull Name        : " << client.FullName();
    cout << "\nBalance          : " << client.GetAccountBalance();
    cout << "\n___________________________________________________\n";
}
static string _ReadAccountNumber(string msg)
{
    string AccountNumber;
    cout << msg;
    AccountNumber = clsInputValidate::ReadString();
    while (!clsBankClient::IsClientExist(AccountNumber))
    {
        cout << "Account Number Is Not Found, Enter Agin: ";
        AccountNumber = clsInputValidate::ReadString();
    }
    return AccountNumber;
}
static double _ReadAmount(clsBankClient SourceClient)
{
    double Amount;
    cout << "Enter Transfer Amount: ";
    Amount = clsInputValidate::ReadDblNumber();
    while (Amount > SourceClient.GetAccountBalance())
    {
        cout << "\nAmount Exceeds The Avelable Balance, Enter Amount Smoler Than: " << SourceClient.GetAccountBalance();
        Amount = clsInputValidate::ReadDblNumber();
    }
    return Amount;
}

public:

static void ShowTransferSrcreen()
{
    _DrawScreenHeader("\tTransfer Screen");
    clsBankClient SourceClient = clsBankClient::Find(_ReadAccountNumber("\nEnter Account Number You Want To Transfer From: "));
    _Print(SourceClient);
    clsBankClient DistnationClient = clsBankClient::Find(_ReadAccountNumber("\nEnter Account Number You Want To Transfer To: "));
    while (SourceClient.AccountNumber() == DistnationClient.AccountNumber())
    {
        cout << "Oops! You Try To Transfer To The Same Account Number, Enter Again: ";
        DistnationClient = clsBankClient::Find(_ReadAccountNumber("\nEnter Account Number You Want To Transfer To: "));
    }
    _Print(DistnationClient);
    double Amount = _ReadAmount(SourceClient);
    cout << "\nAre You Sure You Want To Transfer This Amount? " << Amount << " Y/N: ";
    
    char Answer = 'n';
    cin >> Answer;
    if (Answer == 'y' || Answer == 'Y')
    {
        SourceClient.Transfer(Amount, DistnationClient, CurrentUser.GetUserName());
        cout << "Transfer Done Successfully.\n";
    }
    else
    {
        cout << "Transfer Falid.\n";
    }
    _Print(SourceClient);
    _Print(DistnationClient);
}

};
