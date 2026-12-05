#include <stdio.h>
#include <stdlib.h>
#define Q 3
#if Q == 1
typedef struct
{
    int id;
    int score;
} Student;
Student *find_top_student(Student *students, size_t count);
int main()
{
    Student stu1 = {1001, 80};
    Student stu2 = {1002, 81};
    Student stu3 = {1003, 90};
    Student stu4 = {1004, 93};
    Student stus[] = {stu1, stu2, stu3, stu4};
    Student *q = find_top_student(stus, sizeof(stus) / sizeof(stus[0]));
    if (q != NULL)
    {
        printf("%d,%d\n", q->id, q->score);
    }
}
Student *find_top_student(Student *students, size_t count)
{
    if ((students == NULL) || count == 0)
        return NULL;
    Student *best = students;
    for (Student *p = students; p < students + count; p++)
    {
        if (p->score > best->score)
            best = p;
    }
    return best;
}
#endif
#if Q == 2
typedef struct
{
    int id;
    int score;
} Student;
Student *find_top_student(Student *students, size_t count);
Student *create_students(size_t count);
int main()
{
    Student stu1 = {1001, 80};
    Student stu2 = {1002, 111};
    Student stu3 = {1003, 90};
    Student stu4 = {1004, 93};
    Student *stus = create_students(4);
    if (stus == NULL)
    {
        printf("malloc failed\n");
        return -1;
    }
    *stus = stu1;
    *(stus + 1) = stu2;
    *(stus + 2) = stu3;
    *(stus + 3) = stu4;
    Student *q = find_top_student(stus, 4);
    if (q != NULL)
    {
        printf("top1 id:%d,score:%d\n", q->id, q->score);
        for (Student *f = stus; f < stus + 4; f++)
        {
            if (f != q)
                printf("id:%d,score:%d\n", f->id, f->score);
        }
    }
    free(stus);
    stus = NULL;
    q = NULL; // free后变为悬空指针，避免后面调用
}
Student *find_top_student(Student *students, size_t count)
{
    if ((students == NULL) || count == 0)
        return NULL;
    Student *best = students;
    for (Student *p = students; p < students + count; p++)
    {
        if (p->score > best->score)
            best = p;
    }
    return best;
}
Student *create_students(size_t count)
{
    Student *p = malloc(count * sizeof(*p));
    if ((p == NULL) || (count == 0))
        return NULL;
    return p;
}
#endif
#if Q == 3
typedef struct
{
    int id;
    int score;
} Student;
Student *create_students(size_t count);
int sort_students(Student *students, size_t count);
int main()
{
    Student stu1 = {1001, 80};
    Student stu2 = {1002, 111};
    Student stu3 = {1003, 90};
    Student stu4 = {1004, 93};
    Student *stus = create_students(4);
    if (stus == NULL)
    {
        printf("malloc failed\n");
        return -1;
    }
    *stus = stu1;
    *(stus + 1) = stu2;
    *(stus + 2) = stu3;
    *(stus + 3) = stu4;
    int flag = sort_students(stus, 4);
    if (flag == -1)
    {
        free(stus);
        stus = NULL;
        return -1;
    }
    for (Student *f = stus; f < stus + 4; f++)
    {
        printf("id:%d,score:%d\n", f->id, f->score);
    }
    free(stus);
    stus = NULL;
}
Student *create_students(size_t count)
{
    if (count == 0)
        return NULL;
    Student *p = malloc(count * sizeof(*p));
    if ((p == NULL))
        return NULL;
    return p;
}
int sort_students(Student *students, size_t count)
{
    Student t;
    if ((students == NULL))
        return -1;
    if (count < 2)
        return 0;
    // 冒泡要考虑的问题：越界，是否多循环了
    for (size_t i = 0; i < count - 1; i++)
    {
        for (Student *p = students; p < students + count - i - 1; p++)
        {
            if (p->score < (p + 1)->score)
            {
                t = *p;
                *p = *(p + 1);
                *(p + 1) = t;
            }
        }
    }
    return 0;
}
#endif