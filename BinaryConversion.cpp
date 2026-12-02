/***********************************
 * @author: YuZhangWang
 * @date: 2021/9/4 19:42
 * @link: https://www.yuzhang.wang/
 ***********************************/
#include <iostream>

using namespace std;

void F1(unsigned Num)
{
    int A[100], I = 0;
    char Ch;
    while (Num)
    {
        A[I++] = Num % 16;
        Num /= 16;
    }
    for (I--; I >= 0; I--)
    {
        if (A[I] > 9)
            Ch = 'A' + A[I] - 10;
        else
            Ch = A[I] + '0';
        cout << Ch;
    }
}

int main()
{
    F1(15);
    return 0;
}