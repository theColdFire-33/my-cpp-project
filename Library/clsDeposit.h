#pragma once
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"

class clsDeposit : protected clsScreen
{
private:

static void _Print(clsBankClient c)
{
    cout << "\nClient Card:";
    cout << "\n_______________________________________\n";
    cout << "\nFirstName   : " << c.GetFirstName();
    cout << "\nLastName    : " << c.GetLastName();
    cout << "\nFull Name   : " << c.FullName();
    cout << "\nEmail       : " << c.GetEmail();
    cout << "\nPhone       : " << c.GetPhone();
    cout << "\nAcc. Number : " << c.AccountNumber();
    cout << "\nPassword    : " << c.GetPinCode();
    cout << "\nBalance     : " << c.GetAccountBalance();
    cout << "\n_______________________________________\n";
}
static string _ReadAccountNumber()
{
    string AccountNumber = "";
    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;
    return AccountNumber;
}

public:

static void ShowDepositScreen()
{
    _DrawScreenHeader("\t   Deposit Screen");
    string AccountNumber = _ReadAccountNumber();

    while (!clsBankClient::IsClientExist(AccountNumber))
    {
        cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
        AccountNumber = _ReadAccountNumber();
    }
    

    clsBankClient client1 = clsBankClient::Find(AccountNumber);
    _Print(client1);

    double Amount = 0;
    cout << "\nPlease enter deposit amount? ";
    Amount = clsInputValidate::ReadDblNumber();

    cout << "\nAre you sure you want to perform this transaction? Y/N : ";
    char Answer = 'n';
    cin >> Answer;
    if (Answer == 'Y' || Answer == 'y')
    {
        client1.Deposit(Amount);
        cout << "\nAmount Deposited Successfully.\n";
        cout << "\nNew Balance Is: " << client1.GetAccountBalance();
    }
    else
    {
        cout << "\nOperation was cancelled.\n";
    }
}
};
