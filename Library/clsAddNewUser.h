#pragma once
#include "clsScreen.h"
#include "clsUsers.h"
#include "clsInputValidate.h"

class clsAddNewUser : protected clsScreen
{
private:
static void _ReadUserInfo(clsUser& User)
{
    cout << "\nEnter FirstName: ";
    User.SetFirstName(clsInputValidate::ReadString());

    cout << "\nEnter Last Name: ";
    User.SetLastName(clsInputValidate::ReadString());

    cout << "\nEnter Email: ";
    User.SetEmail(clsInputValidate::ReadString());

    cout << "\nEnter Phone: ";
    User.SetPhone(clsInputValidate::ReadString());

    cout << "\nEnter Password: ";
    User.SetPassword(clsInputValidate::ReadString());

    cout << "\nEnter Permissions: ";
    User.SetPermissionsLevel(_ReadPermissionsToSet());
}
static void _PrintUser(clsUser User)
{
    cout << "\nUser Card:";
    cout << "\n___________________________________________________";
    cout << "\nFirstName   : " << User.GetFirstName();
    cout << "\nLastName    : " << User.GetLastName();
    cout << "\nFull Name   : " << User.FullName();
    cout << "\nEmail       : " << User.GetEmail();
    cout << "\nPhone       : " << User.GetPhone();
    cout << "\nUser Name   : " << User.GetUserName();
    cout << "\nPassword    : " << User.GetPassword();
    cout << "\nPermissions : " << User.GetPermissionsLevel();
    cout << "\n___________________________________________________\n";
}
static int _ReadPermissionsToSet()
    {
        int PermissionsLevel = 0;
        char Answer = 'n';

        cout << "\nDo you want to give full access? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            return -1;
        }
        cout << "\nDo you want to give access to : \n ";
        cout << "\nShow Client List? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            PermissionsLevel += clsUser::enPermissions::pListClients;
        }
        cout << "\nAdd New Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            PermissionsLevel += clsUser::enPermissions::pAddNewClient;
        }
        cout << "\nDelete Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            PermissionsLevel += clsUser::enPermissions::pDeleteClient;
        }
        cout << "\nUpdate Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            PermissionsLevel += clsUser::enPermissions::pUpdateClient;
        }
        cout << "\nFind Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            PermissionsLevel += clsUser::enPermissions::pFindClient;
        }
        cout << "\nTransactions? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            PermissionsLevel += clsUser::enPermissions::pTransactions;
        }
        cout << "\nManage Users? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            PermissionsLevel += clsUser::enPermissions::pManageUsers;
        }
        cout << "\nLogin Register? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            PermissionsLevel += clsUser::enPermissions::pLoginRegister;
        }
        return PermissionsLevel;
    }


public:

static void ShowAddNewUserScreen()
    {
        _DrawScreenHeader("\t  Add New User Screen");
        string UserName = "";
        cout << "\nPlease Enter UserName: ";
        UserName = clsInputValidate::ReadString();
        while (clsUser::IsUserExist(UserName))
        {
            cout << "\nUserName Is Already Used, Choose another one: ";
            UserName = clsInputValidate::ReadString();
        }
        clsUser NewUser = clsUser::GetAddNewUserObject(UserName);
        _ReadUserInfo(NewUser);
        clsUser::enSaveResults SaveResult;
        SaveResult = NewUser.Save();
        switch (SaveResult)
        {
        case  clsUser::enSaveResults::svSucceeded:
        {
            cout << "\nUser Addeded Successfully :-)\n";
            _PrintUser(NewUser);
            break;
        }
        case clsUser::enSaveResults::svFaildEmptyObject:
        {
            cout << "\nError User was not saved because it's EmpteResults:y";
            break;
        }
        case clsUser::enSaveResults::svFaildUserExists:
        {
            cout << "\nError User was not saved because UserName is used!\n";
            break;
        }
        }
    }

};
