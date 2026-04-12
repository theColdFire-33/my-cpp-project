#pragma once
#include "clsUsers.h"
#include "clsScreen.h"
#include "clsMainScreen.h"
#include "Global.h"
#include "clsDate.h"

class clsLoginScreen : protected clsScreen
{
private:
static bool _Login()
{
    bool LoginFaild = false;
    short FaildLoginCounter = 0;
    string username, password;
    do
    {
        if (LoginFaild)
        {
            FaildLoginCounter ++;
            cout << "\nInvalid Username Or Password\n";
            cout << "\nYou Have " << (3-FaildLoginCounter) << " Trial(s) To Login.\n\n";
        }
        if(FaildLoginCounter == 3)
        {
            cout << "You are locked after 3 faild trails.\n\n";
            return false;
        }
        cout << "Enter Username: ";
        cin >> username;
        cout << "Enter Password: ";
        cin >> password;
        CurrentUser = clsUser::Find(username, password);
        LoginFaild = CurrentUser.IsEmpty();

    } while (LoginFaild);
    CurrentUser.RegisterLogin();
    clsMainScreen::ShowMainMenue();
    return true;
}


public:
static bool ShowLoginScreen()
{
    clsScreen::_DrawScreenHeader("\t      Login Screen");
    return _Login();
}
};
