#include <stdio.h>
#define Q 1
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
        printf("%d,%d\n", q->id, ++q->score);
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