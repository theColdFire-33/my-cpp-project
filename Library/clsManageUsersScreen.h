#pragma once
#include "clsUsers.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUsersListScreen.h"
#include "clsAddNewUser.h"
#include "clsDeleteUser.h"
#include "clsUpdateUser.h"
#include "clsFindUser.h"
using namespace std;

class clsMangerUsersScreen : protected clsScreen
{
private:
enum enManageUsersMenueOptions { ListUsers=1, AddNewUser=2, DeleteUser=3, UpdateUser=4, FindUser=5, MainMenue=6 };
static void _GoBackToManageUsersScreen()
{
    cout << "\n\nPress any key to go back to Manage Users Menue...";
    cin.ignore();
    cin.get();
    ShowManageUserScreen();
}
static void _ShowUsersList()
{
    // cout << "List Users Will Be Here\n";
    clsUsersListScreen::ShowUsersListScreen();
}
static void _ShowAddNewUserScreen()
{
    // cout << "Add user will be here\n";
    clsAddNewUser::ShowAddNewUserScreen();
}
static void _ShowDeleteUserScreen()
{
    // cout << "Delete user screen will be here\n";
    clsDeleteUser::DeleteUser();
}
static void _ShowUpdateUserScreen()
{
    // cout << "Update user will be here\n";
    clsUpdateUser::ShowUpdateUserScreen();
}
static void _ShowFindUserScreen()
{
    // cout << "show find screen will be here\n";
    clsFindUser::ShowFindUserScreen();
}
static short _ReadManageUsersMenueOption()
{
    cout << setw(37) << left << "" << "choose what do you want to do from 1 to 6: ";
    short choice = clsInputValidate::ReadShortNumberBetween(1, 6);
    return choice;
}
static void _PerformManageUsersMenueOption(enManageUsersMenueOptions UserOption)
{
    switch (UserOption)
    {
    case enManageUsersMenueOptions::ListUsers :
    {
        system("clear");
        _ShowUsersList();
        _GoBackToManageUsersScreen();
        break;
    }
    case enManageUsersMenueOptions::AddNewUser :
    {
        system("clear");
        _ShowAddNewUserScreen();
        _GoBackToManageUsersScreen();
        break;
    }
    case enManageUsersMenueOptions::DeleteUser :
    {
        system("clear");
        _ShowDeleteUserScreen();
        _GoBackToManageUsersScreen();
        break;
    }
    case enManageUsersMenueOptions::UpdateUser :
    {
        system("clear");
        _ShowUpdateUserScreen();
        _GoBackToManageUsersScreen();
        break;
    }
    case enManageUsersMenueOptions::FindUser :
    {
        system("clear");
        _ShowFindUserScreen();
        _GoBackToManageUsersScreen();
        break;
    }
    case enManageUsersMenueOptions::MainMenue :
    {
        
    }
    
    }
}

public:
static void ShowManageUserScreen()
{
    if(!checkAccessRights(clsUser::enPermissions::pManageUsers))
    {
        return;
    }

    system("clear");
    _DrawScreenHeader("\t  Manage Users Menue");
    cout << setw(37) << left << "" << "========================================\n";
    cout << setw(37) << left << "" << "\t\t   Manage Users Menue\n";
    cout << setw(37) << left << "" << "========================================\n";
    cout << setw(37) << left << "" << "\t[1] Users List\n";
    cout << setw(37) << left << "" << "\t[2] Add New User\n";
    cout << setw(37) << left << "" << "\t[3] Delete User\n";
    cout << setw(37) << left << "" << "\t[4] Update User\n";
    cout << setw(37) << left << "" << "\t[5] Find User\n";
    cout << setw(37) << left << "" << "\t[6] Main Menue\n";
    cout << setw(37) << left << "" << "========================================\n";
    _PerformManageUsersMenueOption((enManageUsersMenueOptions)_ReadManageUsersMenueOption());
}
};
