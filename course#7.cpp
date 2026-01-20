#include <iostream>
#include <string>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <iomanip>
#include <fstream>
using namespace std;

int RandomNumber(int From, int To)
{
    int randNum = rand() % (To - From + 1) + From;
    return randNum;
}
int readNumber(string msg)
{
    int number;
    cout << msg << " : ";
    cin >> number;
    return number;
}
void PrintVector(vector<string>vec)
{
    for(string &i : vec){
            cout << i << endl;
        }
}
void PrintFileContentFromVector(string fileName)
{
    fstream myfile; // انشاء متغير للتعامل مع الملفات
    myfile.open(fileName, ios::in); // فتح الملف
    if (myfile.is_open()) // التحقق ان الملف مفتوح
    {
        vector<string> myVector; // تعريف فكتور
        string line; // تعريف سطر

        while (getline(myfile, line)) // طالما يمكن الحصول على سطر في الملف كرر العملية الاتية
        {
            myVector.push_back(line); // ضع السطر الذي حصلت عليه داخل الفكتور
        }
        myfile.close(); // اغلق الملف
        PrintVector(myVector); // اطبع عناصر الفكتور كاملة
    }
}
void SaveVectorToFile(string FileName, vector <string>vFileContent) 
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);
    if (MyFile.is_open())
    {
        for (string &Line : vFileContent)
        {
            if (Line != "")
            {
                MyFile << Line << endl;
            }
        }
        MyFile.close();
    }
}
void loadDataFromFileToVector(string fileName, vector<string>& Vec) 
{
    fstream myfile;
    myfile.open(fileName, ios::in); // Read Mode;
    if(myfile.is_open())
    {
        string line;
        while (getline(myfile, line)) // طالما يوجد سطر في الملف كرر الاتي
        {
            Vec.push_back(line); // خذ السطر وضعه كعنصر داخل الفكتور
        }
        myfile.close(); // اغلق الملف
    }
};
void DeleteRecordFromFile(string fileName, string Record)
{
    vector <string> vec;
    loadDataFromFileToVector(fileName, vec);
    fstream myfile;
    myfile.open(fileName, ios::out); // remove all thing and add
    if(myfile.is_open())
    {
        for(string &line : vec)
        {
            if (line == Record)
            {
                line = "";
            }
        }
    }
    SaveVectorToFile(fileName, vec);
}
void fillMatrixWithRandNumbers(int arr[3][3], int rows, int cols)
{
    for(int i = 0; i < rows; i++)
    {
        for(int j = 0; j < cols; j++)
        {
            arr[i][j] = RandomNumber(1, 10);
        }
    }
}
void PrintMatrix(int arr[3][3], int rows, int cols){
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << setw(3) << arr[i][j] << "  ";
            // printf("%0*d ", 2, arr[i][j]);
        }
    cout << endl;    
    }
    
}
int SumOfCols(int arr[100][100], int NumberOfrows, int cols)
{
        int sum = 0;
        for (int j = 0; j < cols; j++)
        {
            sum += arr[NumberOfrows][j];
        }
        return sum;
}
void PrintSumRowsInMatrix(int arr[100][100], int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        cout << "Row " << i + 1 << " = " << SumOfCols(arr,i,cols) << endl;
    }
}
void fillArrayWithMatrix(int matrix[100][100], int ar[100], int rows, int cols)
{
    for(int i = 0; i < rows; i++)
    {
        ar[i] = SumOfCols(matrix,i,cols);
    }
}
void printArr(int arr[100], int arrLength)
{
    for(int i = 0; i < arrLength; i++)
    {
        cout << arr[i] << "  ";
    }
}
void fillMatrixFrom1To9(int matrix[3][3], int rows, int cols)
{
    short counter = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            counter++;
            matrix[i][j] = counter;
        }
    }
}
void colRows(int mat1[3][3], int mat2[3][3], int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            mat2[i][j] = mat1[j][i];
        }
    }
}
int sumOfArray(int mat[3][3], int rows, int cols)
{
    int sum = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            sum += mat[i][j];
        }
    }
    return sum;
}
bool tibicalOrNpt(int mat1[3][3], int mat2[3][3], int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (mat1[i][j] != mat2[i][j])
            {
                return false;
            }
        }
    }
    return true;
}
bool isIdintity(int matr[3][3], int rows, int cols)
{
    int firestDiagonalElement = matr[0][0];
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (i == j && matr[i][j] != firestDiagonalElement)
            {
                return false;
            }
            else if (i != j && matr[i][j] != 0)
            {
                return false;
            }
        }
    }
    return true;
}
short countNumberInMatrix(int ma[3][3], int rows, int cols, int number)
{
    short counter = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (ma[i][j] == number)
            {
                counter++;
            }
        }
    }
    return counter;
}
bool IsSparseMatrix(int matr[3][3], int rows, int cols)
{
    short Matrix_size = rows * cols;
    return ( countNumberInMatrix(matr, 3, 3, 0) >= ceil((float) Matrix_size / 2) );
}
bool IsNumberInMatrix(int matr[3][3], int rows, int cols, int Number)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (matr[i][j] == Number)
            {
                return true;
            }
        }
    }
    return false;
}
void minNumberInMatrices(int matr[3][3], int rows, int cols)
{
    int min;
    min = matr[0][0];
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (min >= matr[i][j])
            {
                min = matr[i][j];
            }
        }
    }
    cout << min << "  ";
}
void maxNumberInMatrices(int matr[3][3], int rows, int cols)
{
    int max;
    max = matr[0][0];
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (max <= matr[i][j])
            {
                max = matr[i][j];
            }
        }
    }
    cout << max << "  ";
}
bool isPalindromeMatrix(int matr[3][3], int rows = 3, int cols = 3)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols /2; j++)
        {
            if (matr[i][j] != matr[i][cols - 1 - j])
            {
                return false;
            }
        }
    }
    return true;
}
void FibonacheUsingLoop(int number)
{
    int febNumber = 0,
    prev2 = 0,
    prev1 = 1;
    cout << 1 << " ";
    for (int i = 2; i <= number; i++)
    {
        febNumber = prev1 + prev2;
        cout << febNumber << " ";
        prev2 = prev1;
        prev1 = febNumber;
    }
}
void FibonacheUsingRecurssion(int number, int prev1 = 0, int prev2 = 1)
{
    int febNumber = 0;

    if (number > 0)
    {
        febNumber = prev2 + prev1;
        prev2 = prev1;
        prev1 = febNumber;
        cout << febNumber << " ";
        FibonacheUsingRecurssion(number - 1, prev1, prev2);
    }
    
}
string ReadString()
{
    string s1;
    cout << "Please Enter Your String \n";
    getline(cin, s1);
    return s1;
}
void PintFirestLetter(string s1)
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
string FirestLetterToUper(string s1)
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
string FirestLetterToLower(string s1)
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
string AllStringToUpper(string s1)
{
    for (int i = 0; i < s1.length(); i++)
    {
        s1[i] = toupper(s1[i]);
    }
    return s1;
}
char readChar()
{
    string s1 = "Please enter char : \n";
    char char1;
    cout << FirestLetterToUper(s1);
    cin >> char1;
    return char1;
}
char inverLetterCase(char char1)
{
    return isupper(char1) ? tolower(char1) : toupper(char1);
}
string inverAllStringLetterCase(string s1)
{
    for (int i = 0; i < s1.length(); i++)
    {
        s1[i] = inverLetterCase(s1[i]);
    }
    return s1;
}
int StringCountSmalLetter(string s1)
{
    int counter = 0;
    for (int i = 0; i < s1.length(); i++)
    {
        if(islower(s1[i]))
        counter++;
    }
    return counter;
}
int StringCountCapitalLetter(string s1)
{
    int counter = 0;
    for (int i = 0; i < s1.length(); i++)
    {
        if(isupper(s1[i]))
        counter++;
    }
    return counter;
}
int CharCountInString(string s1, char charFromUser, bool matchCase = true)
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
bool isVowelLetter(char ch)
{
    ch = tolower(ch);
    return ((ch == 'a') || (ch == 'u') || (ch == 'e') || (ch == 'i') || (ch == 'o'));
}
int CountVowelLetterInString(string s1)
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
void printAllVowelInString(string s1)
{
    for (int i = 0; i < s1[i]; i++)
    {
        if (isVowelLetter(s1[i]))
        {
            cout << s1[i] << "  ";
        }
    }
}
void PrintEachWordInString(string S1)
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
int countWordsInString(string s1)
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
vector<string> splitStringAddStringInVector(string s1, string delim = " ")
{
    int pos = 0;
    string word;
    vector <string> vWords;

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
string trimLeft(string s1)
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
//-----------------------------------------------------------------------------------------------------
string trimRight(string s1)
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
string trim(string s1)
{
    return trimLeft(trimRight(s1));
}
string join(vector<string> v, string delim)
{
    string s1 = "";
    for (string &i : v)
    {
        s1 += i + delim;
    }
    return s1.substr(0, s1.length()- delim.length());
}
string join(string arr[100], int arrLength, string delim)
{
    string s1 = "";
    for (int i = 0; i < arrLength; i++)
    {
        s1 += arr[i] + delim;
    }
    return s1.substr(0, s1.length()-delim.length());
}
// ***** اسئلة مقابلات
string reverceString(string s1)
{
    string s2;
    vector<string> vs = splitStringAddStringInVector(s1, " ");
    // Declare iterator
    vector<string>::iterator iter = vs.end();
    while (iter != vs.begin())
    {
        --iter;
        s2 += *iter + " ";
    }
    return s2 = s2.substr(0, s2.length() - 1); // remove last space *****
}
string ReplaceWordInStringUseReplaceFunction(string s1, string oldWord, string newWord)
{
    short pos = s1.find(oldWord); // [1] get the old word in string
    while (pos != std::string::npos) // [2] Loop in string and replace every old word by new word
    {
        s1 = s1.replace(pos, oldWord.length(), newWord);
        pos = s1.find(oldWord); // find next again
    }
    return s1;
}
string ReplaceWordInStringMyFunctin(string s1, string oldWord, string newWord, bool matchCase = true)
{
    vector<string> vString = splitStringAddStringInVector(s1, " ");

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
string removeAllPunctuationsFromString(string s1)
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
// from now on #45 to #51 will build a project with them *******
struct st_ClientBankData
{
    string AccountNumber;
    string pinCode;
    string ClientName;
    string phone;
    double AccountBalance;
    bool markForDelete = false;
};
st_ClientBankData ReadNewClient()
{
    st_ClientBankData client;

    cout << "Enter Account Number : ";
    getline(cin >> ws, client.AccountNumber);

    cout << "Enter pin code : ";
    getline(cin, client.pinCode);
    
    cout << "Enter Name : ";
    getline(cin, client.ClientName);

    cout << "Enter Phone : ";
    getline(cin, client.phone);

    cout << "Enter Account Balance : ";
    cin >> client.AccountBalance;

    return client;
}
string convertRecordToLine(st_ClientBankData client, string seperator = "#//#")
{
    string clientRecord = "";

    clientRecord += client.AccountNumber + seperator;
    clientRecord += client.pinCode + seperator;
    clientRecord += client.ClientName + seperator;
    clientRecord += client.phone + seperator;
    clientRecord += to_string(client.AccountBalance);
    return clientRecord;
}
st_ClientBankData convertLineToRecord(string stLine, string seperator = "#//#")
{
    st_ClientBankData c; // تعريف متغير من نوع ستركت
    vector<string>Vstring = splitStringAddStringInVector(stLine, seperator); // نقسم النص لكلمات وندخلها داخل فكتور
    // هنا بعد تحويل النص لمصفوفة ناخذ كل عنصر من المصفوفة وندخله داخل المتغير المناسب له
    c.AccountNumber = Vstring[0];
    c.pinCode = Vstring[1];
    c.ClientName = Vstring[2];
    c.phone = Vstring[3];
    c.AccountBalance = stod(Vstring[4]);
    
    return c; // نرجع القيم لملء متغيرات الستركتر كامل
}
void addLineToFile(string fileName, string sLine)// lesson #46
{
    fstream myFile;
    myFile.open(fileName, ios::out | ios::app);
    if (myFile.is_open())
    {
        myFile << sLine << endl;
        myFile.close();
    }
}
void AddNewClient()
{
    st_ClientBankData client;
    client = ReadNewClient();
    addLineToFile("myfile.text", convertRecordToLine(client));
} // lesson #47
void AddClients()
{
    char x = 'y';
    do
    {
        system("clear");
        cout << "Pleas Enter New Client :\n\n";
        AddNewClient();
        cout << "client added successfully, do you want to add more client? Y/N : ";
        cin >> x;
    } while (x == 'y');
}
vector <st_ClientBankData> LoadCleintsDataFromFile(string FileName)
{
    vector <st_ClientBankData> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);//read Mode
    if (MyFile.is_open())
        {
        string Line;
        st_ClientBankData Client;
        while (getline(MyFile, Line))
            {
                Client = convertLineToRecord(Line);
                vClients.push_back(Client);
            }
        MyFile.close();
        }
    return vClients;
}
void PrintClientRecord(st_ClientBankData &Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.pinCode;
    cout << "| " << setw(40) << left << Client.ClientName;
    cout << "| " << setw(12) << left << Client.phone;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}
void printClientData(vector <st_ClientBankData> vClients)
{
    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ")Client(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    for (st_ClientBankData &Client : vClients)
    {
        PrintClientRecord(Client);
        cout << endl;
    }
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
}
// lesson #49
string readAccountNumber()
{
    string number;
    cout << "Enter Account Number : ";
    cin >> number;
    return number;
}
bool findClientByAccountNumber(string AccountNumber, vector<st_ClientBankData> &vClients, st_ClientBankData &c)
{
    for(st_ClientBankData &i : vClients)
    {
        if (i.AccountNumber == AccountNumber)
        {
            c = i;
            return true;
        }
    }
    return false;
}
bool markAccountForDeleteByAccountNumber(string AccountNumber, vector<st_ClientBankData> &vClient)
{
    for(st_ClientBankData &c : vClient)
    {
        if (c.AccountNumber == AccountNumber)
        {
            c.markForDelete = true;
            return true;
        }
    }
    return false;
}
vector <st_ClientBankData> saveCleintsDataToFile(string FileName, vector<st_ClientBankData> &vClients)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);//overwrite
    string DataLine;
    if (MyFile.is_open())
        {
            for (st_ClientBankData &C : vClients)
            {
                if (C.markForDelete == false)
                {
                    //we only write records that are not marked for delete.
                    DataLine = convertRecordToLine(C);
                    MyFile << DataLine << endl;
                }
            }
            MyFile.close();
        }
    return vClients;
}
void PrintClientCard(st_ClientBankData Client)
{
cout << "\n\n----------------------------------------------------------\n";
cout << FirestLetterToUper("\t   The following are the client details:");
cout << "\n----------------------------------------------------------";
cout << "\nAccout Number: \t\t" << Client.AccountNumber;
cout << "\nName : \t\t\t" << Client.ClientName;
cout << "\nPhone : \t\t" << Client.phone;
cout << "\nPin Code : \t\t" << Client.pinCode;
cout << "\nAccount Balance: \t" << Client.AccountBalance;
cout << "\n----------------------------------------------------------\n";
}
bool deleteClientFromFile(string AccountNumber, vector<st_ClientBankData>& v)
{
    st_ClientBankData client;
    char Answer = 'n';
    
    if (findClientByAccountNumber(AccountNumber, v, client))
    {
        PrintClientCard(client);
        cout << AllStringToUpper("\n\nare you sure your want to delete this user ? y/n : ");
        cin >> Answer;
        if (tolower(Answer) == 'y')
        {
            markAccountForDeleteByAccountNumber(AccountNumber, v);
            saveCleintsDataToFile("myfile.text", v);
            // Refrash data in file
            v = LoadCleintsDataFromFile("myfile.text");
            cout << FirestLetterToUper("\n\nclient deleted successfully :-)\n");
            return true;
        }
    }
    else
    {
        cout << "Client Is Find In Place\n";
    }
        return false;
}
st_ClientBankData ChangeClientRecord(string AccountNumber)
{
    st_ClientBankData Client;
    Client.AccountNumber = AccountNumber;
    cout << "\n\nEnter PinCode? ";

    getline(cin >> ws, Client.pinCode);
    cout << "Enter Name? ";
    getline(cin, Client.ClientName);
    cout << "Enter Phone? ";
    getline(cin, Client.phone);
    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;
    return Client;
}
bool EditClientByAccountNumber(string AccountNumber, vector<st_ClientBankData>& v)
{
    st_ClientBankData client;
    char Answer = 'n';

    if (findClientByAccountNumber(AccountNumber, v, client))
    {
        PrintClientCard(client);
        cout << FirestLetterToUper("\n\nAre you sure you want to update this client? y/n ? : ");
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            // here is update function ...
            for(st_ClientBankData &c : v)
            {
                if (c.AccountNumber == AccountNumber)
                {
                    c = ChangeClientRecord(AccountNumber);
                    break;
                }
            }
            saveCleintsDataToFile("myfile.text", v);
            cout << FirestLetterToUper("\n\nclient updated successfully :-)\n");
            return true;
        }
    }
    else
    {
        cout << "Client Was Not found :-(";
    }
    return false;
}
void menu()
{
    system("clear");
    cout << "\n---------------------------------------------------\n";
    cout << FirestLetterToUper("\t\tpleas chose by number \n");
    cout << "---------------------------------------------------\n";
    cout << "\t\t1 Insert\n";
    cout << "\t\t2 Show Clients List\n";
    cout << "\t\t3 Edit Client\n";
    cout << "\t\t4 Delete\n";
    cout << "\t\t5 Search For Client\n";
    cout << "\t\t6 Transactions\n";
    cout << "---------------------------------------------------\n";
}
enTransActionMenueOptions ReadTransactionsMenueOption()
{
    short option;
    cout << "Enter Options from [1 To 4] : ";
    cin >> option;
    return (enTransActionMenueOptions)option;
}
void PerformTransactionsMenueOption(enTransActionMenueOptions option)
{
    switch (option)
    {
    case enTransActionMenueOptions::eDeposit :
        system("clear");
        ShowDepositScreen();
        GoBackToTransactionMenue();
        break;
    case enTransActionMenueOptions::eWithDraw :
        system("clear");
        ShowWithdrawScreen();
        GoBackToTransactionMenue();
        break;
    case enTransActionMenueOptions::eTotalBalance :
        system("clear");
        ShowTotalBalanceScreen();
        GoBackToTransactionMenue();
        break;
    case enTransActionMenueOptions::eShowmainMenue :
        system("clear");
        showMainMenue();
        break;
    
    default:
        break;
    }
}
void ShowTransactionsMenue()
{
    system("clear");
    cout << "\n---------------------------------------------------\n";
    cout << FirestLetterToUper("\t\ttransactions menue\n");
    cout << "---------------------------------------------------\n";
    cout << "\t\t1 Deposit.\n";
    cout << "\t\t2 Withdraw.\n";
    cout << "\t\t3 Total Balances.\n";
    cout << "\t\t4 Main Menue.\n";
    cout << "---------------------------------------------------\n";
    PerformTransactionsMenueOption((enTransActionMenueOptions)ReadTransactionsMenueOption());
}
// void showMainMenue()
// {

// }
enum en_CRUD{insert=1, read=2, update=3, del_ete=4, search=5, transactions=6, exit=7};
// ***********************[ From here will add evry thing new at course #8 ]**************************

int main()
{
    srand((unsigned)time(NULL));
    vector<st_ClientBankData> vClients = LoadCleintsDataFromFile("myfile.text");
    menu();
    string AccountNumber;
    st_ClientBankData c;

    int choise;
    cout << FirestLetterToUper("enter numer to chose from list : ");
    cin >> choise;
    switch (choise)
    {
    case insert:
        AddClients();
        break;
    case read:
        printClientData(vClients);
        break;
    case update:
        AccountNumber = readAccountNumber();
        EditClientByAccountNumber(AccountNumber, vClients);
        break;
    case del_ete:
        AccountNumber = readAccountNumber();
        deleteClientFromFile(AccountNumber, vClients);
        break;
    case search:
        AccountNumber = readAccountNumber();
        findClientByAccountNumber(AccountNumber, vClients, c);
        PrintClientCard(c);
        // *********************** [From here will add evry thing new at course #8] **************************
    // case users:
        // loginScreen();
    default:
        break;
    }
    // -----------------------------------------------------------
    return 0;
}