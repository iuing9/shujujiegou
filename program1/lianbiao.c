#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <locale.h>
#define ZICHANG 32
typedef struct Jiedian {
    char shuju[ZICHANG];
    struct Jiedian *xia;
} Jiedian;
typedef struct {
    Jiedian *tou;
    int geshu;
} Lianbiao;
void chushihua(Lianbiao *s);
void qingkong(Lianbiao *s);
int tianjia(Lianbiao *s, char *v);
void shanchu(Lianbiao *s, char *v);
void bingji(Lianbiao *a, Lianbiao *b, Lianbiao *r);
void jiaoji(Lianbiao *a, Lianbiao *b, Lianbiao *r);
void chaji(Lianbiao *a, Lianbiao *b, Lianbiao *r);
int ziji(Lianbiao *a, Lianbiao *b);
int baohan(Lianbiao *s, char *v);
int daxiao(Lianbiao *s);
void dayin(Lianbiao *s);
void ceshi(void);
void chushihua(Lianbiao *s) {
    s->tou = NULL;
    s->geshu = 0;
}
void qingkong(Lianbiao *s) {
    Jiedian *p = s->tou, *q;
    while (p != NULL) {
        q = p;
        p = p->xia;
        free(q);
    }
    s->tou = NULL;
    s->geshu = 0;
}
int tianjia(Lianbiao *s, char *v) {
    if (baohan(s, v)) return 0;
    Jiedian *p = (Jiedian *)malloc(sizeof(Jiedian));
    strcpy(p->shuju, v);
    p->xia = s->tou;
    s->tou = p;
    s->geshu++;
    return 1;
}
void shanchu(Lianbiao *s, char *v) {
    Jiedian *p = s->tou, *pr = NULL;
    while (p != NULL) {
        if (strcmp(p->shuju, v) == 0) break;
        pr = p;
        p = p->xia;
    }
    if (p == NULL) return;
    if (pr == NULL) {
        s->tou = p->xia;
    } else {
        pr->xia = p->xia;
    }
    free(p);
    s->geshu--;
}
void bingji(Lianbiao *a, Lianbiao *b, Lianbiao *r) {
    chushihua(r);
    Jiedian *p = a->tou;
    while (p != NULL) {
        tianjia(r, p->shuju);
        p = p->xia;
    }
    p = b->tou;
    while (p != NULL) {
        tianjia(r, p->shuju);
        p = p->xia;
    }
}
void jiaoji(Lianbiao *a, Lianbiao *b, Lianbiao *r) {
    chushihua(r);
    Jiedian *p = a->tou;
    while (p != NULL) {
        if (baohan(b, p->shuju)) {
            tianjia(r, p->shuju);
        }
        p = p->xia;
    }
}
void chaji(Lianbiao *a, Lianbiao *b, Lianbiao *r) {
    chushihua(r);
    Jiedian *p = a->tou;
    while (p != NULL) {
        if (!baohan(b, p->shuju)) {
            tianjia(r, p->shuju);
        }
        p = p->xia;
    }
}
int ziji(Lianbiao *a, Lianbiao *b) {
    Jiedian *p = a->tou;
    while (p != NULL) {
        if (!baohan(b, p->shuju)) {
            return 0;
        }
        p = p->xia;
    }
    return 1;
}
int baohan(Lianbiao *s, char *v) {
    Jiedian *p = s->tou;
    while (p != NULL) {
        if (strcmp(p->shuju, v) == 0) {
            return 1;
        }
        p = p->xia;
    }
    return 0;
}
int daxiao(Lianbiao *s) {
    return s->geshu;
}
void dayin(Lianbiao *s) {
    printf("{ ");
    Jiedian *p = s->tou;
    while (p != NULL) {
        printf("\"%s\" ", p->shuju);
        p = p->xia;
    }
    printf("}\n");
}
void ceshi(void) {
    Lianbiao l1, l2, r, k1, k2;
    char v[ZICHANG];
    Jiedian *p;
    int x;
    chushihua(&l1);
    chushihua(&l2);
    printf("链表实现测试:\n");
    while (1) {
        printf("请选择要添加元素的集合(1-l1 2-l2 0-不添加): ");
        scanf("%d", &x);
        if (x == 0) break;
        if (x == 1 || x == 2) {
            printf("请依次输入元素，输入 end 结束:\n");
            while (1) {
                scanf("%s", v);
                if (strcmp(v, "end") == 0) break;
                if (x == 1) {
                    tianjia(&l1, v);
                } else {
                    tianjia(&l2, v);
                }
            }
        } else {
            printf("输入无效，请重新选择\n");
        }
    }
    printf("\n操作结果:\n");
    printf("l1: "); dayin(&l1);
    printf("l2: "); dayin(&l2);
    printf("l1 的元素个数: %d, l2 的元素个数: %d\n", daxiao(&l1), daxiao(&l2));
    chushihua(&k1);
    chushihua(&k2);
    p = l1.tou;
    while (p != NULL) {
        tianjia(&k1, p->shuju);
        p = p->xia;
    }
    p = l2.tou;
    while (p != NULL) {
        tianjia(&k2, p->shuju);
        p = p->xia;
    }
    qingkong(&k1);
    qingkong(&k2);
    printf("清空后 l1 的元素个数: %d, l2 的元素个数: %d\n", daxiao(&k1), daxiao(&k2));
    printf("请输入要判定的元素: ");
    scanf("%s", v);
    printf("%s 是否在 l1 中: %s\n", v, baohan(&l1, v) ? "是" : "否");
    printf("%s 是否在 l2 中: %s\n", v, baohan(&l2, v) ? "是" : "否");
    bingji(&l1, &l2, &r);
    printf("并集: "); dayin(&r);
    jiaoji(&l1, &l2, &r);
    printf("交集: "); dayin(&r);
    chaji(&l1, &l2, &r);
    printf("l1 减 l2: "); dayin(&r);
    printf("l1 是否是 l2 的子集: %s\n", ziji(&l1, &l2) ? "是" : "否");
    while (1) {
        printf("请选择要删除元素的集合(1-l1 2-l2 0-不删除): ");
        scanf("%d", &x);
        if (x == 0) break;
        if (x == 1 || x == 2) {
            printf("请输入要删除的元素: ");
            scanf("%s", v);
            if (x == 1) {
                shanchu(&l1, v);
                printf("删除 %s 后 l1: ", v); dayin(&l1);
            } else {
                shanchu(&l2, v);
                printf("删除 %s 后 l2: ", v); dayin(&l2);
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