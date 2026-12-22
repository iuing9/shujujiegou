#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <locale.h>
#define STR_LEN 32
#define MAX_SIZE 100
typedef struct
{
    char data[MAX_SIZE][STR_LEN];
    int count;
} ArraySet;
// 初始化集合
void setInit(ArraySet *s)
{
    s->count = 0;
}
// 清空集合
void setClear(ArraySet *s)
{
    s->count = 0;
}
// 添加元素
int setAdd(ArraySet *s, char *v)
{
    if (setContains(s, v) || s->count >= MAX_SIZE)
    {
        return 0;
    }
    strcpy(s->data[s->count], v);
    s->count++;
    return 1;
}
// 删除指定元素
void setRemove(ArraySet *s, char *v)
{
    int i;
    for (i = 0; i < s->count; i++)
    {
        if (strcmp(s->data[i], v) == 0)
            break;
    }
    if (i >= s->count)
        return;
    for (int j = i; j < s->count - 1; j++)
    {
        strcpy(s->data[j], s->data[j + 1]);
    }
    s->count--;
}
// 并集
void setUnion(ArraySet *a, ArraySet *b, ArraySet *r)
{
    setInit(r);
    for (int i = 0; i < a->count; i++)
    {
        setAdd(r, a->data[i]);
    }
    for (int i = 0; i < b->count; i++)
    {
        setAdd(r, b->data[i]);
    }
}
// 交集
void setIntersect(ArraySet *a, ArraySet *b, ArraySet *r)
{
    setInit(r);
    for (int i = 0; i < a->count; i++)
    {
        if (setContains(b, a->data[i]))
        {
            setAdd(r, a->data[i]);
        }
    }
}
// 差集 a-b
void setDiff(ArraySet *a, ArraySet *b, ArraySet *r)
{
    setInit(r);
    for (int i = 0; i < a->count; i++)
    {
        if (!setContains(b, a->data[i]))
        {
            setAdd(r, a->data[i]);
        }
    }
}
// 判断子集
int setIsSubset(ArraySet *a, ArraySet *b)
{
    for (int i = 0; i < a->count; i++)
    {
        if (!setContains(b, a->data[i]))
            return 0;
    }
    return 1;
}
// 判断是否包含元素
int setContains(ArraySet *s, char *v)
{
    for (int i = 0; i < s->count; i++)
    {
        if (strcmp(s->data[i], v) == 0)
            return 1;
    }
    return 0;
}
// 获取集合大小
int setSize(ArraySet *s)
{
    return s->count;
}
// 打印集合
void setPrint(ArraySet *s)
{
    printf("{ ");
    for (int i = 0; i < s->count; i++)
        printf("\"%s\" ", s->data[i]);
    printf("}\n");
}
// 测试入口
void test(void)
{
    ArraySet a, b, r;
    char v[STR_LEN];
    int x;
    setInit(&a);
    setInit(&b);
    printf("数组实现测试:\n");
    while (1)
    {
        printf("请选择要添加元素的集合(1-a 2-b 0-不添加): ");
        scanf("%d", &x);
        if (x == 0)
            break;
        if (x == 1 || x == 2)
        {
            printf("请依次输入元素，输入 end 结束:\n");
            while (1)
            {
                scanf("%s", v);
                if (strcmp(v, "end") == 0)
                    break;
                if (x == 1)
                    setAdd(&a, v);
                else
                    setAdd(&b, v);
            }
        }
    }
    printf("\na: ");
    setPrint(&a);
    printf("b: ");
    setPrint(&b);
    printf("a 的元素个数: %d, b 的元素个数: %d\n", setSize(&a), setSize(&b));
    printf("请输入要判定的元素: ");
    scanf("%s", v);
    printf("%s 是否在 a 中: %s\n", v, setContains(&a, v) ? "是" : "否");
    printf("%s 是否在 b 中: %s\n", v, setContains(&b, v) ? "是" : "否");
    setUnion(&a, &b, &r);
    printf("并集: ");
    setPrint(&r);
    setIntersect(&a, &b, &r);
    printf("交集: ");
    setPrint(&r);
    setDiff(&a, &b, &r);
    printf("a 减 b: ");
    setPrint(&r);
    setDiff(&b, &a, &r);
    printf("b 减 a: ");
    setPrint(&r);
    printf("a 是否是 b 的子集: %s\n", setIsSubset(&a, &b) ? "是" : "否");
    while (1)
    {
        printf("请选择要删除元素的集合(1-a 2-b 0-不删除): ");
        scanf("%d", &x);
        if (x == 0)
            break;
        if (x == 1 || x == 2)
        {
            printf("请输入要删除的元素: ");
            scanf("%s", v);
            if (x == 1)
            {
                setRemove(&a, v);
                printf("删除 %s 后 a: ", v);
                setPrint(&a);
            }
            else
            {
                setRemove(&b, v);
                printf("删除 %s 后 b: ", v);
                setPrint(&b);
            }
        }
    }
}
int main()
{
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF8");
    test();
    return 0;
}