#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

void SaveVectorToFile(string FileName, vector <string>vFileContent)
{
    fstream MyFile; // نشاء متغير يتعامل مع الملفات
    MyFile.open(FileName, ios::out); // افتح فايل
    if (MyFile.is_open()) // تحقق اذا كان الملف مفتوح ام لا
    {
        for (string &Line : vFileContent) // متغير للمرور على كل عنصر من عناصر الفكتور
        {
            if (Line != "") // التحقق اذا لم يكن المتغير فارغ
            {
                MyFile << Line << endl; // اكتبه داخل الملف
            }
        }
        MyFile.close(); // اغلق الملف
    }
}

int main()
{
    vector <string> vFileContenet {"Ali","Shadi","Maher","Fadi","Lama"};
    SaveVectorToFile("myfile.text", vFileContenet);
    return 0;
}