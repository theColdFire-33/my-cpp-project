#pragma once
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"

class clsUpdateClient : protected clsScreen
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

static void UpdateClient()
{
    if(!checkAccessRights(clsUser::enPermissions::pUpdateClient))
    {
        return;
    }

    string AccountNumber = "";
    string Title = "\t  Update Client Screen";
    _DrawScreenHeader(Title); // from clsScreen

    cout << "\nPleas enter client account number: ";
    AccountNumber = clsInputValidate::ReadString();

    while (!clsBankClient::IsClientExist(AccountNumber))
    {
        cout << "\nPleas enter client account number: ";
        AccountNumber = clsInputValidate::ReadString();
    }
    clsBankClient Client1 = clsBankClient::Find("A101");
    Client1.Print();
    cout << "\n\nUp date client info: \n";
    cout << "_____________________________\n";
    _ReadClientInfo(Client1);
    // update client lesson Now save it in file ... 14:50
    clsBankClient::enSaveResults SaveResult;
    SaveResult = Client1.Save();

    switch (SaveResult)
    {
        case clsBankClient::enSaveResults::svSucceeded :
        {   
            cout << "\nAccount Updated Successfuly. :-)\n";
            Client1.Print();
            break;
        }
        case clsBankClient::enSaveResults::svFailedEmptyObject :
        {
            cout << "\nErorr Account Was Not Saved It's Empty :-(\n";
            break;
        }
    }
}
};
