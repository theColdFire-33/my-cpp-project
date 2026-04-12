#pragma once
#include <iostream>
#include <iomanip>
#include "clsBankClient.h"
#include "clsScreen.h"
// using namespace std;

class clsClientsListScreen : protected clsScreen
{
private:

static void _PrintClientRecordLine(clsBankClient c)
{
    cout << "| " << setw(15) << left << c.AccountNumber();
    cout << "| " << setw(20) << left << c.FullName();
    cout << "| " << setw(12) << left << c.GetPhone();
    cout << "| " << setw(20) << left << c.GetEmail();
    cout << "| " << setw(10) << left << c.GetPinCode();
    cout << "| " << setw(12) << left << c.GetAccountBalance();
}

public:

static void ShowClientsList()
{
    if(!checkAccessRights(clsUser::enPermissions::pListClients))
    {
        return;
    }

    vector <clsBankClient> vClients = clsBankClient::GetClientsList();

    string Title = "Client List Screen";
    string SubTitle = "(" + to_string(vClients.size()) + ") Client(s)."; // from clsScreen

    _DrawScreenHeader(Title, SubTitle); // from clsScreen

    cout << "\n_________________________________________________________________________________________________\n\n";
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(20) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(20) << "Email";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n_________________________________________________________________________________________________\n\n";
    // now the body section
    if (vClients.size() == 0)
    {
        cout << "\t\t\t\tNo Client Available In The System!\n";
    cout << "\n_________________________________________________________________________________________________\n\n";
    }
    else
    {
        for(clsBankClient client : vClients)
        {
            _PrintClientRecordLine(client);
            cout << endl;
        }
    cout << "\n_________________________________________________________________________________________________\n\n";
    }
}
};
