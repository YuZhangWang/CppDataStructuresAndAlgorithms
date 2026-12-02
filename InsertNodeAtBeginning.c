/***********************************
 * @author: YuZhangWang
 * @date: 2021/10/4 0:45
 * @link: https://www.yuzhang.wang/
 ***********************************/
// Linked List: Inserting a node at beginning
#include <stdlib.h>
#include <stdio.h>

struct Node
{
    int Data;
    struct Node* Next;
};
// struct Node *head;  //global variable, can be accessed anywhere

void Insert(struct Node** PointerToHead, int X)
{
    struct Node* Temp = (struct Node*)malloc(sizeof(struct Node));
    Temp->Data = X;
    Temp->Next = NULL;
    if (*PointerToHead != NULL)
        Temp->Next = *PointerToHead;
    *PointerToHead = Temp;
}

void Print(struct Node* Head)
{
    // struct Node *temp = head;
    printf("List is:");
    while (Head != NULL)
    {
        printf(" %d", Head->Data);
        Head = Head->Next;
    }
    printf("\n");
}

int main()
{
    struct Node* Head = NULL;  // empty list
    printf("How many numbers?\n");
    int N, I, X;
    scanf("%d", &N);
    printf("Enter the number \n");
    for (I = 0; I < N; I++)
    {
        scanf("%d", &X);
        Insert(&Head, X);
        Print(Head);
    }
    return 0;
};