#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <locale.h>
#define ZICHANG 32
// 链表节点
typedef struct Jiedian {
    char shuju[ZICHANG];
    struct Jiedian *xia;
} Jiedian;
// 集合链表封装
typedef struct {
    Jiedian *tou;
    int geshu;
} Lianbiao;
// 初始化集合
void chushihua(Lianbiao *s) {
    s->tou = NULL;
    s->geshu = 0;
}
// 清空释放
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
// 添加元素
int tianjia(Lianbiao *s, char *v) {
    if (baohan(s, v)) return 0;
    Jiedian *p = (Jiedian *)malloc(sizeof(Jiedian));
    strcpy(p->shuju, v);
    p->xia = s->tou;
    s->tou = p;
    s->geshu++;
    return 1;
}
// 删除元素
void shanchu(Lianbiao *s, char *v) {
    Jiedian *p = s->tou, *pr = NULL;
    while (p && strcmp(p->shuju, v)) {
        pr = p;
        p = p->xia;
    }
    if (!p) return;
    pr ? (pr->xia = p->xia) : (s->tou = p->xia);
    free(p);
    s->geshu--;
}
// 并集
void bingji(Lianbiao *a, Lianbiao *b, Lianbiao *r) {
    chushihua(r);
    for (Jiedian *p = a->tou; p; p = p->xia) tianjia(r, p->shuju);
    for (Jiedian *p = b->tou; p; p = p->xia) tianjia(r, p->shuju);
}
// 交集
void jiaoji(Lianbiao *a, Lianbiao *b, Lianbiao *r) {
    chushihua(r);
    for (Jiedian *p = a->tou; p; p = p->xia)
        if (baohan(b, p->shuju)) tianjia(r, p->shuju);
}
// 差集 a-b
void chaji(Lianbiao *a, Lianbiao *b, Lianbiao *r) {
    chushihua(r);
    for (Jiedian *p = a->tou; p; p = p->xia)
        if (!baohan(b, p->shuju)) tianjia(r, p->shuju);
}
// 判断子集
int ziji(Lianbiao *a, Lianbiao *b) {
    for (Jiedian *p = a->tou; p; p = p->xia)
        if (!baohan(b, p->shuju)) return 0;
    return 1;
}
// 判断是否包含
int baohan(Lianbiao *s, char *v) {
    for (Jiedian *p = s->tou; p; p = p->xia)
        if (strcmp(p->shuju, v) == 0) return 1;
    return 0;
}
// 获取元素个数
int daxiao(Lianbiao *s) {
    return s->geshu;
}
// 打印集合
void dayin(Lianbiao *s) {
    printf("{ ");
    for (Jiedian *p = s->tou; p; p = p->xia) printf("\"%s\" ", p->shuju);
    printf("}\n");
}
// 测试入口
void ceshi(void) {
    Lianbiao l1, l2, r, k1, k2;
    char v[ZICHANG];
    int x;
    chushihua(&l1); chushihua(&l2);
    printf("集合链表测试：\n");
    while (1) {
        printf("选集合添加：1-l1 2-l2 0-结束添加：");
        scanf("%d", &x);
        if (x == 0) break;
        if (x == 1 || x == 2) {
            printf("输入元素，end 停止：\n");
            while (scanf("%s", v), strcmp(v, "end"))
                x == 1 ? tianjia(&l1, v) : tianjia(&l2, v);
        } else printf("无效输入\n");
    }
    printf("\nl1: "); dayin(&l1);
    printf("l2: "); dayin(&l2);
    printf("l1大小：%d，l2大小：%d\n", daxiao(&l1), daxiao(&l2));
    chushihua(&k1); chushihua(&k2);
    for (Jiedian *p = l1.tou; p; p = p->xia) tianjia(&k1, p->shuju);
    for (Jiedian *p = l2.tou; p; p = p->xia) tianjia(&k2, p->shuju);
    qingkong(&k1); qingkong(&k2);
    printf("清空后 k1:%d, k2:%d\n", daxiao(&k1), daxiao(&k2));
    printf("输入待查找元素：");
    scanf("%s", v);
    printf("%s 在 l1：%s；在 l2：%s\n", v, baohan(&l1, v) ? "是" : "否", baohan(&l2, v) ? "是" : "否");
    bingji(&l1, &l2, &r); printf("并集："); dayin(&r);
    jiaoji(&l1, &l2, &r); printf("交集："); dayin(&r);
    chaji(&l1, &l2, &r); printf("l1-l2："); dayin(&r);
    printf("l1是l2子集：%s\n", ziji(&l1, &l2) ? "是" : "否");
    while (1) {
        printf("选集合删除：1-l1 2-l2 0-结束删除：");
        scanf("%d", &x);
        if (x == 0) break;
        if (x == 1 || x == 2) {
            printf("输入要删元素：");
            scanf("%s", v);
            x == 1 ? shanchu(&l1, v) : shanchu(&l2, v);
            x == 1 ? (printf("l1："), dayin(&l1)) : (printf("l2："), dayin(&l2));
        } else printf("无效输入\n");
    }
}
int main() {
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF8");
    ceshi();
    return 0;
}