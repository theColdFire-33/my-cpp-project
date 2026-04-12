#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "clsDate.h"
#include "clsPerson.h"
#include "clsString.h"
#include "clsUtil.h"

using namespace std;

class clsUser : public clsPerson
{
private:
enum enMode { EmptyMode=0, UpdateMode=1, AddNewMod=5 };
enMode _Mode;
string _UserName;
string _Password;
int _PermissionsLevel;
bool _MarkedForDelete = false;

//=======================================[ Here all private functions ]=================================================

static clsUser _ConvertLineToObject(string Line, string Seperator = "#//#")
{
    vector <string> vUsers;
    vUsers = clsString::Split(Line, Seperator);

    return clsUser(enMode::UpdateMode, vUsers[0], vUsers[1], vUsers[2],
            vUsers[3], vUsers[4], clsUtil::DecryptText(vUsers[5]), stod(vUsers[6]));
}
static string _ConvertObjectToLine(clsUser userObject, string seprator = "#//#")
{
    string userRecord;
    userRecord += userObject.GetFirstName() + seprator;
    userRecord += userObject.GetLastName() + seprator;
    userRecord += userObject.GetEmail() + seprator;
    userRecord += userObject.GetPhone() + seprator;
    userRecord += userObject.GetUserName() + seprator;
    userRecord += clsUtil::EncryptText(userObject.GetPassword()) + seprator;
    userRecord += to_string(userObject.GetPermissionsLevel());
    return userRecord;
}
static vector<clsUser> _LoadDateFromFileToVector()
{
    vector <clsUser> vUsers;
    fstream myUsersFile;
    myUsersFile.open("Users.txt", ios::in); // read mode
    if (myUsersFile.is_open())
    {
        string Line = "";
        while (getline(myUsersFile, Line))
        {
            clsUser user = _ConvertLineToObject(Line);
            vUsers.push_back(user);
        }
        myUsersFile.close();
    }
    return vUsers;
}
static clsUser _GetEmptyUsertObject()
{
    return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
}
static void _SaveDataToFile(vector<clsUser> vUsers)
{
    string DataLine = "";
    fstream myFile;
    myFile.open("Users.txt", ios::out); // overwrite mode
    if (myFile.is_open())
    {
        for(clsUser &U : vUsers)
        {
            if (U.GetMarkedForDelete() == false)
            {
                DataLine = _ConvertObjectToLine(U);
                myFile << DataLine << endl;
            }
        }
        myFile.close();
    }
}
void _Update()
    {
        vector <clsUser> _vUsers;
        _vUsers = _LoadDateFromFileToVector();
        for (clsUser& U : _vUsers)
        {
            if (U.GetUserName() == GetUserName())
            {
                U = *this;
                break;
            }
        }
        _SaveDataToFile(_vUsers);
    }
void _AddDataLineToFile(string  stDataLine)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::out | ios::app);
        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }
void _AddNew()
    {
        _AddDataLineToFile(_ConvertObjectToLine(*this));
    }
string _PrepareLoginRecord(string seperator = "#//#")
{
    string LoginRecord = "";
    LoginRecord += clsDate::GetSystemDateTimeString() + seperator;
    LoginRecord += GetUserName() + seperator;
    LoginRecord += GetPassword() + seperator;
    LoginRecord += to_string(_PermissionsLevel);
    return LoginRecord;
}

public:
// Constructer
clsUser(enMode Mode, string FirstName, string LastName, string Email, string Phone,
        string userName, string password, int permissionsLevel) : clsPerson(FirstName, LastName, Email, Phone)
{
    _Mode = Mode;
    _UserName = userName;
    _Password = password;
    _PermissionsLevel = permissionsLevel;
}
// Set
void SetUserName(string username) { _UserName = username; }
void SetPassword(string pass) { _Password = pass; }
void SetPermissionsLevel(int permissionsLevel) { _PermissionsLevel = permissionsLevel; }
void SetMarkedForDelete(bool m) { _MarkedForDelete = m; }
// Get
string GetUserName() { return _UserName; }
string GetPassword() { return _Password; }
int GetPermissionsLevel() { return _PermissionsLevel; }
bool GetMarkedForDelete() { return _MarkedForDelete; }
//===========================================================================================================
enum enPermissions {
    eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
    pUpdateClient = 8, pFindClient = 16, pTransactions = 32, pManageUsers = 64, pLoginRegister = 128
};

bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }
static clsUser Find(string UserName)
{
    fstream MyFile;
    MyFile.open("Users.txt", ios::in);//read Mode

    if (MyFile.is_open())
    {
        string Line;
        while (getline(MyFile, Line))
        {
            clsUser User = _ConvertLineToObject(Line);
            if (User.GetUserName() == UserName)
            {
                return User;
            }
        }
    }
    MyFile.close();
    return _GetEmptyUsertObject();
}
static clsUser Find(string UserName, string Password)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::in);//read Mode
        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLineToObject(Line);
                if (User.GetUserName() == UserName && User.GetPassword() == Password)
                {
                    MyFile.close();
                    return User;
                }
            }
            MyFile.close();
        }
        return _GetEmptyUsertObject();
    }
enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildUserExists = 2 };
enSaveResults Save()
    {
        switch (_Mode)
        {
            case enMode::EmptyMode:
            {
                if (IsEmpty())
                {
                    return enSaveResults::svFaildEmptyObject;
                }
            }
            case enMode::UpdateMode:
            {
                _Update();
                return enSaveResults::svSucceeded;
                break;
            }
            case enMode::AddNewMod:
            {
                //This will add new record to file or database
                if (clsUser::IsUserExist(_UserName))
                {
                    return enSaveResults::svFaildUserExists;
                }
                else
                {
                    _AddNew();
                    //We need to set the mode to update after add new
                    _Mode = enMode::UpdateMode;
                    return enSaveResults::svSucceeded;
                }
                break;
            }
        }
        return enSaveResults::svSucceeded;
    }
static bool IsUserExist(string UserName)
    {
        clsUser User = clsUser::Find(UserName);
        return (!User.IsEmpty());
    }
bool Delete()
    {
        vector <clsUser> _vUsers;
        _vUsers = _LoadDateFromFileToVector();

        for (clsUser & U : _vUsers)
        {
            if (U.GetUserName() == GetUserName())
            {
                U.SetMarkedForDelete(true);
                break;
            }
        }
        _SaveDataToFile(_vUsers);
        *this = _GetEmptyUsertObject();
        return true;
    }
static clsUser GetAddNewUserObject(string UserName)
    {
        return clsUser(enMode::AddNewMod, "", "", "", "", UserName, "", 0);
    }
static vector <clsUser> GetUsersList()
    {
        return _LoadDateFromFileToVector();
    }
bool CheckAccessPermission(enPermissions perm)
{
    if(this->_PermissionsLevel == enPermissions::eAll)
    return true;
    if((perm & this->_PermissionsLevel) == perm)
    return true;
    else
    return false;
}
void RegisterLogin()
{
    string stDataLine = _PrepareLoginRecord();
    fstream loginfile;
    loginfile.open("LoginRegister.txt", ios::out | ios::app);
    if (loginfile.is_open())
    {
        loginfile << stDataLine << endl;
        loginfile.close();
    }
    
}

struct stLoginRegisterRecord
{
    string DateTime;
    string UserName;
    string Password;
    int PermissionLevel;
};

static stLoginRegisterRecord _ConvertLoginLineToStructRecord(string line, string sep="#//#")
{
    stLoginRegisterRecord LoginReg;

    vector <string> DatelineLogin = clsString::Split(line, sep);
    LoginReg.DateTime = DatelineLogin[0];
    LoginReg.UserName = DatelineLogin[1];
    LoginReg.Password = DatelineLogin[2];
    LoginReg.PermissionLevel = stoi(DatelineLogin[3]);

    return LoginReg;
}
static vector<stLoginRegisterRecord> GetLoginRegisterList()
{
    vector <stLoginRegisterRecord> vLoginRegiserRecord;
    fstream myFily;
    myFily.open("LoginRegister.txt", ios::in); // read mode
    if (myFily.is_open())
    {
        string Line;
        stLoginRegisterRecord LoginRecord;

        while (getline(myFily, Line))
        {
            LoginRecord = _ConvertLoginLineToStructRecord(Line);
            vLoginRegiserRecord.push_back(LoginRecord);
        }
        myFily.close();
    }
    return vLoginRegiserRecord;
}

};
