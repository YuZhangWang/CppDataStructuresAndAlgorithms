/***********************************
 * @author: YuZhangWang
 * @date: 2021/9/3 16:42
 * @link: https://www.yuzhang.wang/
 ***********************************/

#include <iostream>
#include <string>

using namespace std;

class GomokuGame  // 棋子类
{
private:
    char ChSort;                 // 棋子的类别
    int NWin;                    // 赢棋的次数
    int NLose;                   // 输棋的次数
    static int NDraw;            // 平局次数
    static char AchBoard[4][4];  // 棋盘
    static int NSize;            // 棋盘的尺寸 nSize X nSize
public:
    GomokuGame(char Chsort)  // 构造函数，决定一方棋子的类别
    {
        ChSort = Chsort;
        NWin = NLose = NDraw = 0;
    }

    void PlayTurn();             // 走1步棋
    int Judge();                 // 判断是否连成一线，是则返回1，否则返回0
    void Win();                  // 赢棋
    void Lose();                 // 输棋
    static void Draw();          // 平局
    void PrintInfo();            // 输出总体情况
    static void PrintBoard();    // 输出棋盘
    static int GetFull();        // 判断棋盘是否已布满棋子
    static void InitialBoard();  // 初始化棋盘
};

char GomokuGame::AchBoard[4][4] = {' '};
int GomokuGame::NSize = 4;
int GomokuGame::NDraw = 0;

void GomokuGame::Draw()
{
    cout << "\n\n\t\t平局!\n\n";
    NDraw++;
}

void GomokuGame::InitialBoard()  // 初始化棋盘
{
    for (int I = 0; I < NSize; I++)
        for (int J = 0; J < NSize; J++)
            AchBoard[I][J] = ' ';
}

void GomokuGame::PrintBoard()  // 输出棋盘
{
    cout << endl;
    cout << "  1   2   3   4" << endl;
    cout << "1 " << AchBoard[0][0] << " | " << AchBoard[0][1] << " | " << AchBoard[0][2] << " | " << AchBoard[0][3]
         << endl;
    cout << " ---|---|---|---" << endl;
    cout << "2 " << AchBoard[1][0] << " | " << AchBoard[1][1] << " | " << AchBoard[1][2] << " | " << AchBoard[1][3]
         << endl;
    cout << " ---|---|---|---" << endl;
    cout << "3 " << AchBoard[2][0] << " | " << AchBoard[2][1] << " | " << AchBoard[2][2] << " | " << AchBoard[2][3]
         << endl;
    cout << " ---|---|---|---" << endl;
    cout << "4 " << AchBoard[3][0] << " | " << AchBoard[3][1] << " | " << AchBoard[3][2] << " | " << AchBoard[3][3]
         << endl;
    cout << endl;
    cout << endl;
}

int GomokuGame::GetFull()  // 判断棋盘是否布满棋子，若是返回1
{
    int Flag = 1;
    for (int I = 0; I < NSize; I++)
    {
        for (int J = 0; J < NSize; J++)
        {
            if (AchBoard[I][J] == ' ')
            {
                Flag = 0;
                break;
            }
        }
        if (Flag == 0)
            break;
    }
    return Flag;
}

void GomokuGame::Win()  // 赢棋
{
    cout << "\n\n\t\t" << ChSort << "方获胜!\n\n";
    NWin++;
}

void GomokuGame::Lose()  // 输棋
{
    NLose++;
}

void GomokuGame::PlayTurn(void)  // 走1步棋
{
    int NRow, NCol;
    cout << "现在该 " << ChSort << " 方下棋，请输入棋盘坐标（x，y）：";
    do
    {
        cin >> NRow >> NCol;               // 输入坐标
        if (NRow > NSize || NCol > NSize)  // 判断坐标越界
        {
            cout << "输入的坐标越界，x与y的范围应小于等于" << NSize << ",请重新输入\n";
        }
        else if (AchBoard[NRow - 1][NCol - 1] != ' ')  // 判断坐标合理
        {
            cout << "棋盘(" << NRow << " ，" << NCol << ")处已有棋子，请重新输入\n";
        }
        else
        {
            AchBoard[NRow - 1][NCol - 1] = ChSort;  // 在坐标处放上棋子
            break;                                  // 退出循环
        }
    } while (1);
}

int GomokuGame::Judge()  // 判断是否棋子连成一线，若是返回1
{                        // 以下是各种可能连成一线的情况
    int Flag = 0;
    if (AchBoard[0][0] == ChSort && AchBoard[1][1] == ChSort && AchBoard[2][2] == ChSort && AchBoard[3][3] == ChSort)
        Flag = 1;
    else if (AchBoard[3][0] == ChSort && AchBoard[2][1] == ChSort && AchBoard[1][2] == ChSort &&
             AchBoard[0][3] == ChSort)
        Flag = 1;
    for (int I = 0; I < NSize; I++)
    {
        if (AchBoard[I][0] == ChSort && AchBoard[I][1] == ChSort && AchBoard[I][2] == ChSort &&
            AchBoard[I][3] == ChSort)
            Flag = 1;
        else if (AchBoard[0][I] == ChSort && AchBoard[1][I] == ChSort && AchBoard[2][I] == ChSort &&
                 AchBoard[3][I] == ChSort)
            Flag = 1;
    }
    return Flag;  // 没有连成一线则返回0
}

void GomokuGame::PrintInfo(void)  // 打印总体情况
{
    cout << ChSort << "方共计赢 " << NWin << " 局，输 " << NLose << " 局，平 " << NDraw << " 局。" << endl;
}

void PrintRule(void)  // 打印规则
{
    cout << "\t\t欢迎使用三子连珠游戏!" << endl << endl;
    cout << "\t游戏规则:" << endl;
    cout << "\t1.每1步输入要下棋的格子的x，y坐标，按Enter键\n";
    cout << "\t2.有1方首先4个棋子连成一线即判获胜\n";
    cout << "\t3.当棋子布满棋盘但仍无获胜方即为平局\n";
    cout << "\t4.X方先行\n";
    cout << "\n\n\t\t请回车键开始下棋!\n\n";
}

int JudgePlay(GomokuGame& SideX, GomokuGame& SideO)  // 每下1步要进行输赢的判断，有结果则返回1
{
    if (SideX.Judge())  // X方获胜
    {
        SideX.Win();
        SideO.Lose();
        return 1;
    }
    else if (SideO.Judge())  // O方获胜
    {
        SideO.Win();
        SideX.Lose();
        return 1;
    }
    else
        return 0;
}

void Play(GomokuGame& SideX, GomokuGame& SideO)  // 开始一局游戏
{
    while (1)
    {
        GomokuGame::PrintBoard();  // 输出棋盘

        SideX.PlayTurn();  // X方下棋

        if (JudgePlay(SideX, SideO))  // 判断输赢
            break;

        if (GomokuGame::GetFull())  // 判断是否平局
        {
            GomokuGame::Draw();
            break;
        }

        GomokuGame::PrintBoard();  // 输出棋盘

        SideO.PlayTurn();  // O方下棋

        if (JudgePlay(SideX, SideO))  // 判断输赢
            break;

        if (GomokuGame::GetFull())  // 判断是否平局
        {
            GomokuGame::Draw();
            break;
        }
    }
}

int main()
{
    GomokuGame SideX('X'), SideO('O');  // 定义两个棋子类对象，分别代表X方与O方
    PrintRule();
    cin.get();
    string StrChoice;

    do
    {
        GomokuGame::InitialBoard();  // 初始化棋盘
        Play(SideX, SideO);          // 开始下一局
        cout << "是否继续（Y/N）？";
        cin >> StrChoice;
    } while (StrChoice == "Y" || StrChoice == "y");

    SideX.PrintInfo();
    SideO.PrintInfo();
    cout << "\n\n\t欢迎再次使用三子连珠游戏!" << endl << endl;
    return 0;
}