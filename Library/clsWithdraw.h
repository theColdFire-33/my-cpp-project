#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

class clsWithdraw :protected clsScreen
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

static void ShowWithdrawScreen()
{
    _DrawScreenHeader("\t   Withdraw Screen");
    
    string AccountNumber = _ReadAccountNumber();
    while (!clsBankClient::IsClientExist(AccountNumber))
    {
        cout << "\nThis Client Is Not Exist Try Another One\n";
        AccountNumber = _ReadAccountNumber();
    }
    clsBankClient Client1 = clsBankClient::Find(AccountNumber);
    _Print(Client1);

    double Amount = 0;
    cout << "\nPlease enter Withdraw amount? ";
    Amount = clsInputValidate::ReadDblNumber();
    
    cout << "\nAre you sure you want to perform this transaction? Y/N : ";
    char Answer = 'n';
    cin >> Answer;
    if (Answer == 'Y' || Answer == 'y')
    {
        if(Client1.Withdraw(Amount))
        {
            cout << "\nAmount Withdraw Successfully.\n";
            cout << "\nNew Balance Is: " << Client1.GetAccountBalance();
        }
        else
        {
            cout << "\nError the amount is begger than your balance\n";
        }
    }
    else
    {
        cout << "\nOperation was cancelled.\n";
    }
}
};
