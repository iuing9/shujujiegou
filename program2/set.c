#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>
#define A 1024
#define B 128
#define C (A * 8)
// 单词链表节点
typedef struct Node
{
    char s[B];
    struct Node *next;
} Node;
// 排版配置：x缩进、y页长（每页行数）、z页宽（每行最多字符）
typedef struct b
{
    int x;
    int y;
    int z;
} b;
// 创建链表节点，存入一个单词
Node *create(char *v)
{
    Node *p = (Node *)malloc(sizeof(Node));
    strcpy(p->s, v);
    p->next = NULL;
    return p;
}
// 释放整条单词链表内存
void freeNode(Node *p)
{
    Node *q;
    while (p)
    {
        q = p;
        p = p->next;
        free(q);
    }
}
// 文本预处理：压缩连续空格，多个空行转为两个换行作为段落分隔标记
void chuli(char *v, char *w)
{
    int i = 0, j = 0;
    int x = 1;
    int y = 0;
    while (v[i] != '\0')
    {
        if (v[i] == '\r')
        {
            i++;
        }
        else if (v[i] == '\n')
        {
            y++;
            i++;
        }
        else
        {
            if (y >= 2)
            {
                while (j > 0 && w[j - 1] == ' ')
                    j--;
                w[j++] = '\n';
                w[j++] = '\n';
            }
            else if (y == 1)
            {
                if (!x)
                {
                    w[j++] = ' ';
                    x = 1;
                }
            }
            y = 0;
            w[j++] = v[i];
            x = 0;
            i++;
        }
    }
    w[j] = '\0';
}
// 按照段落标记"\n\n"切分文本，一段存入一个数组元素，返回段落总数
int split(char *v, char w[][A], int q)
{
    int i = 0;
    char *p = v;
    char *r = strstr(v, "\n\n");
    int k;
    while (r != NULL && i < q)
    {
        k = r - p;
        strncpy(w[i], p, k);
        w[i][k] = '\0';
        i++;
        p = r + 2;
        r = strstr(p, "\n\n");
    }
    strncpy(w[i], p, A - 1);
    w[i][A - 1] = '\0';
    i++;
    return i;
}
// 将一段文字拆分为单词，构建单词链表返回
Node *g(char *v)
{
    Node *p = NULL, *q = NULL;
    char z[B];
    int i = 0;
    while (*v != '\0')
    {
        if (isspace((unsigned char)*v))
        {
            if (i > 0)
            {
                z[i] = '\0';
                Node *r = create(z);
                if (p == NULL)
                    p = r;
                else
                    q->next = r;
                q = r;
                i = 0;
            }
            v++;
        }
        else
        {
            z[i++] = *v;
            v++;
        }
    }
    if (i > 0)
    {
        z[i] = '\0';
        Node *r = create(z);
        if (p == NULL)
            p = r;
        else
            q->next = r;
        q = r;
    }
    return p;
}
// 分页判断
void check(int *p, int *q, b r)
{
    if (*p >= r.y)
    {
        (*q)++;
        printf("第%d页:\n", *q);
        *p = 0;
    }
}
// 单个段落排版：首行缩进，单词不跨行，左对齐输出段落
void print(Node *p, b r, int *q, int *s)
{
    int i, j, w;
    check(q, s, r);
    for (j = 0; j < r.x; j++)
        putchar(' ');
    i = r.x;
    int k = 1;
    while (p != NULL)
    {
        w = strlen(p->s);
        if (!k && i + 1 + w > r.z)
        {
            putchar('\n');
            (*q)++;
            check(q, s, r);
            i = 0;
            k = 1;
        }
        if (!k)
        {
            putchar(' ');
            i++;
        }
        printf("%s", p->s);
        i += w;
        k = 0;
        p = p->next;
    }
    putchar('\n');
    (*q)++;
}
// 总排版
void layout(char *v, b r)
{
    char w[C];
    char x[64][A];
    int i, j;
    int p = 0;
    int q = 1;
    chuli(v, w);
    j = split(w, x, 64);
    printf("第%d页:\n", q);
    for (i = 0; i < j; i++)
    {
        if (i > 0)
        {
            putchar('\n');
            p++;
            check(&p, &q, r);
        }
        Node *s = g(x[i]);
        print(s, r, &p, &q);
        freeNode(s);
    }
}
// 读取文件内容到缓冲区，返回读到的长度
int read(char *v, int q)
{
    char z[256];
    FILE *r;
    char w[A];
    int p = 0;
    int k;
    printf("请输入文件名: ");
    scanf("%s", z);
    r = fopen(z, "r");
    while (fgets(w, sizeof(w), r) != NULL)
    {
        k = strlen(w);
        strcpy(v + p, w);
        p += k;
    }
    fclose(r);
    v[p] = '\0';
    return p;
}
// 主函数
int main()
{
    SetConsoleOutputCP(65001);
    b r = {4, 30, 80};
    char v[C];
    printf("排版参数: 缩进%d, 页长%d, 页宽%d\n\n", r.x, r.y, r.z);
    read(v, C);
    layout(v, r);
    return 0;
}