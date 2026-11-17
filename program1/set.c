#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <locale.h>

#define MAX_STR_LEN 32
#define ARRSET_MAX 100

// 数组实现集合
typedef struct {
    char data[ARRSET_MAX][MAX_STR_LEN];
    int size;
} ArrSet;

void arrset_init(ArrSet *s) {
    s->size = 0;
}

// 查找元素
int arrset_contains(ArrSet *s, char *val) {
    for (int i = 0; i < s->size; i++) {
        if (strcmp(s->data[i], val) == 0) {
            return 1;
        }
    }
    return 0;
}

// 添加元素
int arrset_add(ArrSet *s, char *val) {
    if (arrset_contains(s, val) || s->size >= ARRSET_MAX) {
        return 0;
    }
    strcpy(s->data[s->size], val);
    s->size++;
    return 1;
}

// 删除元素
void arrset_remove(ArrSet *s, char *val) {
    int i;
    for (i = 0; i < s->size; i++) {
        if (strcmp(s->data[i], val) == 0) {
            break;
        }
    }
    if (i >= s->size) return;
    for (int j = i; j < s->size - 1; j++) {
        strcpy(s->data[j], s->data[j+1]);
    }
    s->size--;
}

void arrset_clear(ArrSet *s) {
    s->size = 0;
}

void arrset_print(ArrSet *s) {
    printf("{ ");
    for (int i = 0; i < s->size; i++) {
        printf("\"%s\" ", s->data[i]);
    }
    printf("}\n");
}

// 并集
void arrset_union(ArrSet *a, ArrSet *b, ArrSet *res) {
    arrset_init(res);
    for (int i = 0; i < a->size; i++) {
        arrset_add(res, a->data[i]);
    }
    for (int i = 0; i < b->size; i++) {
        arrset_add(res, b->data[i]);
    }
}

// 交集
void arrset_intersect(ArrSet *a, ArrSet *b, ArrSet *res) {
    arrset_init(res);
    for (int i = 0; i < a->size; i++) {
        if (arrset_contains(b, a->data[i])) {
            arrset_add(res, a->data[i]);
        }
    }
}

// 差集
void arrset_diff(ArrSet *a, ArrSet *b, ArrSet *res) {
    arrset_init(res);
    for (int i = 0; i < a->size; i++) {
        if (!arrset_contains(b, a->data[i])) {
            arrset_add(res, a->data[i]);
        }
    }
}

// 判断子集
int arrset_issubset(ArrSet *sub, ArrSet *sup) {
    for (int i = 0; i < sub->size; i++) {
        if (!arrset_contains(sup, sub->data[i])) {
            return 0;
        }
    }
    return 1;
}

void test_arrset() {
    ArrSet A, B, temp;
    arrset_init(&A);
    arrset_init(&B);
    arrset_add(&A, "apple");
    arrset_add(&A, "banana");
    arrset_add(&A, "cherry");
    arrset_add(&B, "banana");
    arrset_add(&B, "date");
    arrset_add(&B, "apple");

    printf("===== 数组实现测试 =====\n");
    printf("A = "); arrset_print(&A);
    printf("B = "); arrset_print(&B);
    printf("A.size = %d\n", A.size);
    printf("contains(A,\"banana\") = %d\n", arrset_contains(&A, "banana"));
    printf("contains(A,\"grape\") = %d\n", arrset_contains(&A, "grape"));

    arrset_union(&A, &B, &temp);
    printf("A ∪ B = "); arrset_print(&temp);
    arrset_intersect(&A, &B, &temp);
    printf("A ∩ B = "); arrset_print(&temp);
    arrset_diff(&A, &B, &temp);
    printf("A - B = "); arrset_print(&temp);
    arrset_diff(&B, &A, &temp);
    printf("B - A = "); arrset_print(&temp);
    printf("isSubset(A,B) = %d\n", arrset_issubset(&A, &B));

    arrset_remove(&A, "banana");
    printf("删除 banana 后 A = "); arrset_print(&A);
    arrset_clear(&A);
    arrset_clear(&B);
    printf("清空后 A.size = %d, B.size = %d\n\n", A.size, B.size);
}

// 链表节点
typedef struct LinkNode {
    char data[MAX_STR_LEN];
    struct LinkNode *next;
} LinkNode;

// 链表实现集合
typedef struct {
    LinkNode *head;
    int size;
} LinkSet;

void linkset_init(LinkSet *s) {
    s->head = NULL;
    s->size = 0;
}

int linkset_contains(LinkSet *s, char *val) {
    LinkNode *p = s->head;
    while (p != NULL) {
        if (strcmp(p->data, val) == 0) {
            return 1;
        }
        p = p->next;
    }
    return 0;
}

int linkset_add(LinkSet *s, char *val) {
    if (linkset_contains(s, val)) return 0;
    LinkNode *new = (LinkNode *)malloc(sizeof(LinkNode));
    strcpy(new->data, val);
    new->next = s->head;
    s->head = new;
    s->size++;
    return 1;
}

void linkset_remove(LinkSet *s, char *val) {
    LinkNode *p = s->head, *pre = NULL;
    while (p != NULL) {
        if (strcmp(p->data, val) == 0) break;
        pre = p;
        p = p->next;
    }
    if (p == NULL) return;
    if (pre == NULL) {
        s->head = p->next;
    } else {
        pre->next = p->next;
    }
    free(p);
    s->size--;
}

void linkset_clear(LinkSet *s) {
    LinkNode *p = s->head, *q;
    while (p != NULL) {
        q = p;
        p = p->next;
        free(q);
    }
    s->head = NULL;
    s->size = 0;
}

void linkset_print(LinkSet *s) {
    printf("{ ");
    LinkNode *p = s->head;
    while (p != NULL) {
        printf("\"%s\" ", p->data);
        p = p->next;
    }
    printf("}\n");
}

void linkset_union(LinkSet *a, LinkSet *b, LinkSet *res) {
    linkset_init(res);
    LinkNode *p = a->head;
    while (p != NULL) {
        linkset_add(res, p->data);
        p = p->next;
    }
    p = b->head;
    while (p != NULL) {
        linkset_add(res, p->data);
        p = p->next;
    }
}

void linkset_intersect(LinkSet *a, LinkSet *b, LinkSet *res) {
    linkset_init(res);
    LinkNode *p = a->head;
    while (p != NULL) {
        if (linkset_contains(b, p->data)) {
            linkset_add(res, p->data);
        }
        p = p->next;
    }
}

void linkset_diff(LinkSet *a, LinkSet *b, LinkSet *res) {
    linkset_init(res);
    LinkNode *p = a->head;
    while (p != NULL) {
        if (!linkset_contains(b, p->data)) {
            linkset_add(res, p->data);
        }
        p = p->next;
    }
}

int linkset_issubset(LinkSet *sub, LinkSet *sup) {
    LinkNode *p = sub->head;
    while (p != NULL) {
        if (!linkset_contains(sup, p->data)) {
            return 0;
        }
        p = p->next;
    }
    return 1;
}

void test_linkset() {
    LinkSet L1, L2, temp;
    linkset_init(&L1);
    linkset_init(&L2);
    linkset_add(&L1, "red");
    linkset_add(&L1, "green");
    linkset_add(&L1, "blue");
    linkset_add(&L2, "green");
    linkset_add(&L2, "yellow");

    printf("===== 链表实现测试 =====\n");
    printf("L1 = "); linkset_print(&L1);
    printf("L2 = "); linkset_print(&L2);
    printf("L1.size = %d\n", L1.size);
    printf("contains(L1,\"blue\") = %d\n", linkset_contains(&L1, "blue"));
    printf("contains(L1,\"pink\") = %d\n", linkset_contains(&L1, "pink"));

    linkset_union(&L1, &L2, &temp);
    printf("L1 ∪ L2 = "); linkset_print(&temp);
    linkset_intersect(&L1, &L2, &temp);
    printf("L1 ∩ L2 = "); linkset_print(&temp);
    linkset_diff(&L1, &L2, &temp);
    printf("L1 - L2 = "); linkset_print(&temp);
    printf("isSubset(L1,L2) = %d\n", linkset_issubset(&L1, &L2));

    linkset_remove(&L1, "green");
    printf("删除 green 后 L1 = "); linkset_print(&L1);
    linkset_clear(&L1);
    linkset_clear(&L2);
    printf("清空后 L1.size = %d, L2.size = 0\n", L1.size, L2.size);
}

int main() {
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF8");
    test_arrset();
    test_linkset();
    return 0;
}