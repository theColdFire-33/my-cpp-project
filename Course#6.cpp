#include <iostream>
#include <string>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <iomanip>
using namespace std;

int mysum(int a, int b)
{
    int s = 0;
    s = a + b;
    return s;
}
void Test(int n) // Lesson Number 9# *** Short Hand IF ***
{
    (n == 0) ? cout << "It is 0" << endl : ((n <= 0) ? cout << "It is Negative\n" : cout << "It is Positive\n");
}
void Test(int a, int b){
    cout << "hello from test tow >> lesson 16 over load function " << "\n";
}
void PrintNumbers(int a, int b)
{
    if (a >= b)
    {
        cout << a << endl;
        PrintNumbers(a * a, b);
    }
}
int mypower(int num, int pow)
{
    if (pow == 0) {return 1;}
    int p = 1;
    for (int i = 0; i < pow; i++)
    {
        p = p * num;
    }
    return p;
}
void m(){
    static int x = 33;
    cout << x << endl;
    x ++;
}
void ReadNumbers(vector <int> & vNumbers) {

    char yes = 'Y';
    int number;
    do
    {
        cout << "plz enter a number : ";
        cin >> number;
        vNumbers.push_back(number);
        cout << "\n do you want to add more! Y/N ? : ";
        cin >> yes;
    }while (yes == 'y' ||yes == 'Y');
}
void PrintVectors(vector <int> & vNumbers)
{
    for(int &i : vNumbers){
        cout << i << " ";
    }
    cout << endl;
}
int main() {
srand((unsigned)time(NULL));
    //course 6# Lesson 23#
    // integer printf %d
    int page = 1, Total = 20;
    printf("This is page %d From %d \n", page, Total);
    printf("this is a %0*d and \n", 4, page);
    printf("the result of %d + %d = %d \n\n", page, Total, page + Total);

    //course 6# Lesson 24#
    // float printf %.*f
    float PI = 3.14;
    printf("Precision specification of %.*f \n", 2, PI);
    printf("Precision specification of %.2f \n\n", PI);

    //course 6# Lesson 25#
    // String and Char printf :%*c 
    char arrName[] = "Mohamed Abu-Hadhoud";
    char arrSchoolName[] = "Programming adviceis";
    printf("How are you %s ? \n", arrName);
    printf("Welcome to %s ! \n\n", arrSchoolName);
    char f = 'w';
    printf("Hello %*cesam\n\n", 2, f);
    // course Lesson 26# setw manipulator
    // It's Not function It's manipulator in laibary #include <iomanip>
    // It use like this -> setw(10) this mean set 10 spaces .
    cout << "|" << setw(15) << "hello :-)" << setw(10) << "|" << "bla bla \n";
    // add elements to vector
    vector <int> vNumbers;

    ReadNumbers(vNumbers);
    PrintVectors(vNumbers);
    
    return 0;
}