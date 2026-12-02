/*
 * @author: YuZhangWang
 * @date: 2022-06-18 11:42:46
 * @link: https://yuzhang.wang/
 */

#include <string.h>

#include <iostream>

using namespace std;

class MyString
{
public:
    MyString();  // 缺省构造函数

    MyString(const char* Str);  // 带参数的构造函数

    MyString(const MyString& Str);  // 拷贝构造函数

    ~MyString();  // 析构函数

    MyString& operator=(const MyString& Right);  // 赋值运算符函数

    void ShowString();  // 显示字符串内容

    friend int Compare(MyString& Left, MyString& Right);

    friend MyString& MaxSizeString(MyString& Left, MyString& Right);

private:
    char* Data;  // 字符串

    int Size;  // 长度
};

// 缺省构造函数

MyString::MyString()
{
    Size = 0;

    Data = new char[1];

    if (NULL == Data)  // 判断内存是否申请成功

    {
        exit(1);
    }

    *Data = '\0';
}

MyString::MyString(const char* Str)  // 带参数的构造函数

{
    if (NULL == Str)
    {
        Size = 0;

        Data = new char[1];

        if (NULL == Data)  // 判断内存是否申请成功

        {
            exit(1);
        }

        *Data = '\0';
    }

    else
    {
        Size = strlen(Str);

        Data = new char[Size + 1];

        if (NULL == Data)  // 判断内存是否申请成功

        {
            exit(1);
        }

        strcpy(Data, Str);
    }
}

// 拷贝构造函数在函数入口处无需与NULL进行比较

MyString::MyString(const MyString& Str)
{
    cout << "Copy Constructor!" << endl;

    Size = Str.Size;

    Data = new char[Size + 1];

    if (NULL == Data)  // 判断内存是否申请成功

    {
        exit(1);
    }

    strcpy(Data, Str.Data);
}

MyString::~MyString()  // 析构函数

{
    cout << "Destructor!" << endl;

    delete[] Data;

    // data = NULL; //内存释放后置为NULL，防止野指针

    Size = 0;
}

MyString& MyString::operator=(const MyString& Str)
{
    // cout << "operator= function!" << endl;

    if (this == &Str)  // (1) 检查自赋值

    {
        return *this;
    }

    delete[] Data;  // (2) 释放原有的内存资源

    // （3）分配新的内存资源，并复制内容

    Size = Str.Size;

    Data = new char[Size + 1];

    if (NULL == Data)  // 判断内存是否申请成功

    {
        exit(1);
    }

    strcpy(Data, Str.Data);

    return *this;  // （4）返回本对象的引用
}

void MyString::ShowString()
{
    cout << Data << endl;
}

// 基于ASCII码比较字符串，例如：“ABC” < "abc"

int Compare(MyString& Left, MyString& Right)
{
    int Cmp;

    Cmp = strcmp(Left.Data, Right.Data);

    if (Cmp > 0)
    {
        return 1;
    }

    else if (Cmp == 0)
    {
        return 0;
    }

    else
    {
        return -1;
    }
}

// 获取两个字符串中最长的一个

MyString& MaxSizeString(MyString& Left, MyString& Right)
{
    if (Left.Size >= Right.Size)
    {
        return Left;
    }

    else
    {
        return Right;
    }
}

int main()
{
    int Ret = 0;

    MyString A("abcd"), B("ABC"), C;

    C = MaxSizeString(A, B);

    C.ShowString();

    return 0;
}