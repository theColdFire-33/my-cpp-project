#include <iostream>
using namespace std;
int AskUser(string msg)
{
    int num;
    cout << msg;
    cin >> num;
    return num;
}
int RandomNumber(int From, int To)
{
    int randNum = rand() % (To - From + 1) + From;
    return randNum;
}

int main()
{
srand((unsigned)time(NULL));

    int DigitsOfQu = AskUser("Answer for .... QU : ");
    int MathQuLevel = AskUser("Math QU Level (1) Easy, (2)Medium (3)Hard, (4)Mix : ");
    int Operation = AskUser("Operator (1)+, (2)- (3)*, (4)/, (5)Mix : ");
    for (int i = 1; i <= DigitsOfQu; i++)
    {
        if (MathQuLevel == 1)
        {
            int Num1 = RandomNumber(1,10), Num2 = RandomNumber(1,10), sum = Num1 + Num2, userAnswer;
            cout << "What is Answer \n" << Num1 << " + " << Num2 << " = " << " : ";
            cin >> userAnswer;
            if(userAnswer == sum) 
            {cout << "Good the answer is : " << sum << endl;}
            else {cout << "No the answer is : " << sum << endl;}
        }
        else if (MathQuLevel == 2)
        {
            int Num1 = RandomNumber(40,100), Num2 = RandomNumber(40,100), sum = Num1 + Num2, userAnswer;
            cout << "What is Answer \n" << Num1 << " + " << Num2 << " = " << " : ";
            cin >> userAnswer;
            if(userAnswer == sum) 
            {cout << "Good the answer is : " << sum << endl;}
            else {cout << "No the answer is : " << sum << endl;}
        }
        else if (MathQuLevel == 3)
        {
            int Num1 = RandomNumber(1000,100000), Num2 = RandomNumber(1000,100000), sum = Num1 + Num2, userAnswer;
            cout << "What is Answer \n" << Num1 << " + " << Num2 << " = " << " : ";
            cin >> userAnswer;
            if(userAnswer == sum) 
            {cout << "Good the answer is : " << sum << endl;}
            else {cout << "No the answer is : " << sum << endl;}
        }
        else if (MathQuLevel == 4)
        {
            cout << "mix ";
        }
    }
    

    cout << endl;
    return 0;
}