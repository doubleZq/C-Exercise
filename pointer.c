#include <stdio.h>
#include <string.h>
#define problem 6
/*函数的值传递*/
#if problem == 1
int swap(int *a, int *b);
int main(void)
{
    int x = 5, y = 4;
    int flag = swap(&x, &y);
    // int flag = swap(NULL, &y);
    if (flag == 0)
    {
        printf("x=%d\n", x);
        printf("y=%d\n", y);
    }
    else
        printf("error");
}
int swap(int *a, int *b)
{
    if ((a == NULL) || (b == NULL))
        return -1;
    int t = *a;
    *a = *b;
    *b = t;
    return 0;
}
#endif
/*指针遍历数组*/
#if problem == 2
int array_sum(const int *arr, size_t len, int *sum);
int main(void)
{
    int a[] = {1, -1, 2, 2};
    int s;
    // int flag = array_sum(a, sizeof(a) / sizeof(a[0]), NULL);
    int flag = array_sum(a, sizeof(a) / sizeof(a[0]), &s);
    if (flag == 0)
    {
        printf("sum=%d", s);
    }
    else
        printf("error");
}
int array_sum(const int *arr, size_t len, int *sum)
{
    if ((arr == NULL) || (sum == NULL) || (len == 0))
        return -1;
    *sum = 0;
    for (const int *p = arr; p < arr + len; p++)
    {
        *sum += *p;
    }
    return 0;
}
#endif
/*双指针算法*/
#if problem == 3
int array_reverse(int *a, size_t len);
int main()
{
    // int a[] = {1, 2, 3, 4, 5};
    int a[] = {};
    size_t len = sizeof(a) / sizeof(*a);
    int flag = array_reverse(a, len);
    if (flag == 0)
    {
        for (int *p = a; p < a + len; p++)
        {
            printf("%d ", *p);
        }
    }
    else
        printf("error");
}
int array_reverse(int *a, size_t len)
{
    if ((a == NULL) || (len == 0))
        return -1;
    for (int *p = a, *q = a + len - 1; p < q; p++, q--)
    {
        int t = *p;
        *p = *q;
        *q = t;
    }
    return 0;
}
#endif
/*返回指针*/
#if problem == 4
/*version 1
int array_find(const int *a, size_t len, int target);
int main()
{
    int a[] = {1, 1, 0, 0};
    size_t len = sizeof(a) / sizeof(*a);
    int flag = array_find(a, len, 0);
    if (flag == -1)
    {
        printf("error");
    }
}
int array_find(const int *a, size_t len, int target)
{
    int count = 0;
    if ((a != NULL) && (len != 0))
    {
        for (const int *p = a; p < a + len; p++)
        {
            if (*p == target)
            {
                printf("value =%d,local =%d\n", *p, p - a);
                count++;
            }
        }
        if (count == 0)
            printf("not found\n");
    }

    else
        return -1;
}
*/
const int *array_find(const int *a, size_t len, int target);
int main()
{
    int a[] = {1, 1, 0, 0};
    size_t len = sizeof(a) / sizeof(*a);
    const int *p = array_find(a, len, 1);
    if (p != NULL)
    {
        printf("value = %d,local = %td\n", *p, p - a);
    }
    else
        printf("not found\n");
}
const int *array_find(const int *a, size_t len, int target)
{
    const int *p = a;
    if ((a == NULL) || (len == 0))
        return NULL;
    while (p < a + len && *p != target)
        p++;
    if (p - a < len)
        return p;
    else
        return NULL;
}
#endif
/*简单无需多言*/
#if problem == 5
size_t my_strlen(const char *s);
int main()
{
    char s[] = "abc\0def";
    // printf("%d", strlen(s));
    printf("length = %zu\n", my_strlen(s));
}
size_t my_strlen(const char *s)
{
#define version 'B'
#if version == 'A'
    size_t n = 0;
    while (*s != '\0')
    {
        n++;
        s++;
    }
    return n;
#elif version == 'B'
    const char *p = s;
    while (*s != '\0')
    {
        s++;
    }
    return s - p;
#endif
}
#endif
#if problem == 6
char *my_strcpy(char *dest, const char *src);
int main()
{
    char a[] = "abcd";
    char b[5] = "123";
    printf("%s\n", b);
    char *p = my_strcpy(b, a);
    printf("%s\n", p);
}
char *my_strcpy(char *dest, const char *src)
{
    char *start = dest;
    while (*src != '\0')
    {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';
    return start;
}
#endif