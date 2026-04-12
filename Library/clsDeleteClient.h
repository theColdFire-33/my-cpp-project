#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"


class clsDeleteClient : protected clsScreen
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
    static void DeleteClient()
{
    if(!checkAccessRights(clsUser::enPermissions::pDeleteClient))
    {
        return;
    }

    string Title = "\t  Delete Client Screen";
    _DrawScreenHeader(Title); // from clsScreen

    string AccountNumber = "";
    cout << "Pleas enter account number: ";
    AccountNumber = clsInputValidate::ReadString();
    while (!clsBankClient::IsClientExist(AccountNumber))
    {
        cout << "this account is not exist pleas try another one: ";
        AccountNumber = clsInputValidate::ReadString();
    }
    clsBankClient Client = clsBankClient::Find(AccountNumber);
    Client.Print();
    cout << "Are you sure you want to delete this client? y/n : ";
    char Answer = 'n';
    cin >> Answer;
    if (Answer == 'Y' || Answer == 'y')
    {
        if (Client.Delete())
        {
            cout << "\nClient is deleted successfully.\n";
            _Print(Client);
        }
        else
        {
            cout << "\nError client was not deleted";
        }
    }

}
};
