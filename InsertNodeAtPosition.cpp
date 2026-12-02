/***********************************
 * @author: YuZhangWang
 * @date: 2021/10/4 1:29
 * @link: https://www.yuzhang.wang/
 ***********************************/
#include <cstdlib>
#include <cstdio>

struct Node
{
    int Data;
    struct Node* Next;
};
struct Node* Head;

void Insert(int Data, int N)
{
    Node* Temp1 = new Node();
    Temp1->Data = Data;
    Temp1->Next = NULL;
    if (N == 1)
    {
        Temp1->Next = Head;
        Head = Temp1;
        return;
    }
    Node* Temp2 = Head;
    for (int I = 0; I < N - 2; I++)
    {
        Temp2 = Temp2->Next;
    }
    Temp1->Next = Temp2->Next;
    Temp2->Next = Temp1;
};

void Print()
{
    Node* Temp = Head;
    while (Temp != NULL)
    {
        printf("%d", Temp->Data);
        Temp = Temp->Next;
    }
    printf("\n");
};

int main()
{
    Head = NULL;   // empty list
    Insert(2, 1);  // List: 2
    Insert(3, 2);  // List: 2,3
    Insert(4, 1);  // List: 4,2,3
    Insert(5, 2);  // List: 4,5,2,3
    Print();
    return 0;
};