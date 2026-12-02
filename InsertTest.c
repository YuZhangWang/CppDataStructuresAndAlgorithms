/*
 * @author: YuZhangWang
 * @date: 2022-02-13 17:31:07
 * @link: https://yuzhang.wang/
 */

#include <stdio.h>
#include <stdbool.h>

#define MAX_SIZE 5

typedef struct
{  // 定义一个顺序表SqList(静态分配)
    int Data[MAX_SIZE];
    int Length;
} SequenceList;

void InitSqlist(SequenceList* L)
{  // 初始化顺序表
    for (int I = 0; I < MAX_SIZE; ++I)
    {  // 将顺序表内所有元素初始化为0
        L->Data[I] = 0;
    }
    L->Length = 0;  // 长度定义为0
}

void Empty(SequenceList* L)
{  // 判空操作
    if (L->Length == 0)
    {
        printf("当前顺序表为空\n");
    }
    else
    {
        printf("当前顺序表非空,顺序表长度为%d\n", L->Length);
    }
}

int InsertSqList(SequenceList* L, int I, int E)
{  // 往顺序表内插入元素
    if (L->Length + 1 > MAX_SIZE)
    {  // 判断插入后长度是否超过数组最大长度
        printf("顺序表已到大长度,插入失败\n");
        return 0;
    }
    else if (I < 1 || I > L->Length + 1)
    {  // 判断插入位置是否正确
        printf("要插入的位置不正确\n");
        return 0;
    }
    else
    {
        for (int J = L->Length; J >= I; J--)
        {
            L->Data[J] = L->Data[J - 1];
        }
        L->Data[I - 1] = E;
        printf("插入前顺序表长度为%d\n", L->Length);
        L->Length++;
        printf("插入成功,插入后顺序表长度为%d\n", L->Length);
        return 1;
    }
}

void PrintSqList(SequenceList* L)
{  // 遍历输出顺序表
    if (L->Length == 0)
    {
        printf("当前顺序表内没有元素\n");
    }
    else
    {
        printf("当前顺序表内元素有: ");
        for (int I = 0; I < L->Length; ++I)
        {
            printf("%d ", L->Data[I]);
        }
        printf("\n");
    }
}

int Get(SequenceList* L, int I)
{  // 按位查找
    if (I < 1 || I > L->Length)
    {  // 判断所查位置是否合法
        printf("所查位置不存在");
        return 0;
    }
    else
    {  // 查找并返回结果
        int Flag = L->Data[I - 1];
        // printf("查找成功,所在位置元素为%d",flag);
        return Flag;
    }
}

void Locate(SequenceList* L, int E)
{  // 按值查找
    for (int I = 0; I < L->Length; ++I)
    {
        if (E == L->Data[I])
        {
            printf("查找成功!值为%d的位置为%d\n", E, I + 1);
        }
    }
}

void Change(SequenceList* L, int I, int E)
{  // 将第i个位置的元素修改成e
    if (I < 1 || I > L->Length)
    {
        printf("所修改的位置不存在!");
    }
    else
    {
        L->Data[I - 1] = E;
    }
}

bool DeleteSqList(SequenceList* L, int I)
{  // 删除指定位置元素
    if (I < 1 || I > L->Length)
    {
        printf("删除失败!输入的位置不存在\n");
        return false;
    }
    else
    {
        for (int J = I - 1; J < L->Length; J++)
        {
            L->Data[J] = L->Data[J + 1];
        }
        L->Length--;
        return true;
    }
}

int main()
{
    SequenceList L;          // 创建顺序表
    InitSqlist(&L);          // 初始化顺序表
    Empty(&L);               // 判空操作
    InsertSqList(&L, 1, 3);  // 在第一个位置插入3
    InsertSqList(&L, 1, 2);  // 在第一个位置插入2
    InsertSqList(&L, 1, 1);  // 在第一个位置插入1
    InsertSqList(&L, 1, 4);  // 在第一个位置插入3
    InsertSqList(&L, 1, 4);  // 在第一个位置插入3
    InsertSqList(&L, 1, 4);  // 在第一个位置插入3
    Empty(&L);               // 判空操作
    PrintSqList(&L);         // 遍历输出顺序表
    int Flag = Get(&L, 3);   // 查找位置为3的元素并赋值给flag(按位查找)
    printf("所查找位置的值为:%d\n", Flag);
    Locate(&L, 3);        // 查找值为3的元素并输出(按值查找)
    DeleteSqList(&L, 2);  // 删除位置为2的元素
    PrintSqList(&L);      // 遍历输出顺序表,查看删除后的结果
    Change(&L, 1, 5);     // 将第一个位置的元素修改成5
    PrintSqList(&L);      // 遍历输出顺序表,查看删除后的结果
    return 0;
}