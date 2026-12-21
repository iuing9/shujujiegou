#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <locale.h>
#define STR_LEN 32
// 链表节点
typedef struct Node {
    char data[STR_LEN];
    struct Node *next;
} Node;
// 集合链表封装
typedef struct {
    Node *head;
    int count;
} SetList;
// 初始化集合
void setInit(SetList *s) {
    s->head = NULL;
    s->count = 0;
}
// 清空释放
void setClear(SetList *s) {
    Node *p = s->head, *q;
    while (p != NULL) {
        q = p;
        p = p->next;
        free(q);
    }
    s->head = NULL;
    s->count = 0;
}
// 添加元素
int setAdd(SetList *s, char *v) {
    if (setContains(s, v)) return 0;
    Node *p = (Node *)malloc(sizeof(Node));
    strcpy(p->data, v);
    p->next = s->head;
    s->head = p;
    s->count++;
    return 1;
}
// 删除元素
void setRemove(SetList *s, char *v) {
    Node *p = s->head, *pr = NULL;
    while (p && strcmp(p->data, v)) {
        pr = p;
        p = p->next;
    }
    if (!p) return;
    pr ? (pr->next = p->next) : (s->head = p->next);
    free(p);
    s->count--;
}
// 并集
void setUnion(SetList *a, SetList *b, SetList *r) {
    setInit(r);
    for (Node *p = a->head; p; p = p->next){
        setAdd(r, p->data);
    }
    for (Node *p = b->head; p; p = p->next){
        setAdd(r, p->data);
    }
}
// 交集
void setIntersect(SetList *a, SetList *b, SetList *r) {
    setInit(r);
    for (Node *p = a->head; p; p = p->next){
        if (setContains(b, p->data)){
            setAdd(r, p->data);
        }
    }
}
// 差集 a-b
void setDiff(SetList *a, SetList *b, SetList *r) {
    setInit(r);
    for (Node *p = a->head; p; p = p->next){
        if (!setContains(b, p->data)){
            setAdd(r, p->data);
        }
    }
}
// 判断子集
int setIsSubset(SetList *a, SetList *b) {
    for (Node *p = a->head; p; p = p->next){
        if (!setContains(b, p->data)) return 0;
    }
    return 1;
}
// 判断是否包含
int setContains(SetList *s, char *v) {
    for (Node *p = s->head; p; p = p->next){
        if (strcmp(p->data, v) == 0) return 1;
    }
    return 0;
}
// 获取元素个数
int setSize(SetList *s) {
    return s->count;
}
// 打印集合
void setPrint(SetList *s) {
    printf("{ ");
    for (Node *p = s->head; p; p = p->next) printf("\"%s\" ", p->data);
    printf("}\n");
}
// 测试入口
void test(void) {
    SetList l1, l2, r, k1, k2;
    char v[STR_LEN];
    int x;
    setInit(&l1); setInit(&l2);
    printf("集合链表测试：\n");
    while (1) {
        printf("选集合添加：1-l1 2-l2 0-结束添加：");
        scanf("%d", &x);
        if (x == 0) break;
        if (x == 1 || x == 2) {
            printf("输入元素，end 停止：\n");
            while (scanf("%s", v), strcmp(v, "end"))
                x == 1 ? setAdd(&l1, v) : setAdd(&l2, v);
        } else printf("无效输入\n");
    }
    printf("\nl1: "); setPrint(&l1);
    printf("l2: "); setPrint(&l2);
    printf("l1大小：%d，l2大小：%d\n", setSize(&l1), setSize(&l2));
    setInit(&k1); setInit(&k2);
    for (Node *p = l1.head; p; p = p->next) setAdd(&k1, p->data);
    for (Node *p = l2.head; p; p = p->next) setAdd(&k2, p->data);
    setClear(&k1); setClear(&k2);
    printf("清空后 k1:%d, k2:%d\n", setSize(&k1), setSize(&k2));
    printf("输入待查找元素：");
    scanf("%s", v);
    printf("%s 在 l1：%s；在 l2：%s\n", v, setContains(&l1, v) ? "是" : "否", setContains(&l2, v) ? "是" : "否");
    setUnion(&l1, &l2, &r); printf("并集："); setPrint(&r);
    setIntersect(&l1, &l2, &r); printf("交集："); setPrint(&r);
    setDiff(&l1, &l2, &r); printf("l1-l2："); setPrint(&r);
    printf("l1是l2子集：%s\n", setIsSubset(&l1, &l2) ? "是" : "否");
    while (1) {
        printf("选集合删除：1-l1 2-l2 0-结束删除：");
        scanf("%d", &x);
        if (x == 0) break;
        if (x == 1 || x == 2) {
            printf("输入要删元素：");
            scanf("%s", v);
            x == 1 ? setRemove(&l1, v) : setRemove(&l2, v);
            x == 1 ? (printf("l1："), setPrint(&l1)) : (printf("l2："), setPrint(&l2));
        } else printf("无效输入\n");
    }
}
int main() {
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF8");
    test();
    return 0;
}