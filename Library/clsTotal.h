#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsTotal : protected clsScreen
{
private:
static void _PrintClientBalance(clsBankClient c)
{
    cout << "| " << setw(15) << left << c.AccountNumber();
    cout << "| " << setw(20) << left << c.FullName();
    cout << "| " << setw(12) << left << c.GetAccountBalance();
}
public:
static void ShowTotalBalances()
{
    clsScreen::_DrawScreenHeader("\t Total Balance Screen");
    // the header section
    vector <clsBankClient> vClients = clsBankClient::GetClientsList();
    cout <<"\n\t\t\t\t  Client List (" << vClients.size() << ") Client(s).";
    cout << "\n_________________________________________________________________________________________________\n\n";
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(20) << "Client Name";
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
            _PrintClientBalance(client);
            cout << endl;
        }
    cout << "\n_________________________________________________________________________________________________\n\n";
        
        int total = clsBankClient::GetTotalBalances();
        cout << "\t\t\tTotal Balance is: " << clsBankClient::GetTotalBalances() << endl;
        cout << "\t\t\t" <<  clsInputValidate::NumberToText(total) << endl << endl;
    }
}

};
