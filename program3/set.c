#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
// 常量：数据总个数、内存块容量、最大归并段数
#define N 200
#define A 20
#define C 300
// 内部存储：内存缓冲区，一次放一块数据
int h[A];
// 外部存储：归并段文件名表
char w[C][40];
char w2[C][40];
// I/O 计数
int nr = 0;
int nw = 0;
// 生成随机数据文件
void a(int n) {
    FILE *f = fopen("shuru.txt", "w");
    int i;
    srand((unsigned)time(NULL));
    for (i = 0; i < n; i++) {
        fprintf(f, "%d\n", 1 + rand() % 1000);
    }
    fclose(f);
    printf("随机数据: %d 个, 已写入 shuru.txt\n", n);
}
// 内部排序：快速排序
void b(int *p, int l, int r) {
    int i = l;
    int j = r;
    int x = p[l];
    if (l >= r) {
        return;
    }
    while (i < j) {
        while (i < j && p[j] >= x) {
            j--;
        }
        p[i] = p[j];
        while (i < j && p[i] <= x) {
            i++;
        }
        p[j] = p[i];
    }
    p[i] = x;
    b(p, l, i - 1);
    b(p, i + 1, r);
}
// 生成初始归并段
int c(void) {
    FILE *f = fopen("shuru.txt", "r");
    FILE *g;
    int i = 0;
    int k = 0;
    int x;
    int j;
    while (fscanf(f, "%d", &x) == 1) {
        h[i] = x;
        i++;
        nr++;
        if (i == A) {
            b(h, 0, i - 1);
            sprintf(w[k], "run%d.txt", k);
            g = fopen(w[k], "w");
            for (j = 0; j < i; j++) {
                fprintf(g, "%d\n", h[j]);
                nw++;
            }
            fclose(g);
            k++;
            i = 0;
        }
    }
    if (i > 0) {
        b(h, 0, i - 1);
        sprintf(w[k], "run%d.txt", k);
        g = fopen(w[k], "w");
        for (j = 0; j < i; j++) {
            fprintf(g, "%d\n", h[j]);
            nw++;
        }
        fclose(g);
        k++;
    }
    fclose(f);
    return k;
}
// 合并到新文件
void d(char *s1, char *s2, char *s3) {
    FILE *p = fopen(s1, "r");
    FILE *q = NULL;
    FILE *o = fopen(s3, "w");
    int x;
    int y;
    int k1;
    int k2 = 0;
    if (s2 != NULL) {
        q = fopen(s2, "r");
    }
    k1 = (fscanf(p, "%d", &x) == 1);
    if (k1) {
        nr++;
    }
    if (q != NULL) {
        k2 = (fscanf(q, "%d", &y) == 1);
        if (k2) {
            nr++;
        }
    }
    while (k1 && k2) {
        if (x <= y) {
            fprintf(o, "%d\n", x);
            nw++;
            k1 = (fscanf(p, "%d", &x) == 1);
            if (k1) {
                nr++;
            }
        } else {
            fprintf(o, "%d\n", y);
            nw++;
            k2 = (fscanf(q, "%d", &y) == 1);
            if (k2) {
                nr++;
            }
        }
    }
    while (k1) {
        fprintf(o, "%d\n", x);
        nw++;
        k1 = (fscanf(p, "%d", &x) == 1);
        if (k1) {
            nr++;
        }
    }
    while (k2) {
        fprintf(o, "%d\n", y);
        nw++;
        k2 = (fscanf(q, "%d", &y) == 1);
        if (k2) {
            nr++;
        }
    }
    fclose(p);
    if (q != NULL) {
        fclose(q);
    }
    fclose(o);
}
// 两两配对
int e(int r, int t) {
    int i;
    int k = 0;
    for (i = 0; i < r; i += 2) {
        sprintf(w2[k], "m%d_%d.txt", t, k);
        if (i + 1 < r) {
            d(w[i], w[i + 1], w2[k]);
        } else {
            d(w[i], NULL, w2[k]);
        }
        k++;
    }
    for (i = 0; i < r; i++) {
        remove(w[i]);
    }
    for (i = 0; i < k; i++) {
        strcpy(w[i], w2[i]);
    }
    return k;
}
// 外部排序主流程
void f(void) {
    int r;
    int t = 0;
    r = c();
    printf("初始归并段: %d 个\n", r);
    while (r > 1) {
        r = e(r, t);
        t++;
        printf("第%d趟归并后: %d 个段\n", t, r);
    }
    remove("jieguo.txt");
    rename(w[0], "jieguo.txt");
    printf("归并趟数: %d, 结果已写入 jieguo.txt\n", t);
}
// 检查结果文件
void g(void) {
    FILE *f = fopen("jieguo.txt", "r");
    int x;
    int y = 0;
    int n = 0;
    int ok = 1;
    printf("前10个: ");
    while (fscanf(f, "%d", &x) == 1) {
        if (n > 0 && x < y) {
            ok = 0;
        }
        y = x;
        if (n < 10) {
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
int main(void) {
    SetConsoleOutputCP(65001);
    printf("外部排序: 数据%d个, 内存块%d个\n", N, A);
    a(N);
    f();
    g();
    printf("I/O 统计: 读 %d 次, 写 %d 次\n", nr, nw);
    return 0;
}