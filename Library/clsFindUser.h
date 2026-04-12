#pragma once
#include "clsScreen.h"
#include "clsUsers.h"
#include "clsInputValidate.h"

class clsFindUser : protected clsScreen
{
private:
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
public:
static void ShowFindUserScreen()
{
    clsScreen::_DrawScreenHeader("\tFind User Screen");
    string username = "";
    cout << "Enter User Name: ";
    username = clsInputValidate::ReadString();
    while (!clsUser::IsUserExist(username))
    {
        cout << "This User Is Not Exist, Enter Another User Name: ";
        username = clsInputValidate::ReadString();
    }
    clsUser user = clsUser::Find(username);
    _PrintUser(user);
}
};
