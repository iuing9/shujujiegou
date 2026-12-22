#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#define N 200
#define A 20
#define C 300
int h[A], nr = 0, nw = 0;
char w[C][40], w2[C][40];
// 生成随机数据文件
void input(int n)
{
    FILE *fp = fopen("shuru.txt", "w");
    int i;
    srand((unsigned)time(NULL));
    for (i = 0; i < n; i++)
    {
        fprintf(fp, "%d\n", 1 + rand() % 1000);
    }
    fclose(fp);
    printf("随机数据: %d 个, 已写入 shuru.txt\n", n);
}
// 内部排序：快速排序
void quickSort(int *arr, int left, int right)
{
    int i = left, j = right, pivot = arr[left];
    if (left >= right)
    {
        return;
    }
    while (i < j)
    {
        while (i < j && arr[j] >= pivot)
        {
            j--;
        }
        arr[i] = arr[j];
        while (i < j && arr[i] <= pivot)
        {
            i++;
        }
        arr[j] = arr[i];
    }
    arr[i] = pivot;
    quickSort(arr, left, i - 1);
    quickSort(arr, i + 1, right);
}
// 生成初始归并段
int create(void)
{
    FILE *fp = fopen("shuru.txt", "r");
    FILE *g;
    int i = 0, k = 0, val, j;
    while (fscanf(fp, "%d", &val) == 1)
    {
        h[i] = val;
        i++;
        nr++;
        if (i == A)
        {
            quickSort(h, 0, i - 1);
            sprintf(w[k], "run%d.txt", k);
            g = fopen(w[k], "w");
            for (j = 0; j < i; j++)
            {
                fprintf(g, "%d\n", h[j]);
                nw++;
            }
            fclose(g);
            k++;
            i = 0;
        }
    }
    if (i > 0)
    {
        quickSort(h, 0, i - 1);
        sprintf(w[k], "run%d.txt", k);
        g = fopen(w[k], "w");
        for (j = 0; j < i; j++)
        {
            fprintf(g, "%d\n", h[j]);
            nw++;
        }
        fclose(g);
        k++;
    }
    fclose(fp);
    return k;
}
// 合并到新文件
void hebing(char *s1, char *s2, char *s3)
{
    FILE *p = fopen(s1, "r");
    FILE *q = NULL;
    FILE *o = fopen(s3, "w");
    int x, y, k1, k2;
    q = fopen(s2, "r");
    k1 = (fscanf(p, "%d", &x) == 1);
    nr++;
    k2 = (fscanf(q, "%d", &y) == 1);
    nr++;
    while (k1 && k2)
    {
        if (x <= y)
        {
            fprintf(o, "%d\n", x);
            nw++;
            k1 = (fscanf(p, "%d", &x) == 1);
            nr++;
        }
        else
        {
            fprintf(o, "%d\n", y);
            nw++;
            k2 = (fscanf(q, "%d", &y) == 1);
            nr++;
        }
    }
    while (k1)
    {
        fprintf(o, "%d\n", x);
        nw++;
        k1 = (fscanf(p, "%d", &x) == 1);
        nr++;
    }
    while (k2)
    {
        fprintf(o, "%d\n", y);
        nw++;
        k2 = (fscanf(q, "%d", &y) == 1);
        nr++;
    }
    fclose(p);
    fclose(q);
    fclose(o);
}
// 两两配对
int peidui(int r, int t)
{
    int i, k = 0;
    for (i = 0; i < r; i += 2)
    {
        sprintf(w2[k], "m%d_%d.txt", t, k);
        if (i + 1 < r)
        {
            hebing(w[i], w[i + 1], w2[k]);
        }
        else
        {
            if (rename(w[i], w2[k]) != 0)
            {
                printf("rename 失败: %s -> %s\n", w[i], w2[k]);
            }
        }
        k++;
    }
    for (i = 0; i < r; i++)
    {
        remove(w[i]);
    }
    for (i = 0; i < k; i++)
    {
        strcpy(w[i], w2[i]);
    }
    return k;
}
// 外部排序主流程
void externalSort(void)
{
    int r, t = 0;
    r = create();
    printf("初始归并段: %d 个\n", r);
    while (r > 1)
    {
        r = peidui(r, t);
        t++;
        printf("第%d趟归并后: %d 个段\n", t, r);
    }
    remove("jieguo.txt");
    rename(w[0], "jieguo.txt");
    printf("归并趟数: %d, 结果已写入 jieguo.txt\n", t);
}
// 检查结果文件
void checkResult(void)
{
    FILE *f = fopen("jieguo.txt", "r");
    int x, y = 0, n = 0, ok = 1;
    printf("前10个: ");
    while (fscanf(f, "%d", &x) == 1)
    {
        if (n > 0 && x < y)
        {
            ok = 0;
        }
        y = x;
        if (n < 10)
        {
            printf("%d ", x);
        }
        n++;
    }
    printf("\n");
    fclose(f);
    printf("结果个数: %d\n", n);
    printf("是否升序: %s\n", ok ? "是" : "否");
}
// 主函数
int main(void)
{
    SetConsoleOutputCP(65001);
    printf("外部排序: 数据%d个, 内存块%d个\n", N, A);
    create();
    externalSort();
    checkResult();
    printf("I/O 统计: 读 %d 次, 写 %d 次\n", nr, nw);
    return 0;
}