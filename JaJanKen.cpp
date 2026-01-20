#include <iostream>
#include <string>
#include <cmath>
using namespace std;

struct Counters
{
    // short playerChoice;
    // short computerChoice;
    short DrawTimes = 0;
    short PlayerWinTimes = 0;
    short ComputerWinTimes = 0;
};
enum JaJanKin {stone=1, paper=2, scissors=3};
int RandomNumber(int From, int To)
{
    int randNum = rand() % (To - From + 1) + From;
    return randNum;
}
short ReadPlayerChoice()
{
    short PlayerChoice;
    cout << "----------------------------------------\n";
    cout << "[1] ✊ Stone\n";
    cout << "[2] 🖐️  Paper\n";
    cout << "[3] 🤞 Scissors\n";
    cout << "----------------------------------------\n";
    do
    {
        cout << "Enter Number From 1 To 3 :";
        cin >> PlayerChoice;
    }
    while (PlayerChoice < 1 || PlayerChoice > 3);
    return PlayerChoice;
}
short ComputerChoice()
{
    return RandomNumber(1, 3);
}
short whoWinTheRound(short pChoice, short cChoice)
{
    if (pChoice == cChoice)
    {
        return 1;
    }
    else if(pChoice == JaJanKin::stone && cChoice == JaJanKin::paper)
    {
        return 3;
    }
    else if (pChoice == JaJanKin::paper && cChoice == JaJanKin::scissors)
    {
        return 3;
    }
    else if (pChoice == JaJanKin::scissors && cChoice == JaJanKin::stone)
    {
        return 3;
    }
    else
    {
        return 2;
    }
}
Counters AddOneToWinner(short winer, Counters &c)
{
    if (winer == 1)
    {
        c.DrawTimes ++;
    }
    else if (winer == 3)
    {
        c.ComputerWinTimes ++;
    }
    else if (winer == 2)
    {
        c.PlayerWinTimes ++;
    }
    return c;
}
string choiceName(short choice)
{
    string arrChoice[3] = { "Stone", "Paper", "Scissors" };
    return arrChoice[choice - 1];
}
void winnerName(short NumberOfWinner, string PlayerName)
{
    string arrNumbers[3] = { "Draw", PlayerName , "Computer" };
    cout << arrNumbers[NumberOfWinner - 1] << " Is Win This Round " << endl;
}
string ReadPlayerName()
{
    cout << "Enter Your Name :";
    string Name;
    cin >> Name;
    return Name;
}
void finalWiner(Counters &count, string PlayerName)
{
    if (count.PlayerWinTimes == count.ComputerWinTimes)
    {
        cout << "\tNo Body It's Drow";
    }
    else if (count.PlayerWinTimes > count.ComputerWinTimes)
    {
        cout << "\tFinal Winner Is: " << PlayerName;
    }
    else
    {
        cout << "\tFinal Winner Is: Computer";
    }
}
void showLastWiner(Counters &counter, string PlayerName)
{
    cout << "\n**********************************************\n";
    finalWiner(counter, PlayerName);
    cout << "\n**********************************************\n";
    cout << PlayerName << " wins    : " << counter.PlayerWinTimes << "\n";
    cout << "Computer wins  : " << counter.ComputerWinTimes << "\n";
    cout << "Drow           : " << counter.DrawTimes;
    cout << "\n**********************************************\n";
}
void playFullGame()
{
    char y;
    do
    {
    Counters c;
    short roundsNumber = 0;
    cout << "\n//////////////////////////////////////////\n";
    cout << "//\t\tじゃんけん\t\t//\n";
    cout << "//\t\t ✊ 🖐️ 🤞 \t\t//\n";
    cout << "//////////////////////////////////////////\n";
    string PlayerName = ReadPlayerName();
    cout << "How Many Rounds Do You Want To Play :";
    cin >> roundsNumber;
    system("clear");
    for (short i = 1; i <= roundsNumber; i++)
    {
        cout << "\n----------------------------------------\n";
        cout << "\tLet's Play Round: " << i << " From " << roundsNumber << endl;
        cout << "----------------------------------------\n";
        short PlayerCh = ReadPlayerChoice();
        short ComputerCh = ComputerChoice();
        cout << "Your Choice Is      : " << PlayerCh << " " << choiceName(PlayerCh) << endl;
        cout << "Computer Choice Is  : " << ComputerCh << " " << choiceName(ComputerCh) << endl;
        AddOneToWinner(whoWinTheRound(PlayerCh, ComputerCh), c);
        winnerName(whoWinTheRound(PlayerCh, ComputerCh), PlayerName);
    }
    showLastWiner(c, PlayerName);
    cout << "Do you want to play again? Y/N : ";
    cin >> y;
    system("clear");
    }
    while (y == 'y' || y == 'Y');
}


int main()
{
    srand((unsigned)time(NULL));
    playFullGame();
    return 0;
}