#pragma once
#include <iostream>
#include <vector>
using namespace std;
class clsString
{
private:
    string _Value;
public:
// --------------------(constructors)-----------------------
    clsString()
    {
        _Value = "";
    }
    clsString(string value)
    {
        _Value = value;
    }
// ----------------------------------------------------------
// property set
void SetValue(string value) { _Value = value; }
// property get
string GetValue() { return _Value; }
// ---------------------------[ Now I Will Put All My Functions Here :-) ]-------------------------------
static void PrintEachWordInString(string S1)
{
    string delim = " "; // delimiter
    cout << "\nYour string wrords are: \n\n";
    short pos = 0;
    string sWord; // define a string variable
    // use find() function to get the position of the delimiters
    while ((pos = S1.find(delim)) != std::string::npos)
        {
        sWord = S1.substr(0, pos); // store the word
            if (sWord != "")
            {
            cout << sWord << endl;
            }
        S1.erase(0, pos + delim.length()); /* erase() until
        positon and move to next word. */
        }
        if (S1 != "")
        {
            cout << S1 << endl; // it print last word of the string.
        }
}
void PrintEachWordInString()
{
    PrintEachWordInString(_Value);
}
static bool isVowelLetter(char ch)
{
    ch = tolower(ch);
    return ((ch == 'a') || (ch == 'u') || (ch == 'e') || (ch == 'i') || (ch == 'o'));
}
static int CountVowelLetterInString(string s1)
{
    int counter = 0;
    for (int i = 0; i < s1[i]; i++)
    {
        if (isVowelLetter(s1[i]))
        {
            counter++;
        }
    }
    return counter;
}
int CountVowelLetterInString()
{
    return CountVowelLetterInString(_Value);
}
static void printAllVowelInString(string s1)
{
    for (int i = 0; i < s1[i]; i++)
    {
        if (isVowelLetter(s1[i]))
        {
            cout << s1[i] << "  ";
        }
    }
}
void printAllVowelInString()
{
    printAllVowelInString(_Value);
}
static short countWordsInString(string s1)
{
    int pos = 0, counter = 0;
    string word, delim = " ";
    while ((pos = s1.find(delim)) != std::string::npos)
    {
        word = s1.substr(0, pos);
        {
            counter ++;
        }
    s1.erase(0, pos + delim.length());
    }
    if (s1 != "")
    {
        return counter + 1;
    }
    return 0;
}
short countWordsInString()
{
    return countWordsInString(_Value);
}
static int CharCountInString(string s1, char charFromUser, bool matchCase = true)
{
    short CharCounter = 0;
    for (int i = 0; i < s1.length(); i++)
    {
        if (matchCase)
        {
            if (s1[i] == charFromUser)
            {
                CharCounter++;
            }
        }
        else
        {
            if (tolower(s1[i]) == charFromUser)
            {
                CharCounter++;
            }
        }
    }
    return CharCounter;
}
int CharCountInString(char charFromUser, bool matchCase = true)
{
    return CharCountInString(_Value, charFromUser, matchCase);
}
static int StringCountCapitalLetter(string s1)
{
    int counter = 0;
    for (int i = 0; i < s1.length(); i++)
    {
        if(isupper(s1[i]))
        counter++;
    }
    return counter;
}
int StringCountCapitalLetter()
{
    return StringCountCapitalLetter(_Value);
}
static int StringCountSmalLetter(string s1)
{
    int counter = 0;
    for (int i = 0; i < s1.length(); i++)
    {
        if(islower(s1[i]))
        counter++;
    }
    return counter;
}
int StringCountSmalLetter()
{
    return StringCountSmalLetter(_Value);
}
static char inverLetterCase(char char1)
{
    return isupper(char1) ? tolower(char1) : toupper(char1);
}
static string inverAllStringLetterCase(string s1)
{
    for (int i = 0; i < s1.length(); i++)
    {
        s1[i] = inverLetterCase(s1[i]);
    }
    return s1;
}
string inverAllStringLetterCase()
{
    return inverAllStringLetterCase(_Value);
}
static string AllStringToLower(string s1)
{
    for (int i = 0; i < s1.length(); i++)
    {
        s1[i] = tolower(s1[i]);
    }
    return s1;
}
string AllStringToLower()
{
    return AllStringToLower(_Value);
}
// string ReadString()
// {
//     string s1;
//     cout << "Please Enter Your String \n";
//     getline(cin, s1);
//     return s1;
// }
static void PintFirestLetter(string s1)
{
    bool isFirestLetter = true;
    cout << " Firest letter of this string :\n";

    for(short i = 0; i < s1.length(); i ++)
    {
        if (s1[i] != ' ' && isFirestLetter)
        {
            cout << s1[i] << "\n";
        }
        isFirestLetter = (s1[i] == ' ' ? true : false);
    }
}
void PintFirestLetter()
{
    PintFirestLetter(_Value);
}
static string FirestLetterToUper(string s1)
{
    bool isFirestLetter = true;
    for(short i = 0; i < s1.length(); i ++)
    {
        if (s1[i] != ' ' && isFirestLetter)
            {
                s1[i] = toupper(s1[i]);
            }
        isFirestLetter = (s1[i] == ' ' ? true : false);
    }    
    return s1;
}
string FirestLetterToUper()
{
    return FirestLetterToUper(_Value);
}
static string FirestLetterToLower(string s1)
{
    bool isFirestLetter = true;
    for(short i = 0; i < s1.length(); i ++)
    {
        if (s1[i] != ' ' && isFirestLetter)
            {
                s1[i] = tolower(s1[i]);
            }
        isFirestLetter = (s1[i] == ' ' ? true : false);
    }    
    return s1;
}
string FirestLetterToLower()
{
    return FirestLetterToLower(_Value);
}
static string AllStringToUpper(string s1)
{
    for (int i = 0; i < s1.length(); i++)
    {
        s1[i] = toupper(s1[i]);
    }
    return s1;
}
string AllStringToUpper()
{
    return AllStringToUpper(_Value);
}
static vector<string> Split(string s1, string delim = " ")
{
    int pos = 0;
    string word;
    vector<string> vWords;

    while ((pos = s1.find(delim)) != std::string::npos)
    {
        word = s1.substr(0, pos);
        {
            vWords.push_back(word);
        }
    s1.erase(0, pos + delim.length());
    }
    if (s1 != "")
    {
        vWords.push_back(s1);
    }
    return vWords;
}
vector<string> Split(string delim = " ")
{
    return Split(_Value, delim);
}
static string trimLeft(string s1)
{
    for (int i = 0; i < s1.length(); i++)
    {
        if ((s1[i]) != ' ')
        {
            return s1.substr(i, s1.length());
        }
    }
    return "";
}
string trimLeft()
{
    return trimLeft(_Value);
}
static string trimRight(string s1)
{
    for (int i = s1.length() - 1; i > 0; i--)
    {
        if ((s1[i]) != ' ')
        {
            return s1.substr(0, i + 1);
        }
    }
    return "";
}
string trimRight()
{
    return trimRight(_Value);
}
static string trim(string s1)
{
    return trimLeft(trimRight(s1));
}
string trim()
{
    return trim(_Value);
}
static string join(vector<string> v, string delim)
{
    string s1 = "";
    for (string &i : v)
    {
        s1 += i + delim;
    }
    return s1.substr(0, s1.length()- delim.length());
}
static string join(string arr[100], int arrLength, string delim)
{
    string s1 = "";
    for (int i = 0; i < arrLength; i++)
    {
        s1 += arr[i] + delim;
    }
    return s1.substr(0, s1.length()-delim.length());
}
static string reverceString(string s1)
{
    string s2;
    vector<string> vs = Split(s1, " ");
    // Declare iterator
    vector<string>::iterator iter = vs.end();
    while (iter != vs.begin())
    {
        --iter;
        s2 += *iter + " ";
    }
    return s2 = s2.substr(0, s2.length() - 1); // remove last space *****
}
string reverceString()
{
    return reverceString(_Value);
}
static string ReplaceWordInStringUseReplaceFunction(string s1, string oldWord, string newWord)
{
    short pos = s1.find(oldWord); // [1] get the old word in string
    while (pos != std::string::npos) // [2] Loop in string and replace every old word by new word
    {
        s1 = s1.replace(pos, oldWord.length(), newWord);
        pos = s1.find(oldWord); // find next again
    }
    return s1;
}
string ReplaceWordInStringUseReplaceFunction(string oldWord, string newWord)
{
    return ReplaceWordInStringUseReplaceFunction(_Value, oldWord, newWord);
}
static string ReplaceWordInStringMyFunctin(string s1, string oldWord, string newWord, bool matchCase = true)
{
    vector<string> vString = Split(s1, " ");

    for (string &i : vString)
    {
        if (matchCase)
        {
            if (i == oldWord)
            {
                i = newWord;
            }
        }
        else
        {
            if (AllStringToLower(i) == AllStringToLower(oldWord))
            {
                i = newWord;
            }
        }
    }
    return join(vString, " ");
}
string ReplaceWordInStringMyFunctin(string oldWord, string newWord, bool matchCase = true)
{
    return ReplaceWordInStringMyFunctin(_Value, oldWord, newWord, matchCase);
}
static string removeAllPunctuationsFromString(string s1)
{
    string s2 = "";
    for (int i = 0; i < s1.length(); i++)
    {
        if (!ispunct(s1[i]))
        {
            s2 += s1[i];
        }
    }
    return s2;
}
string removeAllPunctuationsFromString()
{
    return removeAllPunctuationsFromString(_Value);
}

};

