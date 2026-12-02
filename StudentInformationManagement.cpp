/***********************************
 * @author: YuZhangWang
 * @date: 2021/9/3 16:42
 * @link: https://www.yuzhang.wang/
 ***********************************/

#include <iostream>
#include <string>

using namespace std;

typedef struct Node
{
    int Num;
    char Name[20];
    float DataStructure;
    float English;
    float Average;
    Node* Next;
} Node;

class StudList
{
    Node* Head;  // 头节点
public:
    StudList();         // 构造函数
    void CreateList();  // 建立一个空表
    void Display();     // 显示链表
    int Getlen();       // 获取链表长度

    Node* GetHead();

    void AverGrade(Node* Node);  // 求平均成绩
    void Add();                  // 头插法添加一个学生
    void Insert();               // 在第i个位置插入一个学生
    void Delete();               // 删除一个个学生
    void Alter();                // 修改指定学号学生的信息
    void Sort();                 // 根据输入的参数决定使用某门课程成绩排序
    void SortD();                // 按数据结构成绩排序
    void SortE();                // 按大学英语成绩排序
    void SortAver();             // 平均成绩排序
    void Seek();                 // 查找相关学生信息

    void CountNode();                 // 查询某一门学科不及格的人数和成绩单
    int CountNotD();                  // 查询数据结构不及格的人数和成绩单
    int CountNotE();                  // 查询某大学英语不及格的人数和成绩单
    void Menu(StudList* List);        // 显示菜单
    void SwapNode(Node* A, Node* B);  // 交换两节结点信息
};

StudList::StudList()
{
    Head = new Node();
    Head->Next = NULL;
}

void StudList::CreateList()
{
    Head->Num = 0;
}

void StudList::Display()
{
    Node* Cur = Head;
    int Len = Getlen();
    cout << "学生人数:" << Len << endl;
    while (Len--)
    {
        cout << "学号:" << Cur->Num;
        cout << " 姓名:" << Cur->Name;
        cout << " 数据结构成绩:" << Cur->DataStructure;
        cout << " 大学英语成绩:" << Cur->English;
        cout << " 平均成绩:" << Cur->Average << endl;
        Cur = Cur->Next;
    }
}

int StudList::Getlen()
{
    int N = 0;
    Node* Cur;
    Cur = Head;
    while (Cur)
    {
        N++;
        Cur = Cur->Next;
    }
    return N;
}

Node* StudList::GetHead()
{
    return Head;
}

void StudList::AverGrade(Node* Node)
{
    Node->Average = (Node->English + Node->DataStructure) / 2;
}

void StudList::Add()
{
    Node *P, *T;
    if (!Head)
    {
        Head = new Node();
    }
    T = Head;
    P = new Node();

    cout << "输入学号:" << endl;
    cin >> P->Num;

    while (T)
    {
        if (T->Num == P->Num)
        {
            cout << "已存在该学号！" << endl;
            return;
        }
        T = T->Next;
    }

    cout << "输入姓名:" << endl;
    cin >> P->Name;
    cout << "输入数据结构成绩:" << endl;
    cin >> P->DataStructure;
    cout << "输入大学英语成绩:" << endl;
    cin >> P->English;

    AverGrade(P);

    if (Head->Num == 0)
    {
        Head = P;
        return;
    }

    P->Next = Head;
    Head = P;
}

void StudList::Insert()
{
    int I, Len;
    cout << "输入要插入学生的位置(插入到该位置前):";
    cin >> I;
    Len = Getlen();

    Node *Cur, *T, *Pr, *NewNode;
    if (Head == NULL || Head->Num == 0)
    {
        cout << "当前表为空！" << endl;
        StudList();
        return;
    }

    if (I < 2 || I > Len)
    {
        cout << "该位置不存在" << endl;
        return;
    }

    Cur = Head;
    Pr = Head;

    I--;

    while (Cur && I--)
    {
        Pr = Cur;
        Cur = Cur->Next;
    }

    NewNode = new Node();

    T = Head;
    cout << "输入插入学生的学号:" << endl;
    cin >> NewNode->Num;

    while (T)  // 判断是否从在已有学号
    {
        if (T->Num == NewNode->Num)
        {
            cout << "已存在该学号!" << endl;
            return;
        }
        T = T->Next;
    }

    cout << "输入姓名:" << endl;
    cin >> NewNode->Name;
    cout << "输入数据结构成绩:" << endl;
    cin >> NewNode->DataStructure;
    cout << "输入大学英语成绩:" << endl;
    cin >> NewNode->English;
    AverGrade(NewNode);

    Pr->Next = NewNode;
    NewNode->Next = Cur;
}

void StudList::Delete()
{
    int N;  // n表示学号
    Node *Cur, *Pr;
    Cur = Head;
    Pr = Head;
    cout << "输入要删除学生的学号:";
    cin >> N;
    while (Cur)
    {
        if (Cur->Num == N)
        {
            if (Cur == Head)
            {
                Head = Head->Next;  // 如果删除的是头节点，直接令头节点为头节点的下一节点
                return;
            }
            Pr->Next = Cur->Next;
            return;
        }
        Pr = Cur;
        Cur = Cur->Next;
    }
    cout << "没有查到要删除的学号" << endl;
    return;
}

void StudList::Alter()
{
    int A, N;  // n为学号
    Node* Cur;
    Cur = Head;
    cout << "输入要修改学生的学号:";
    cin >> N;
    int Len = Getlen();
    if (N < 1 || N > Len)
    {
        cout << "不存在该学号!" << endl;
        return;
    }

    while (Cur)
    {
        if (Cur->Num == N)
        {
            cout << "1.修改姓名" << endl;
            cout << "2.修改数据结构成绩" << endl;
            cout << "3.修改大学英语成绩" << endl;
            cout << "请输入要修改的项目(输入其它不做修改):";
            cin >> A;
            switch (A)
            {
            case 1:
                cout << "请输入修改姓名:";
                cin >> Cur->Name;
                return;
            case 2:
                cout << "请输入修改的数据结构成绩:";
                cin >> Cur->DataStructure;
                AverGrade(Cur);
                return;
            case 3:
                cout << "请输入修改的大学英语成绩:";
                cin >> Cur->English;
                AverGrade(Cur);
                return;
            default:
                cout << "退出修改" << endl;
                return;
            }
        }
        Cur = Cur->Next;
    }
    return;
}

void StudList::Sort()
{
    int M;
    cout << "1.按数据结构成绩排序" << endl;
    cout << "2.按大学英语成绩排序" << endl;
    cout << " 选择某一门排序方式:";
    cin >> M;
    switch (M)
    {
    case 1:
        SortD();
        break;
    case 2:
        SortE();
        break;
    default:
        break;
    }
}

void StudList::SortD()
{
    int Len, Inlen;
    Node* Cur;
    Len = Getlen();
    while (--Len)
    {
        Inlen = Len;
        Cur = Head;
        while (Inlen--)
        {
            if (Cur->DataStructure < Cur->Next->DataStructure)
            {
                SwapNode(Cur, Cur->Next);
            }
            Cur = Cur->Next;
        }
    }
}

void StudList::SortE()
{
    int Len, Inlen;
    Node* Cur;
    Cur = Head;
    Len = Getlen();
    while (--Len)
    {
        Inlen = Len;
        Cur = Head;
        while (Cur && Inlen--)
        {
            if (Cur->English < Cur->Next->English)
            {
                SwapNode(Cur, Cur->Next);
            }
            Cur = Cur->Next;
        }
    }
}

void StudList::SortAver()
{
    int Len, Inlen, Rank = 1;
    Node* Cur;
    Cur = Head;
    Len = Getlen();
    while (--Len)
    {
        Inlen = Len;
        Cur = Head;
        while (Cur && Inlen--)
        {
            if (Cur->Average < Cur->Next->Average)
            {
                SwapNode(Cur, Cur->Next);
            }
            Cur = Cur->Next;
        }
    }
    Cur = Head;
    while (Cur)
    {
        cout << "学号:" << Cur->Num << " 姓名:" << Cur->Name << "  数据结构成绩:" << Cur->DataStructure
             << "  大学英语成绩:" << Cur->English << "  平均成绩:" << Cur->Average << " 名次:" << Rank << endl;

        if (Cur->Next && Cur->Average == Cur->Next->Average)
        {
            Cur = Cur->Next;
            continue;
        }
        Rank++;
        Cur = Cur->Next;
    }
}

void StudList::Seek()
{
    int N;  // n表示学号
    Node *Cur, *Pr;
    Cur = Head;
    Pr = Head;
    cout << "输入要查找学生的学号:";
    cin >> N;
    while (Cur)
    {
        if (Cur->Num == N)
        {
            cout << "学号:" << Cur->Num;
            cout << "  姓名:" << Cur->Name;
            cout << "  数据结构成绩:" << Cur->DataStructure;
            cout << "  大学英语成绩:" << Cur->English;
            cout << "  平均成绩:" << Cur->Average << endl;
            return;
        }
        Pr = Cur;
        Cur = Cur->Next;
    }
    cout << "没有查到要查找的学号" << endl;
    return;
}

void StudList::CountNode()
{
    int M;
    cout << "1.统计数据结构成绩不及格名单。" << endl;
    cout << "2.统计大学英语成绩不及格名单。" << endl;
    cout << "输入选择方式：";
    cin >> M;
    switch (M)
    {
    case 1:
        CountNotD();
        break;
    case 2:
        CountNotE();
        break;
    default:
        break;
    }
}

int StudList::CountNotE()
{
    int N = 0;
    Node* Cur;
    Cur = Head;
    while (Cur)
    {
        if (Cur->English < 60)
        {
            cout << "学号:" << Cur->Num << " 姓名:" << Cur->Name << " 成绩:" << Cur->English << endl;
            N++;
        }
        Cur = Cur->Next;
    }
    cout << "共计大学英语不及格人数:" << N << endl;
    return N;
}

int StudList::CountNotD()
{
    int N = 0;
    Node* Cur;
    Cur = Head;
    while (Cur)
    {
        if (Cur->DataStructure < 60)
        {
            cout << "学号：" << Cur->Num << " 姓名：" << Cur->Name << " 成绩：" << Cur->DataStructure << endl;
            N++;
        }
        Cur = Cur->Next;
    }
    cout << "共计数据结构不及格人数：" << N << endl;
    return N;
}

void StudList::Menu(StudList* List)
{
    int A;
    cout << "------------------------------------" << endl;
    cout << "--   欢迎使用学生成绩表管理系统   --" << endl;
    cout << "------------------------------------" << endl;
    while (1)
    {
        cout << "  " << "--------------------------------" << endl;
        cout << "  " << "|   1.显示所有学生信息         |" << endl;
        cout << "  " << "|   2.添加一个学生信息         |" << endl;
        cout << "  " << "|   3.修改一个学生成绩         |" << endl;
        cout << "  " << "|   4.删除一个学生成绩         |" << endl;
        cout << "  " << "|   5.插入一个学生成绩         |" << endl;
        cout << "  " << "|   6.按平均成绩排名           |" << endl;
        cout << "  " << "|   7.按某一课成绩排序         |" << endl;
        cout << "  " << "|   8.统计某一课成绩不及格人数 |" << endl;
        cout << "  " << "|   9.查找相关学生信息         |" << endl;
        cout << "  " << "--------------------------------" << endl;
        cin >> A;
        switch (A)
        {
        case 1:
            List->Display();
            break;

        case 2:
            List->Add();
            break;

        case 3:
            List->Display();
            List->Alter();
            List->Display();
            break;

        case 4:
            List->Display();
            List->Delete();
            List->Display();
            break;

        case 5:
            List->Display();
            List->Insert();
            List->Display();
            break;

        case 6:
            List->SortAver();
            break;

        case 7:
            List->Sort();
            List->Display();
            break;

        case 8:
            List->CountNode();
            break;

        default:
            List->Seek();
            break;
        }
    }
}

void StudList::SwapNode(Node* A, Node* B)  // 交换两结点的信息
{
    int Temp;
    char C;
    float Ft;

    Temp = A->Num;
    A->Num = B->Num;
    B->Num = Temp;

    for (int I = 0; I < 20; I++)  // 姓名交换
    {
        C = A->Name[I];
        A->Name[I] = B->Name[I];
        B->Name[I] = C;
    }

    Ft = A->DataStructure;
    A->DataStructure = B->DataStructure;
    B->DataStructure = Ft;

    Ft = A->English;
    A->English = B->English;
    B->English = Ft;

    Ft = A->Average;
    A->Average = B->Average;
    B->Average = Ft;
}

int main()
{
    StudList List;
    List.CreateList();
    List.Menu(&List);
    return 0;
}