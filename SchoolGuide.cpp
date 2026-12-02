/***********************************
 * @author: YuZhangWang
 * @date: 2021/9/3 16:42
 * @link: https://www.yuzhang.wang/
 ***********************************/

#include <iostream>
#include <cstring>
#include <cstdlib>

using namespace std;
// 存储最短路径值
int ShortestPathvalue[32][32] = {0};
// 存储具体路径
int ShortestPathmatrix[32][32] = {0};
// 地点信息
char MapName[32][50] = {"行政楼", "实验楼D", "教学楼A",  "篮球场",   "足球场",   "A4",       "实验楼C",      "教学楼B",
                        "A2",     "A6",      "计算机系", "苏果超市", "果曼优品", "实验楼A",  "教学楼C",      "图书馆",
                        "一食堂", "D2",      "D8",       "C4",       "中国联通", "羽毛球场", "网球场",       "B5",
                        "B7",     "D4",      "D6",       "C8",       "C6",       "三食堂",   "一鸣真鲜奶吧", "B11"};
// 距离信息,_distance[0][1] = 50;代表从下标为0到下表为1地点距离为50
int Distance[32][32] = {0};
// 边表结点
typedef struct EdgeNode
{
    // 顶点对应的下标
    int Adjvex;
    // 权值
    int Weight;
    // 指向下一个邻接点
    struct EdgeNode* Next;
} EdgeNode;

// 顶点表结点
typedef struct VertexNode
{
    // 顶点数据
    char Data[50];
    // 边表头指针
    EdgeNode* Firstedge;
} VertexNode, AdjList[100];

// 集合
typedef struct
{
    AdjList AdjList;
    // 顶点数和边数
    int NumVertexes, NumEdges;
} GraphAdjList;

class AdjacencyList
{
public:
    void ShowALGraph(GraphAdjList* G);

    void Test();

    // 初始化地图
    void InitMap(GraphAdjList* G);

    // 创建地图
    void CreateALGraph(GraphAdjList* G);

    // 计算各个顶点之间最短路径
    void ShortestPathFloyd(GraphAdjList* G, int P[32][32], int D[32][32]);

    // 输出路径长度和具体路径
    void ShowShortestResult(int OriginPos, int EndPos);
};

// 创建地图
void AdjacencyList::CreateALGraph(GraphAdjList* G)
{
    EdgeNode* E;
    // 读入顶点信息，建立顶点表
    for (int I = 0; I < G->NumVertexes; I++)
    {
        // 读入顶点信息
        strcpy(G->AdjList[I].Data, MapName[I]);
        // 将边表置为空表
        G->AdjList[I].Firstedge = NULL;
    }
    // 建立边表（头插法）
    for (int I = 0; I < G->NumVertexes; I++)
    {
        for (int J = 0; J < I; J++)
        {
            int Temp;
            if (Distance[I][J] != 0 || Distance[J][I] != 0)
            {
                if (Distance[I][J] != 0)
                {
                    Temp = Distance[I][J];
                    Distance[J][I] = Distance[I][J];
                }
                else
                {
                    Temp = Distance[J][I];
                    Distance[I][J] = Distance[J][I];
                }
                E = new EdgeNode;
                E->Adjvex = J;
                E->Next = G->AdjList[I].Firstedge;
                E->Weight = Temp;
                G->AdjList[I].Firstedge = E;

                E = new EdgeNode;

                E->Adjvex = I;
                E->Next = G->AdjList[J].Firstedge;
                E->Weight = Temp;
                G->AdjList[J].Firstedge = E;
            }
        }
    }
}

void AdjacencyList::Test()
{
    cout << "ALL IS OK." << endl;
}

void AdjacencyList::ShowALGraph(GraphAdjList* G)
{
    for (int I = 0; I < G->NumVertexes; I++)
    {
        cout << "顶点" << I << ": " << G->AdjList[I].Data << "--firstedge--";
        EdgeNode* P = new EdgeNode;
        P = G->AdjList[I].Firstedge;
        while (P)
        {
            cout << P->Adjvex << "--Weight: " << P->Weight << "--Next--";
            P = P->Next;
        }
        cout << "--NULL" << endl;
    }
}

// 初始化地图基本数据
void AdjacencyList::InitMap(GraphAdjList* G)
{
    // 输入顶点数和边数
    G->NumVertexes = 32;
    G->NumEdges = 59;
    Distance[0][2] = 60;

    Distance[1][2] = 190;
    Distance[1][7] = 210;
    Distance[1][6] = 70;

    Distance[2][7] = 80;
    Distance[2][16] = 320;
    Distance[2][3] = 120;

    Distance[3][7] = 100;
    Distance[3][14] = 170;
    Distance[3][4] = 80;

    Distance[4][11] = 180;
    Distance[4][8] = 90;
    Distance[4][5] = 140;

    Distance[5][9] = 70;

    Distance[6][7] = 220;
    Distance[6][10] = 50;

    Distance[7][10] = 210;
    Distance[7][14] = 90;
    Distance[7][16] = 260;

    Distance[8][11] = 110;
    Distance[8][9] = 60;

    Distance[9][11] = 110;

    Distance[10][17] = 190;
    Distance[10][13] = 50;

    Distance[11][16] = 80;
    Distance[11][12] = 90;

    Distance[12][16] = 100;

    Distance[13][17] = 160;
    Distance[13][18] = 170;
    Distance[13][15] = 120;
    Distance[13][14] = 190;

    Distance[14][15] = 80;
    Distance[14][16] = 210;

    Distance[15][18] = 140;
    Distance[15][20] = 200;
    Distance[15][21] = 170;

    Distance[16][21] = 200;
    Distance[16][23] = 80;

    Distance[17][25] = 60;
    Distance[17][18] = 70;

    Distance[18][26] = 70;
    Distance[18][19] = 120;

    Distance[19][20] = 60;

    Distance[20][21] = 100;
    Distance[20][22] = 110;
    Distance[20][27] = 130;
    Distance[20][28] = 120;

    Distance[21][22] = 90;

    Distance[22][29] = 120;
    Distance[22][30] = 110;
    Distance[22][24] = 110;

    Distance[23][24] = 80;

    Distance[24][30] = 40;

    Distance[25][26] = 80;

    Distance[26][27] = 80;

    Distance[28][29] = 80;

    Distance[29][31] = 180;
    Distance[29][30] = 100;

    Distance[30][31] = 100;
}

void AdjacencyList::ShortestPathFloyd(GraphAdjList* G, int P[32][32], int D[32][32])
{
    // 初始化D与P
    for (int V = 0; V < G->NumVertexes; ++V)
    {
        for (int W = 0; W < G->NumVertexes; ++W)
        {
            if (Distance[V][W] == 0 && V != W)
            {
                Distance[V][W] = 10000;
            }
            D[V][W] = Distance[V][W];
            P[V][W] = W;
        }
    }
    for (int K = 0; K < G->NumVertexes; ++K)
    {
        for (int V = 0; V < G->NumVertexes; ++V)
        {
            for (int W = 0; W < G->NumVertexes; ++W)
            {
                if (D[V][W] > D[V][K] + D[K][W])
                {
                    D[V][W] = D[V][K] + D[K][W];
                    P[V][W] = P[V][K];
                }
            }
        }
    }
}

void AdjacencyList::ShowShortestResult(int OriginPos, int EndPos)
{
    int Temp;
    cout << "地点" << MapName[OriginPos] << "到地点" << MapName[EndPos] << "最短距离为"
         << ShortestPathvalue[OriginPos][EndPos] << endl;
    Temp = ShortestPathmatrix[OriginPos][EndPos];
    cout << "具体路径为：" << MapName[OriginPos] << "——>";
    while (Temp != EndPos)
    {
        cout << MapName[Temp] << "——>";
        Temp = ShortestPathmatrix[Temp][EndPos];
    }
    cout << MapName[EndPos] << endl;
}

int main()
{
    AdjacencyList AdjacencyList;
    int OriginPos, EndPos;
    GraphAdjList* GA = new GraphAdjList;
    AdjacencyList.Test();
    AdjacencyList.InitMap(GA);
    AdjacencyList.CreateALGraph(GA);
    AdjacencyList.ShortestPathFloyd(GA, ShortestPathmatrix, ShortestPathvalue);
    cout << "地图所有数据已经初始化完成,地图图像已显示" << endl;
    while (1)
    {
        cout << "请按照图片选择你想去的地方，输入起始点和目的地的序号，以空格间隔。" << endl;
        cout << "标准格式 ：0 1关闭图片，回车" << endl;
        cout << "若输入已完成，请关闭图片。再按下回车键，即可显示路径。" << endl;
        system("mspaint SchoolMap.png");
        cin >> OriginPos >> EndPos;
        AdjacencyList.ShowShortestResult(OriginPos, EndPos);
    }
    return 0;
}
