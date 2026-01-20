#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

int ReadPositiveNumber(string Message) {
    int Number = 0;
    do{
    cout << Message;
    cin >> Number;
    cout << endl;
    }
    while (Number <= 0);
    return Number;
}

int ReverseNumber(int Number) {
    int Remainder = 0, Number2 = 0;
    while (Number > 0) 
    {
        Remainder = Number % 10;
        Number = Number / 10;
        Number2 = Number2 * 10 + Remainder;
    }
    return Number2;
}

int CountDigitToCheck(short DigitToCheck, int Number) {

    int FrecCount = 0, Remainder = 0;

    while (Number > 0)
    {
        Remainder = Number % 10;
        Number = Number / 10;

        if (DigitToCheck == Remainder) {
            FrecCount++;
        }
    }
    return FrecCount;
}
    
void PrintAllDigitsFrequence(int Number)
{
    cout << endl;

    for (int i = 0; i < 10; i++)
    {
        short DigitFrequence = 0;
        DigitFrequence = CountDigitToCheck(i, Number);

        if (DigitFrequence > 0)
        {
            cout << "Digit " << i << " Frequencey is : " << DigitFrequence << " Time(s). \n";
        }
        
    }
    
}

string TackeChars ()
{
    string chars;
    cout << "Enter Three Chars from A To Z : " << endl;
    cin >> chars;
return chars;
}

string ReadText()
{
    string text;
    cout << "Pleas Enter Text : ";
    getline(cin, text);
    return text;
}

string EncryptText(string text, short EncryptionKey)
{
    for (int i = 0; i < text.length(); i++)
    {
       text[i] = char((int) text[i] + EncryptionKey);
    }
    return text;
}

string DecryptText(string text, short EncryptionKey)
{
    for (int i = 0; i < text.length(); i++)
    {
       text[i] = char((int) text[i] - EncryptionKey);
    }
    return text;
}

bool GetPassword(string password)
{
    string word = "";
    int counter = 0;

    for (int i = 65; i < 91; i++)
    {
        for (int j = 65; j < 91; j++)
        {
            for (int k = 65; k < 91; k++)
            {
                counter++;
                word = word + char(i);
                word = word + char(j);
                word = word + char(k);
                if (password == word)
                {                        
                    cout << word << " Get In : " << counter << endl;
                    return true;
                }
                word = "";
            }
        }
    }
    return false;
}

int RandomNumber(int From, int To)
{
    int randNum = rand() % (To - From + 1) + From;
    return randNum;
}
void GenerateWord(){
    for (int i = 1; i <= 4; i++)
    {
        cout << char(RandomNumber(65, 90));
    }
}
void GenerateKey()
{
    for (int i = 1; i <= 4; i++)
    {
        GenerateWord();
        if (i == 1) {cout << "-";}
        else if (i == 2) {cout << "-";}
        else if (i == 3) {cout << "-";}
        else if (i == 4) {cout << endl;}
    }
}
void GenerateKeys(int n) {
    for (int i = 1; i <= n; i++)
    {
        cout << "key " << "[" << i << "] " ;
        GenerateKey();
    }
}

void fillArrayWithRandomNumbers(int arr[100], int& arrLength)
{
    cout << "Enter How Many Elemtys Do You Wont In Array? : ";
    cin >> arrLength;
    for (int i = 0; i < arrLength; i++)
    {
        arr[i] = RandomNumber(1,100);
    }
}
void PrintArray(int arr[100], int arrLength)
{
    for (int i = 0; i < arrLength; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl << "\n";
}

int MaxNumberInArray(int arr[100], int arrLength)
{
    int MaxNumber = 0;
    for (int i = 0; i < arrLength; i++)
    {
        if (arr[i] > MaxNumber)
        {
            MaxNumber = arr[i];
        }
    }
    return MaxNumber;
}
int min(int arr[100], int arrLength)
{
    int min = 99;
    for (int i = 0; i < arrLength; i++)
    {
        if  (arr[i] < min)
        {
            min = arr[i];
        }
    }
    return min;
}

// this is function using to search in arrays!
short FiendNumberInArray(int Number, int arr[100], int arrLength)
{
    for (int i = 0; i < arrLength; i++)
    {
        if (arr[i] == Number) return i;
    }
    return -1;
}
bool IsNumberInArray(int Number, int arr[100], int arrLength)
{
    return FiendNumberInArray(Number, arr, arrLength) != -1;
}
// vedio 36#
void AddArrayElement(int Number, int arr[100], int& arrLength)
{
    arrLength++;
    arr[arrLength -1] = Number;
}

void CopyArray(int arrSource[100], int arrDestination[100], int arrLength)
{
    for (int i = 0; i < arrLength; i++)
    arrDestination[i] = arrSource[i];
}

void CopyArrayUsingAddArrayElement(int arrSource[100], int arrDestination[100], int arrLength, int& arrDestinationLength)
{
    for (int i = 0; i < arrLength; i++)
    {
        AddArrayElement(arrSource[i], arrDestination, arrDestinationLength);
    }
    
}

int main(){
    srand((unsigned)time(NULL));
    
    return 0;
}