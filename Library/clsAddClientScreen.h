#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsAddClientScreen : protected clsScreen
{
private:

static void _ReadClientInfo(clsBankClient &client)
{
    cout << "\nEnter First Name: ";
    client.SetFirstName(clsInputValidate::ReadString());
    cout << "\nEnter Last Name: ";
    client.SetLastName(clsInputValidate::ReadString());
    cout << "\nEnter Email: ";
    client.SetEmail(clsInputValidate::ReadString());
    cout << "\nEnter Phone: ";
    client.SetPhone(clsInputValidate::ReadString());
    cout << "\nEnter Password: ";
    client.SetPinCode(clsInputValidate::ReadString());
    cout << "\nEnter Account Balance: ";
    client.SetAccountBalance(clsInputValidate::ReadFloat());
}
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
static void AddNewClient()
{
    if(!checkAccessRights(clsUser::enPermissions::pAddNewClient))
    {
        return;
    }

    string Title = "\t  Add Client Screen";
    _DrawScreenHeader(Title); // from clsScreen

    string AccountNumber = "";
    cout << "\nPleas Enter Account Number: ";
    AccountNumber = clsInputValidate::ReadString();
    while (clsBankClient::IsClientExist(AccountNumber))
    {
        cout << "\nPleas Enter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();
    }
    clsBankClient NewClient = clsBankClient::GetAddClientObject(AccountNumber);
    _ReadClientInfo(NewClient);
    clsBankClient::enSaveResults SaveResult;
    SaveResult = NewClient.Save();
    switch (SaveResult)
    {
    case clsBankClient::enSaveResults::svSucceeded :
        cout << "\nAccount Added Successfully :-)\n";
        _Print(NewClient);
        break;
    case clsBankClient::enSaveResults::svFailedEmptyObject :
        cout << "\nError Account Is Not Saved I'ts Empty";
        break;
    case clsBankClient::enSaveResults::svAccountFildExist :
        cout << "\nThis Account Is Used\n";
        break;
    }
}
};
