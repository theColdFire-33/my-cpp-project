#include <iostream>
#include "clsBankClient.h"
#include "clsInputValidate.h"
void ReadClientInfo(clsBankClient &client)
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
void UpdateClient()
{
    string AccountNumber = "";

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
    ReadClientInfo(Client1);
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
void AddNewClient()
{
    string AccountNumber = "";
    cout << "\nPleas Enter Account Number: ";
    AccountNumber = clsInputValidate::ReadString();
    while (clsBankClient::IsClientExist(AccountNumber))
    {
        cout << "\nPleas Enter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();
    }
    clsBankClient NewClient = clsBankClient::GetAddClientObject(AccountNumber);
    ReadClientInfo(NewClient);
    clsBankClient::enSaveResults SaveResult;
    SaveResult = NewClient.Save();
    switch (SaveResult)
    {
    case clsBankClient::enSaveResults::svSucceeded :
        cout << "\nAccount Added Successfully :-)\n";
        NewClient.Print();
        break;
    case clsBankClient::enSaveResults::svFailedEmptyObject :
        cout << "\nError Account Is Not Saved I'ts Empty";
        break;
    case clsBankClient::enSaveResults::svAccountFildExist :
        cout << "\nThis Account Is Used\n";
        break;
    }
}
void DeleteClient()
{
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
            Client.Print();
        }
        else
        {
            cout << "\nError client was not deleted";
        }
    }

}
void PrintClientRecordLine(clsBankClient c)
{
    cout << "| " << setw(15) << left << c.AccountNumber();
    cout << "| " << setw(20) << left << c.FullName();
    cout << "| " << setw(12) << left << c.GetPhone();
    cout << "| " << setw(20) << left << c.GetEmail();
    cout << "| " << setw(10) << left << c.GetPinCode();
    cout << "| " << setw(12) << left << c.GetAccountBalance();
}
void PrintClientBalance(clsBankClient c)
{
    cout << "| " << setw(15) << left << c.AccountNumber();
    cout << "| " << setw(20) << left << c.FullName();
    cout << "| " << setw(12) << left << c.GetAccountBalance();
}
void ShowClientsList()
{
    // the header section
    vector <clsBankClient> vClients = clsBankClient::GetClientsList();
    cout <<"\n\t\t\t\t  Client List (" << vClients.size() << ") Client(s).";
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
            PrintClientRecordLine(client);
            cout << endl;
        }
    cout << "\n_________________________________________________________________________________________________\n\n";
    }
}
void ShowTotalBalances()
{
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
            PrintClientBalance(client);
            cout << endl;
        }
    cout << "\n_________________________________________________________________________________________________\n\n";
        
        int tota = clsBankClient::GetTotalBalances();
        cout << "\t\t\tTotal Balance is: " << clsBankClient::GetTotalBalances() << endl;
        cout << "\t\t\t" <<  clsInputValidate::NumberToText(tota) << endl << endl;
    }
}

int main()
{
    ShowTotalBalances();
    return 0;
}