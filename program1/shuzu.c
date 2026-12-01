#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <locale.h>
#define ZICHANG 32
#define SZMAX 100
typedef struct {
    char shuju[SZMAX][ZICHANG];
    int geshu;
} Shuzu;
void chushihua(Shuzu *s);
void qingkong(Shuzu *s);
int tianjia(Shuzu *s, char *v);
void shanchu(Shuzu *s, char *v);
void bingji(Shuzu *a, Shuzu *b, Shuzu *r);
void jiaoji(Shuzu *a, Shuzu *b, Shuzu *r);
void chaji(Shuzu *a, Shuzu *b, Shuzu *r);
int ziji(Shuzu *a, Shuzu *b);
int baohan(Shuzu *s, char *v);
int daxiao(Shuzu *s);
void dayin(Shuzu *s);
void ceshi(void);
void chushihua(Shuzu *s) {
    s->geshu = 0;
}
void qingkong(Shuzu *s) {
    s->geshu = 0;
}
int tianjia(Shuzu *s, char *v) {
    if (baohan(s, v) || s->geshu >= SZMAX) {
        return 0;
    }
    strcpy(s->shuju[s->geshu], v);
    s->geshu++;
    return 1;
}
void shanchu(Shuzu *s, char *v) {
    int i;
    for (i = 0; i < s->geshu; i++) {
        if (strcmp(s->shuju[i], v) == 0) {
            break;
        }
    }
    if (i >= s->geshu) return;
    for (int j = i; j < s->geshu - 1; j++) {
        strcpy(s->shuju[j], s->shuju[j+1]);
    }
    s->geshu--;
}
void bingji(Shuzu *a, Shuzu *b, Shuzu *r) {
    chushihua(r);
    for (int i = 0; i < a->geshu; i++) {
        tianjia(r, a->shuju[i]);
    }
    for (int i = 0; i < b->geshu; i++) {
        tianjia(r, b->shuju[i]);
    }
}
void jiaoji(Shuzu *a, Shuzu *b, Shuzu *r) {
    chushihua(r);
    for (int i = 0; i < a->geshu; i++) {
        if (baohan(b, a->shuju[i])) {
            tianjia(r, a->shuju[i]);
        }
    }
}
void chaji(Shuzu *a, Shuzu *b, Shuzu *r) {
    chushihua(r);
    for (int i = 0; i < a->geshu; i++) {
        if (!baohan(b, a->shuju[i])) {
            tianjia(r, a->shuju[i]);
        }
    }
}
int ziji(Shuzu *a, Shuzu *b) {
    for (int i = 0; i < a->geshu; i++) {
        if (!baohan(b, a->shuju[i])) {
            return 0;
        }
    }
    return 1;
}
int baohan(Shuzu *s, char *v) {
    for (int i = 0; i < s->geshu; i++) {
        if (strcmp(s->shuju[i], v) == 0) {
            return 1;
        }
    }
    return 0;
}
int daxiao(Shuzu *s) {
    return s->geshu;
}
void dayin(Shuzu *s) {
    printf("{ ");
    for (int i = 0; i < s->geshu; i++) {
        printf("\"%s\" ", s->shuju[i]);
    }
    printf("}\n");
}
void ceshi(void) {
    Shuzu a, b, r, ka, kb;
    char v[ZICHANG];
    int x;
    chushihua(&a);
    chushihua(&b);
    printf("数组实现测试:\n");
    while (1) {
        printf("请选择要添加元素的集合(1-a 2-b 0-不添加): ");
        scanf("%d", &x);
        if (x == 0) break;
        if (x == 1 || x == 2) {
            printf("请依次输入元素，输入 end 结束:\n");
            while (1) {
                scanf("%s", v);
                if (strcmp(v, "end") == 0) break;
                if (x == 1) {
                    tianjia(&a, v);
                } else {
                    tianjia(&b, v);
                }
            }
        } else {
            printf("输入无效，请重新选择\n");
        }
    }
    printf("\n操作结果:\n");
    printf("a: "); dayin(&a);
    printf("b: "); dayin(&b);
    printf("a 的元素个数: %d, b 的元素个数: %d\n", daxiao(&a), daxiao(&b));
    ka = a;
    kb = b;
    qingkong(&ka);
    qingkong(&kb);
    printf("清空后 a 的元素个数: %d, b 的元素个数: %d\n", daxiao(&ka), daxiao(&kb));
    printf("请输入要判定的元素: ");
    scanf("%s", v);
    printf("%s 是否在 a 中: %s\n", v, baohan(&a, v) ? "是" : "否");
    printf("%s 是否在 b 中: %s\n", v, baohan(&b, v) ? "是" : "否");
    bingji(&a, &b, &r);
    printf("并集: "); dayin(&r);
    jiaoji(&a, &b, &r);
    printf("交集: "); dayin(&r);
    chaji(&a, &b, &r);
    printf("a 减 b: "); dayin(&r);
    chaji(&b, &a, &r);
    printf("b 减 a: "); dayin(&r);
    printf("a 是否是 b 的子集: %s\n", ziji(&a, &b) ? "是" : "否");
    while (1) {
        printf("请选择要删除元素的集合(1-a 2-b 0-不删除): ");
        scanf("%d", &x);
        if (x == 0) break;
        if (x == 1 || x == 2) {
            printf("请输入要删除的元素: ");
            scanf("%s", v);
            if (x == 1) {
                shanchu(&a, v);
                printf("删除 %s 后 a: ", v); dayin(&a);
            } else {
                shanchu(&b, v);
                printf("删除 %s 后 b: ", v); dayin(&b);
            }
        } else {
            printf("输入无效，请重新选择\n");
        }
    }
}
int main() {
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF8");
    ceshi();
    return 0;
}