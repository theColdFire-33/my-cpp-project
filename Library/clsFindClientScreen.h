#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsFindClient : protected clsScreen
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

public:
static void FindClient()
{
    if(!checkAccessRights(clsUser::enPermissions::pFindClient))
    {
        return;
    }

    string Title = "\t  Update Client Screen";
    _DrawScreenHeader(Title); // from clsScreen

    cout << "\nPlease Enter Account Number\n";
    string AccountNumber = clsInputValidate::ReadString();
    while (!clsBankClient::IsClientExist(AccountNumber))
    {
        cout << "\nThis Account Number Is Not True, Try Other One\n";
        string AccountNumber = clsInputValidate::ReadString();
    }
    clsBankClient Client = clsBankClient::Find(AccountNumber);

    if (!Client.IsEmpty())
    {
        cout << "\nClient Found :-)\n";
    }
    else
    {
        cout << "\nClient Is Not Found :-(\n";
    }
    _Print(Client);
}
};
