#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include "clsDate.h"
#include <vector>
#include <fstream>

using namespace std;

class clsBankClient : public clsPerson
{
private:

    enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMood = 3 };
    enMode _Mode;
    string _AccountNumber;
    string _PinCode;
    float _AccountBalance;
    bool _MarkedForDelete = false;

    static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#")
    {
        vector<string> vClientData;
        vClientData = clsString::Split(Line, Seperator);
        
        return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
            vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));
    }
    static clsBankClient _GetEmptyClientObject()
    {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }
    static string _ConvertClientObjectToLine(clsBankClient Client, string seperator = "#//#")
    {
        string stClientRecord = "";
        stClientRecord += Client.GetFirstName() + seperator;
        stClientRecord += Client.GetLastName() + seperator;
        stClientRecord += Client.GetEmail() + seperator;
        stClientRecord += Client.GetPhone() + seperator;
        stClientRecord += Client.AccountNumber() + seperator;
        stClientRecord += Client.GetPinCode() + seperator;
        stClientRecord += to_string(Client._AccountBalance);
        return stClientRecord;
    }
    static void _SaveClientsDateToFile(vector <clsBankClient> vClients)
    {
        fstream myFile;
        myFile.open("Clients.txt", ios::out);//over write mode
        
        string DataLine;
        if (myFile.is_open())
        {
            for(clsBankClient C : vClients)
                if (C.MarkedForDelete() == false)
                    {
                        DataLine = _ConvertClientObjectToLine(C);
                        myFile << DataLine << endl;
                    }
            myFile.close();
        }
    }
    static vector<clsBankClient> _LoadClientsDataFromFile()
    {
        vector<clsBankClient> vClients;

        fstream myFile;
        myFile.open("Clients.txt", ios::in);//read mode

        if (myFile.is_open())
        {
            string line;
            while (getline(myFile, line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(line);
                vClients.push_back(Client);
            }
            myFile.close();
        }
        return vClients;
    }
    void _Update()
    {
        /*
        Here I want to update record :
        1 I need vector to load all date from file to it (because I cann't update to file direct)
        3 I need to find the record by account number
        4 now I will change the old record by new record
        5 here save the new vector to file (delete all things in file and write it again)
        */
        //-------------------------------------------------------------------------------------------
        vector<clsBankClient> _vClient;
        _vClient = _LoadClientsDataFromFile(); 
        for(clsBankClient &C : _vClient)
        {
            if (C.AccountNumber() == AccountNumber())
            {
                C = *this;
                break;
            }
        }
        _SaveClientsDateToFile(_vClient);
    }
    void _AddNew()
    {
        return _AddDataLineToFile(_ConvertClientObjectToLine(*this));
    }
    void _AddDataLineToFile(string stDataLine)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::out | ios::app);
        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }
    string _PrepareTransferLogRecord(double Amount, clsBankClient DestinationClient, string UserName, string Seperator="#//#")
    {
        string TransferLogRecord = "";
        TransferLogRecord += clsDate::GetSystemDateTimeString() + Seperator;
        TransferLogRecord += AccountNumber() + Seperator;
        TransferLogRecord += DestinationClient.AccountNumber() + Seperator;
        TransferLogRecord += to_string(Amount) + Seperator;
        TransferLogRecord += to_string(GetAccountBalance()) + Seperator;
        TransferLogRecord += to_string(DestinationClient.GetAccountBalance()) + Seperator;
        TransferLogRecord += UserName;
        return TransferLogRecord;
    }
    void _RigesterTransferLog(double Amount, clsBankClient DestinationClient, string UserName)
    {
        string DataLine = _PrepareTransferLogRecord(Amount,  DestinationClient,  UserName);
        fstream MyFile;
        MyFile.open("TransferLog.txt", ios::out | ios::app);
        if (MyFile.is_open())
        {
            MyFile << DataLine << endl;
            MyFile.close();
        }
    }

public:
    struct stTrnsferLogRecord
    {
        string DateTime;
        string SourceAccountNumber;
        string DestinationAccountNumber;
        float Amount;
        float srcBalanceAfter;
        float destBalanceAfter;
        string UserName;
    };

    static stTrnsferLogRecord _ConvertTransferLogLineToRecord(string Line, string Seperator = "#//#")
    {
        stTrnsferLogRecord TrnsferLogRecord;
        vector <string> vTrnsferLogRecordLine = clsString::Split(Line, Seperator);
        
        TrnsferLogRecord.DateTime = vTrnsferLogRecordLine[0];
        TrnsferLogRecord.SourceAccountNumber = vTrnsferLogRecordLine[1];
        TrnsferLogRecord.DestinationAccountNumber = vTrnsferLogRecordLine[2];
        TrnsferLogRecord.Amount = stod(vTrnsferLogRecordLine[3]);
        TrnsferLogRecord.srcBalanceAfter = stod(vTrnsferLogRecordLine[4]);
        TrnsferLogRecord.destBalanceAfter = stod(vTrnsferLogRecordLine[5]);
        TrnsferLogRecord.UserName = vTrnsferLogRecordLine[6];
        return TrnsferLogRecord;
    }

    // Consturcter and Inheritens by Pramitars
    clsBankClient(enMode Mode, string FirstName, string LastName,
    string Email, string Phone, string AccountNumber, string PinCode,
    float AccountBalance) :
        clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _AccountBalance = AccountBalance;
    }

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }
    // Get Account Number
    string AccountNumber()
    {
        return _AccountNumber;
    }
    void SetPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }
    string GetPinCode()
    {
        return _PinCode;
    }
    void SetAccountBalance(float AccountBalance)
    {
        _AccountBalance = AccountBalance;
    }
    float GetAccountBalance()
        {
            return _AccountBalance;
        }
    void setMarkedForDelete(bool m)
    {
        _MarkedForDelete = m;
    }
    bool MarkedForDelete()
    {
        return _MarkedForDelete;
    }
    // --------------------[Find Methods]----------------------
    static clsBankClient Find(string AccountNumber)
        {
            fstream MyFile;
            MyFile.open("Clients.txt", ios::in);//read Mode
            if (MyFile.is_open())
            {
                string Line;
                while (getline(MyFile, Line))
                {
                    clsBankClient Client = _ConvertLinetoClientObject(Line);
                    if (Client.AccountNumber() == AccountNumber)
                    {
                        MyFile.close();
                        return Client;
                    }
                }
                MyFile.close();
            }
            return _GetEmptyClientObject();
        }
    static clsBankClient Find(string AccountNumber, string PinCode)
        {


            fstream MyFile;
            MyFile.open("Clients.txt", ios::in);//read Mode

            if (MyFile.is_open())
            {
                string Line;
                while (getline(MyFile, Line))
                {
                    clsBankClient Client = _ConvertLinetoClientObject(Line);
                    if (Client.AccountNumber() == AccountNumber && Client.GetPinCode() == PinCode)
                    {
                        MyFile.close();
                        return Client;
                    }
                
                }

                MyFile.close();

            }
            return _GetEmptyClientObject();
        }
    static bool IsClientExist(string AccountNumer)
{
    clsBankClient Client = clsBankClient::Find(AccountNumer);
    return(!Client.IsEmpty());
}
static clsBankClient GetAddClientObject(string AccountNumber)
{
    return clsBankClient(enMode::AddNewMood, "", "", "", "", AccountNumber, "", 0);
}
bool Delete()
{
    vector<clsBankClient> _vClient;
    _vClient = _LoadClientsDataFromFile();
    for(clsBankClient &C : _vClient)
    {
        if(C.AccountNumber() == AccountNumber())
        {
            C.setMarkedForDelete(true);
            break;
        }
    }
    _SaveClientsDateToFile(_vClient);
    *this = _GetEmptyClientObject();

    return true;
}

static vector <clsBankClient> GetClientsList()
{
    return _LoadClientsDataFromFile();
}

static double GetTotalBalances()
{
    vector<clsBankClient> vClients = clsBankClient::GetClientsList();
    double TotalBalances = 0;
    for(clsBankClient C : vClients)
    {
        TotalBalances += C.GetAccountBalance();
    }
    return TotalBalances;
}

enum enSaveResults {svFailedEmptyObject = 0, svSucceeded = 1, svAccountFildExist = 2};
enSaveResults Save()
{
    switch (_Mode)
        {
        case enMode::EmptyMode :
        {
            return enSaveResults::svFailedEmptyObject;
            break;
        }
        case enMode::UpdateMode :
        {
            _Update();
            break;
        }
        case enMode::AddNewMood :
        {
            if (clsBankClient::IsClientExist(AccountNumber()))
            {
                return enSaveResults::svFailedEmptyObject;
            }
            else
            {
                _AddNew();
                // we need to set the mood to update after add.
                _Mode = enMode::UpdateMode;
                return enSaveResults::svSucceeded;
            }
        }
    }
    return enSaveResults::svSucceeded;
}

void Deposit(double amount)
{
    _AccountBalance += amount;
    Save();
}
bool Withdraw(double amount)
{
    if(amount > _AccountBalance)
    {
        return false;
    }
    else
    {
    _AccountBalance -= amount;
    Save();
    }
    return true;
}
bool Transfer(double Amount, clsBankClient& DistnationClient, string UserName)
{
    if (Amount > _AccountBalance)
    {
        return false;
    }
    else
    {
        Withdraw(Amount);
        DistnationClient.Deposit(Amount);
    }
    _RigesterTransferLog(Amount, DistnationClient, UserName);
    return true;
}



static vector <stTrnsferLogRecord> GetTransfersLogList()
{
    vector <stTrnsferLogRecord> vTransferLogRecord;
    fstream MyFile;
    MyFile.open("TransferLog.txt", ios::in);//read Mode
    if (MyFile.is_open())
    {
        string Line;
        stTrnsferLogRecord TransferRecord;
        while (getline(MyFile, Line))
        {
            TransferRecord = _ConvertTransferLogLineToRecord(Line);
            vTransferLogRecord.push_back(TransferRecord);
        }
    MyFile.close();
    }
return vTransferLogRecord;
}

};
