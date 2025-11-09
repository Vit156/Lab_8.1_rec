#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string.h>
using namespace std;

int Count(char* str);
char* Change(char* str);
void ChangeRecursiveHelper(const char* src, char* dest);

int main()
{
    char str[100] = "\0";

    cout << "Enter string:" << endl;
    cin.getline(str, 100);

    cout << "String contained " << Count(str) << " groups of '!!!'" << endl;

    char* dest = Change(str);

    cout << "Modified string (param) : " << str << endl;
    cout << "Modified string (result): " << dest << endl;

    delete[] dest;

    return 0;
}

int Count(char* str)
{
    if (strlen(str) < 3)
        return 0;

    if (str[0] == '!' && str[1] == '!' && str[2] == '!')
    {
        return 1 + Count(str + 1);
    }
    else
    {
        return Count(str + 1);
    }
}

void ChangeRecursiveHelper(const char* src, char* dest)
{
    if (*src == '\0')
    {
        *dest = '\0';
        return;
    }

    if (src[0] == '!' && src[1] == '!' && src[2] == '!')
    {
        *dest = '*';
        *(dest + 1) = '*';
        ChangeRecursiveHelper(src + 3, dest + 2);
    }
    else
    {
        *dest = *src;
        ChangeRecursiveHelper(src + 1, dest + 1);
    }
}

char* Change(char* str)
{
    size_t len = strlen(str);
    char* tmp = new char[len + 1];

    ChangeRecursiveHelper(str, tmp);

    strcpy(str, tmp);
    return tmp;
}
