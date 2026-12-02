/***********************************
 * @author: YuZhangWang
 * @date: 2021/9/12 22:33
 * @link: https://www.yuzhang.wang/
 ***********************************/
#include <iostream>

using namespace std;

typedef struct BinarySearchTreeNode
{
    int Data;
    BinarySearchTreeNode *Lchild, *Rchild;
} BinarySearchTreeNode;

class BinarySearchTree
{
    BinarySearchTreeNode* Bt;

    BinarySearchTreeNode* Search(BinarySearchTreeNode* T, int Key);  // 搜索
    void Insert(BinarySearchTreeNode*& T, int Key);                  // 插入
    void Inorder(BinarySearchTreeNode* T);                           // 中序遍历
public:
    BinarySearchTreeNode* Searchbst(int Key);

    void Insertbst(int Key);

    void Createbst(int A[], int N);  // 创建新二叉排序树
    void Inorderbst();
};

BinarySearchTreeNode* BinarySearchTree::Search(BinarySearchTreeNode* T, int Key)
{
    if (T == NULL || T->Data == Key)
        return T;
    else if (T->Data < Key)
        return Search(T->Rchild, Key);
    else
        return Search(T->Lchild, Key);
}

BinarySearchTreeNode* BinarySearchTree::Searchbst(int Key)
{
    BinarySearchTreeNode* T = Bt;
    return Search(T, Key);
}

void BinarySearchTree::Insert(BinarySearchTreeNode*& T, int Key)
{
    if (T == NULL)
    {
        T = new BinarySearchTreeNode;
        T->Data = Key;
        T->Lchild = T->Rchild = NULL;
    }
    else if (T->Data < Key)
        Insert(T->Rchild, Key);
    else
        Insert(T->Lchild, Key);
}

void BinarySearchTree::Insertbst(int Key)
{
    BinarySearchTreeNode* T = Bt;
    Insert(T, Key);
}

void BinarySearchTree::Createbst(int A[], int N)
{
    BinarySearchTreeNode* T = NULL;
    for (int I = 0; I < N; I++)
        Insert(T, A[I]);
    Bt = T;
}

void BinarySearchTree::Inorder(BinarySearchTreeNode* T)
{
    if (T)
    {
        Inorder(T->Lchild);
        cout << T->Data << ' ';
        Inorder(T->Rchild);
    }
}

void BinarySearchTree::Inorderbst()
{
    BinarySearchTreeNode* T = Bt;
    Inorder(T);
}

int main()
{
    BinarySearchTree St;
    int A[] = {20, 90, 100, 36, 46, 72, 15, 66, 120};
    St.Createbst(A, sizeof(A) / sizeof(int));
    St.Inorderbst();
    cout << endl;
    for (int I = 1; I <= 10; I++)
    {
        St.Insertbst(I);
    }
    St.Inorderbst();
    return 0;
}