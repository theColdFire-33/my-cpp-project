#pragma once
#include "clsDate.h"
#include "Global.h"
#include <iostream>


using namespace std;

class clsScreen
{
private:
static void _ShowUserLogedIn()
{
    cout << "\t\t\t\t\tUser: " << CurrentUser.GetUserName() << endl;
}
protected :
    static void _DrawScreenHeader(string Title,string SubTitle ="")
    {
        cout << "\t\t\t\t\t______________________________________";
        cout << "\n\n\t\t\t\t\t  " << Title;
        if (SubTitle != "")
        {
            cout << "\n\t\t\t\t\t  " << SubTitle;
        }
        cout << "\n\t\t\t\t\t______________________________________\n\n";
        cout << "\t\t\t\t\tTo Days Is: " << clsDate::getCurrentDate() << endl;
        _ShowUserLogedIn();
    }
    static bool checkAccessRights(clsUser::enPermissions permi)
    {
        if (!CurrentUser.CheckAccessPermission(permi))
        {
            cout << "\t\t\t\t_______________________________________________\n\n";
            cout << "\t\t\t\t\t   Access Denied! Contact Your Admin\n";
            cout << "\t\t\t\t_______________________________________________\n";
            return false;
        }
        else
            return true;
    }

};
