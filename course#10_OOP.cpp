#pragma once
#include <iostream>
#include "clsString.h"
#include "clsDate.h"
#include "Utility.h"
using namespace std;

int main()
{
    clsUtil::Srand();
    cout << clsUtil::RandomNumber(10, 400) << endl;
    // -----------------------------------------------------------------------------------------
    cout << "\n";
    return 0;
}