#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrencyObject.h"

class clsFindCurrency : protected clsScreen
{
private:
static void _PrintCurrency(clsCurrency Currency)
{
    cout << "\nCurrency Card:\n";
    cout << "_____________________________\n";
    cout << "\nCountry    : " << Currency.GetCountry();
    cout << "\nCode       : " << Currency.GetCurrencyCode();
    cout << "\nName       : " << Currency.GetCurrencyName();
    cout << "\nRate(1$) = : " << Currency.GetRate();
    cout << "\n_____________________________\n";
}

static void _ShowResults(clsCurrency Currency)
{
    if (!Currency.IsEmpty())
    {
        cout << "\nCurrency Found :-)\n";
        _PrintCurrency(Currency);
    }
    else
    {
        cout << "\nCurrency Was not Found :-(\n";
    }
}
public:
static void ShowFindCurrencyScreen()
{
    _DrawScreenHeader("\t  Find Currency Screen");

    cout << "Find By: [1] Country [2] Currency Code (Pres 1 or 2): ";
    short choise = 0;
    cin >> choise;
    if (choise == 1)
    {
        cout << "\nPlease Enter Country Name: ";
        string cur = clsInputValidate::ReadString();
        clsCurrency search = clsCurrency::FindByCountry(cur);
        _PrintCurrency(search);
    }
    else if(choise == 2)
    {
        cout << "\nPlease Enter CurrencyCode: ";
        string cur = clsInputValidate::ReadString();
        clsCurrency search = clsCurrency::FindByCode(cur);
        _PrintCurrency(search);
    }
    else
    {
        cout << "Error >_<";
    }
}
};
