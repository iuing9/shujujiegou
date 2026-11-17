#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define N 9
#define BLOCK 3
#define EMPTY 0

int board[N][N];
int answer[N][N];

// 合法性检查
int check(int x, int y, int num)
{
    for(int i = 0; i < N; i++)
        if(board[x][i] == num || board[i][y] == num)
            return 0;
    int bx = x / BLOCK * BLOCK;
    int by = y / BLOCK * BLOCK;
    for(int i = 0; i < BLOCK; i++)
        for(int j = 0; j < BLOCK; j++)
            if(board[bx+i][by+j] == num)
                return 0;
    return 1;
}

// DFS填充完整数独
int dfs_fill(int x, int y)
{
    if(x == N) return 1;
    int nx = y == N-1 ? x+1 : x;
    int ny = y == N-1 ? 0 : y+1;
    int arr[9] = {1,2,3,4,5,6,7,8,9};
    for(int i = 0; i < 9; i++)
    {
        int r = rand() % 9;
        int t = arr[i];
        arr[i] = arr[r];
        arr[r] = t;
    }
    for(int i = 0; i < 9; i++)
    {
        if(check(x,y,arr[i]))
        {
            board[x][y] = arr[i];
            if(dfs_fill(nx, ny)) return 1;
            board[x][y] = EMPTY;
        }
    }
    return 0;
}

// 生成数独，挖洞
void generate(int hole)
{
    memset(board, 0, sizeof(board));
    dfs_fill(0,0);
    memcpy(answer, board, sizeof(board));
    int cnt = 0;
    while(cnt < hole)
    {
        int r = rand() % N;
        int c = rand() % N;
        if(board[r][c] != EMPTY)
        {
            board[r][c] = EMPTY;
            cnt++;
        }
    }
}

// 打印盘面
void print_board()
{
    printf("-------------------------\n");
    for(int i = 0; i < N; i++)
    {
        printf("| ");
        for(int j = 0; j < N; j++)
        {
            if(board[i][j] == EMPTY) printf(". ");
            else printf("%d ", board[i][j]);
            if((j+1)%3 == 0) printf("| ");
        }
        printf("\n");
        if((i+1)%3 == 0) printf("-------------------------\n");
    }
}

// 判断是否填满
int is_finish()
{
    for(int i = 0; i < N; i++)
        for(int j = 0; j < N; j++)
            if(board[i][j] == EMPTY) return 0;
    return 1;
}

// 冲突检测
void help_check()
{
    printf("===== 冲突检测 =====\n");
    int ok = 1;
    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < N; j++)
        {
            if(board[i][j] == EMPTY) continue;
            int val = board[i][j];
            board[i][j] = EMPTY;
            if(!check(i,j,val))
            {
                printf("位置(%d,%d)数字%d冲突\n",i+1,j+1,val);
                ok = 0;
            }
            board[i][j] = val;
        }
    }
    if(ok) printf("当前无冲突\n");
}

int main()
{
    srand((unsigned)time(NULL));
    int op, hole;
    printf("===== 数独游戏 =====\n");
    printf("1.入门(挖30格)\n2.中等(挖40格)\n3.复杂(挖50格)\n");
    printf("请选择难度：");
    scanf("%d",&op);
    if(op == 1) hole = 30;
    else if(op == 2) hole = 40;
    else hole = 50;
    generate(hole);
    printf("\n游戏开始！输入格式：行 列 数字，输入 -1 0 0 检测冲突，输入 0 0 0 退出\n");
    while(1)
    {
        print_board();
        int x,y,num;
        printf("请输入：");
        scanf("%d%d%d",&x,&y,&num);
        if(x == 0 && y == 0 && num == 0) break;
        if(x == -1 && y == 0 && num == 0)
        {
            help_check();
            continue;
        }
        if(x<1 || x>9 || y<1 || y>9 || num<1 || num>9)
        {
            printf("输入非法！\n");
            continue;
        }
        x--; y--;
        if(answer[x][y] != num)
        {
            printf("数字错误！\n");
            continue;
        }
        board[x][y] = num;
        if(is_finish())
        {
            print_board();
            printf("恭喜！完成数独！\n");
            break;
        }
    }
    printf("游戏结束\n");
    return 0;
}