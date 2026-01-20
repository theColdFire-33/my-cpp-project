#include <iostream>
#include <string>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <iomanip>
using namespace std;
// problem #1
struct st_Date
{
    int year;
    int month;
    int days;
};
struct stPeriod
{
    st_Date startDate;
    st_Date endDate;
};
st_Date readDate()
{
    st_Date date;
    cout << "Enter days : ";
    cin >> date.days;
    cout << "Enter month : ";
    cin >> date.month;
    cout << "Enter years : ";
    cin >> date.year;
    return date;
}
stPeriod ReadPeriod()
{
    stPeriod p;
    cout << "\nEnter Start Date: \n";
    p.startDate = readDate();
    cout << "\nEnter End Date: \n";
    p.endDate = readDate();
    return p;
}
string NumberToText(int Number)
{
    if (Number == 0)
    {
        return "";
    }
    if (Number >= 1 && Number <= 19)
    {
        string arr[] = { "","One","Two","Three","Four","Five","Six","Seven",
        "Eight","Nine","Ten","Eleven","Twelve","Thirteen","Fourteen","Fifteen",
        "Sixteen","Seventeen","Eighteen","Nineteen" };
        return arr[Number] + " ";
    }
    if (Number >= 20 && Number <= 99)
    {
        string arr[] = { "","","Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty","Ninety" };
        return arr[Number / 10] + " " + NumberToText(Number % 10);
    }
    if (Number >= 100 && Number <= 199)
    {
        return "One Hundred " + NumberToText(Number % 100);
    }
    if (Number >= 200 && Number <= 999)
    {
        return NumberToText(Number / 100) + "Hundreds " + NumberToText(Number % 100);
    }
    if (Number >= 1000 && Number <= 1999)
    {
        return "One Thousand " + NumberToText(Number % 1000);
    }

    if (Number >= 2000 && Number <= 999999)
    {
        return NumberToText(Number / 1000) + "Thousands " + NumberToText(Number % 1000);
    }
    if (Number >= 1000000 && Number <= 1999999)
    {
        return "One Million " + NumberToText(Number % 1000000);
    }
    if (Number >= 2000000 && Number <= 999999999)
    {
        return NumberToText(Number / 1000000) + "Millions " + NumberToText(Number % 1000000);
    }
    if (Number >= 1000000000 && Number <= 1999999999)
    {
        return "One Billion " + NumberToText(Number % 1000000000);
    }
    else
    {
        return NumberToText(Number / 1000000000) + "Billions " + NumberToText(Number % 1000000000);
    }
}
int ReadNumber(string msg)
{
    int Number;
    cout << msg;
    cin >> Number;
    return Number;
}
bool isLeapYear(short year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}
short numOfDaysinMonth(short year, short month)
{
    if (month == 2)
    {
        return isLeapYear(year) ? 29 : 28;
    }

    short arr[7] = {1,3,5,7,8,10,12};

    for (short i = 0; i <= 7; i++)
    {
        if (arr[i] == month)
        {
            return 31;
        }
    }
    return 30;
}
int DayInWeekOrder(short year, short month, short day)
{
    if (month < 3)
    {
        month += 12;
        year--;
    }
    int k = year % 100;
    int j = year / 100;
    int h = (day + (13 * (month + 1)) / 5 + k + k / 4 + j / 4 - 2 * j) % 7;
    return h;
}
short DayInWeekOrder(st_Date d)
{
    return DayInWeekOrder(d.year, d.month, d.days);
}
bool IsEndOfWeek(st_Date d)
{
    return DayInWeekOrder(d) == 6;
}
bool IsWeekEnd(st_Date d)
{
    return DayInWeekOrder(d) == 5 || DayInWeekOrder(d) == 6;
}
bool IsBusinessDay(st_Date d)
{
    return !IsWeekEnd(d);
}
short DaysUntilTheEndOfWeek(st_Date d)
{
    return 6 - DayInWeekOrder(d);
}
string PrintDayAtWeek(int d)
{
    string arrWeek[7] = {"Sat", "Sun", "Mon", "Tue", "Wen", "Thu", "Fri"};
    string x;
    x = arrWeek[d - 1];
    return x;
}
void printdays()
{
    cout << "Sat\tSun\tMon\tTue\tWen\tThu\tFri\n\n";
}
string MonthName(int month)
{
    string arrMonth[12] = {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sap","Oct","Nov","Dec"};
    return arrMonth[month - 1];
}
void DaysInMonth(int year, int month)
{
    int current = DayInWeekOrder(year, month, 1);
        short x = numOfDaysinMonth(year, month);
        short j, i;
        for (i = 0; i < current; i++)
            { printf("\t"); }
        for (j = 1; j <= x; j++)
        {
            cout << j << "\t";
            if(++i == 7)
            {
                i = 0;
                printf("\n");
            }
        }
}
void printMonth(int year, int month)
{
    cout << "\n__________________________" << "[" << MonthName(month) <<"]" << "____________________________\n\n";
    printdays();
    DaysInMonth(year, month);
    cout << "\n___________________________________________________________\n\n";
}
int calcDays(int year, int month, int day)
{
    int counter = 0;
    for (int i = 1; i <= month - 1; i++)
    {
        counter = counter + numOfDaysinMonth(year, i);
    }
    return counter + day;
}
st_Date transformFromNumberToDate(int DateOrderInYear, int year)
{
    st_Date date;
    int remaingDays = DateOrderInYear;
    int monthDays = 0;
    date.year = year;
    date.month = 1;

    while (true)
    {
        monthDays = numOfDaysinMonth(year, date.month);
        if (remaingDays > monthDays)
        {
            remaingDays -= monthDays;
            date.month++;
        }
        else
        {
            date.days = remaingDays;
            break;
        }
    }
    return date;
}
st_Date addDaysToYear(st_Date date, int daysAdd)
{
    short remaingDays = daysAdd + calcDays(date.year, date.month, date.days);
    short monthDays = 0;
    date.month = 1;
    while (true)
    {
        monthDays = numOfDaysinMonth(date.year, date.month);
        if (remaingDays > monthDays)
        {
            remaingDays -= monthDays;
            date.month ++;

            if (date.month > 12)
            {
                date.month = 1;
                date.year ++;
            }
            else
            {
                date.days = remaingDays;
                break;
            }
        }
    }
    return date;
}
bool IsDate1BeforeDate2(st_Date Date1, st_Date Date2)
{
    return (Date1.year < Date2.year) ? true : ((Date1.year == Date2.year) ? (Date1.month < Date2.month ? true : (Date1.month == Date2.month ? Date1.days < Date2.days : false)) : false);
}
bool IsDate1EqualDate2(st_Date date1, st_Date date2)
{
    return (date1.year == date2.year) ? (date1.month == date2.month) ? (date1.days == date2.days) ? true : false : false : false;
}
bool IsLastMonthInYear(int month)
{
    return (month == 12) ? true : false;
}
bool IsLastDayInMonth(st_Date date)
{
    return (date.days == numOfDaysinMonth(date.year, date.month));
}
st_Date increasDateByOneDay(st_Date date)
{
    if (IsLastDayInMonth(date))
    {
        if (IsLastMonthInYear(date.month))
        {
            date.days = 1;
            date.month = 1;
            date.year++;
        }
        else
        {
            date.days = 1;
            date.month ++;
        }
    }
    else
    {
        date.days ++;
    }
    return date;
}
int getDifferenceInDays(st_Date date1, st_Date date2)
{
    int days = 0;
    while (IsDate1BeforeDate2(date1, date2))
    {
        days ++;
        date1 = increasDateByOneDay(date1);
    }
    return days;
}
st_Date increasDateByXDays(int days, st_Date date)
{
    for (int i = 1; i <= days; i++)
    {
        date = increasDateByOneDay(date);
    }
    return date;
}
st_Date increasDateByOneWeek(st_Date date)
{
    for (int i = 1; i <= 7; i++)
    {
        date = increasDateByOneDay(date);
    }
    return date;
}
st_Date increasDateByXWeeks(int weeks, st_Date date)
{
    for (int i = 1; i <= weeks; i++)
    {
        date = increasDateByOneWeek(date);
    }
    return date;
}
st_Date increasDateByOneMonth(st_Date date)
{
    if (date.month == 12)
    {
        date.month = 1;
        date.year ++;
    }
    else
    {
        date.month ++;
    }
    short numberOfDaysInCurrentMonth = numOfDaysinMonth(date.year, date.month);
    if (date.days > numberOfDaysInCurrentMonth)
    {
        date.days = numberOfDaysInCurrentMonth;
    }
    return date;
}
st_Date increasDateByXMonth(int months, st_Date date)
{
    for (int i = 1; i <= months; i++)
    {
        date = increasDateByOneMonth(date);
    }
    return date;
}
st_Date increasDateByOneYear(st_Date date)
{
    date.year ++;
    return date;
}
st_Date increasDateByXYears(int years, st_Date date)
{
    date.year += years;
    return date;
}
st_Date increasDateByDecade(st_Date date)
{
    date.year += 10;
    return date;
}
st_Date increasDateByXDecade(int decades, st_Date date)
{
    date.year += decades * 10;
    return date;
}
st_Date increasDateByOneCentury(st_Date date)
{
    date.year += 100;
    return date;
}
st_Date increasDateByOneMillennium(st_Date date)
{
    date.year += 1000;
    return date;
}
st_Date DecreaseDateByOneDay(st_Date date)
{
    if (date.month == 1)
    {
        if (date.days == 1)
        {
            date.year --;
            date.month = 12;
            date.days = numOfDaysinMonth(date.year, date.month);
        }
        else
        {
            date.days --;
        }
    }
    else if (date.days == 1)
    {
        date.days = numOfDaysinMonth(date.year, date.month);
        date.month --;
    }
    else
    {
        date.days --;
    }
    return date;
}
short DaysUntelTheEndOfMonth(st_Date d)
{
    st_Date EndOfDateInMonth;
    EndOfDateInMonth.days = numOfDaysinMonth(d.year, d.month);
    EndOfDateInMonth.month = d.month;
    EndOfDateInMonth.year = d.year;
    return getDifferenceInDays(d, EndOfDateInMonth);
}
short DaysUntelTheEndOfYear(st_Date d)
{
    st_Date EndOfDateInYear;
    EndOfDateInYear.days = 31;
    EndOfDateInYear.month = 12;
    EndOfDateInYear.year = d.year;
    return getDifferenceInDays(d, EndOfDateInYear);
}
short CalculatePeriodDays(st_Date from, st_Date to)
{
    short DaysCount = 0;
    while (IsDate1BeforeDate2(from, to))
    {
        if (IsBusinessDay(from))
        {
            DaysCount ++;
            from = increasDateByOneDay(from);
        }
    }
    return DaysCount;
}
bool IsDate1AfterDate2(st_Date d1, st_Date d2)
{
    return (!IsDate1BeforeDate2(d1, d2) && !IsDate1EqualDate2(d1, d2));
}
enum date_comp {befor = -1, equal = 0, after = 1};
date_comp compairDates(st_Date date1, st_Date date2)
{
    if (IsDate1BeforeDate2(date1, date2))
    {
        return date_comp::befor;
    }
    else if(IsDate1EqualDate2(date1, date2))
    {
        return date_comp::equal;
    }
    else
    {
        return date_comp::after;
    }
}
bool IsOverLapPeriods(stPeriod p1, stPeriod p2)
{
    if
    (
        compairDates(p2.endDate, p1.startDate) == date_comp::befor
        ||
        compairDates(p2.startDate, p1.endDate) == date_comp::after
    )
        return false;
    else
        return true;
}
bool validateDate(st_Date date)
{
    while
        (
            date.days > numOfDaysinMonth(date.year, date.month)
            ||
            date.month > 12
            ||
            date.year < 1900
        )
    {
        cout << "Pleas Enter Valed Date: \n";
        date = readDate();
    }
    return true;
}
vector<string> splitStringToVector(string s1, string delim = " ")
{
    int pos = 0; // موقع بداية البحث
    string word; // متغير لحفظ كل كلمة من النص
    vector <string> vWords; // تعريف فكتور فاضي

    while ((pos = s1.find(delim)) != std::string::npos)// طالما يوجد فراغ
    {
        word = s1.substr(0, pos); // خذ قطعة من النص تبدا من 0 حتى موقع الفراغ واحفظها في الكلمة
        {
            vWords.push_back(word); // اضف الكلمة للفكتور
        }
    s1.erase(0, pos + delim.length()); // احذف من الموقع صفر حتى الفراغ الى اخر الفراغ
    }
    if (s1 != "") // اذا وجدت باقي للنص
    {
        vWords.push_back(s1); // اضفه للفكتور
    }
    return vWords; // ارجع الفكتور مليء بالكلمات ^_^ النهاية
}
string ReadStringDate()
{
    string date;
    cout << "Enter full date dd/mm/yyyy: ";
    getline(cin >> ws, date);
    return date;
}
st_Date StringToDate(string DateString)
{
    st_Date date;                   //[1] struct variable
    vector<string> vDate;          //[2] string vector
    vDate = splitStringAddStringInVector(DateString, "/"); //[3] split text and add every word to vector as elemint
    date.days = stoi(vDate[0]);   // [4] add every elemint in vector to struct variable
    date.month = stoi(vDate[1]); //  -------------------
    date.year = stoi(vDate[2]); //  -------------------
    return date;               // [5] return the date struct full by data ^_^ [The End]
}
string DateToString(st_Date date, string S = "/")
{
    return to_string(date.days) + S + to_string(date.month) + S + to_string(date.year);
}
string ReplaceWordInString(string s1, string oldWord, string newWord)
{
    // Step one get the old word in string
    short pos = s1.find(oldWord);
    // Step tow Loop in string and replace every old word by new word
    while (pos != std::string::npos)
    {
        s1 = s1.replace(pos, oldWord.length(), newWord);
        pos = s1.find(oldWord); // find next
    }
    return s1;
}
string FormatDate(st_Date date, string DateFormat = "dd/mm/yyyy")
{
    string FormatedDateSteing = "";
    FormatedDateSteing = ReplaceWordInString(DateFormat, "dd", to_string(date.days));
    FormatedDateSteing = ReplaceWordInString(FormatedDateSteing, "mm", to_string(date.month));
    FormatedDateSteing = ReplaceWordInString(FormatedDateSteing, "yyyy", to_string(date.year));
    return FormatedDateSteing;
}

int main()
{
    srand((unsigned)time(NULL));
    // cout << NumberToText(Number);
    // printMonth(1994, MonthName(12));
    // calcDays(2022, 8, 27);
    string DateString = ReadStringDate();
    st_Date d = StringToDate(DateString);
    cout << "\n" << FormatDate(d, "mm/dd/yyyy") << endl;
    cout << "\n" << FormatDate(d, "yyyy-dd-mm") << endl;
    cout << "\n" << FormatDate(d, "dd,mm,yyyy") << endl;
    
    return 0;
}