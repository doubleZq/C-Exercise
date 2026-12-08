#include <stdio.h>
#include <stdlib.h>
typedef struct
{
    int id;
    int score;
} Student;
Student *create_students(size_t capacity);
int add_student(Student **students, size_t *count, size_t *capacity, int id, int score);
Student *find_student(Student *students, size_t count, int id);
int update_score(Student *students, size_t count, int id, int new_score);
//  int delete_student(Student **students, size_t *count, int id);
int main()
{
    size_t capacity = 4; // 系统容量
    Student *stus = create_students(capacity);
    if (stus == NULL)
    {
        printf("malloc failed\n");
        return -1;
    }
    size_t count = 0; // 当前系统中学生数量
    add_student(&stus, &count, &capacity, 1001, 100);
    add_student(&stus, &count, &capacity, 1002, 109);
    add_student(&stus, &count, &capacity, 1003, 130);
    add_student(&stus, &count, &capacity, 1004, 132);
    add_student(&stus, &count, &capacity, 1005, 133);
    for (int i = 0; i < count; i++)
    {
        printf("stu%d:id = %d,score = %d\n", i + 1, (stus + i)->id, (stus + i)->score);
    }
    printf("count:%zu\n", count);
    printf("capacity:%zu\n", capacity);
    Student *p = find_student(stus, count, 1003);
    printf("Find out:id = %d,score = %d\n", p->id, p->score);
}

Student *create_students(size_t capacity)
{
    if (capacity == 0)
        return NULL;
    Student *p = malloc(capacity * sizeof(*p));
    if ((p == NULL))
        return NULL;
    return p;
}
int add_student(Student **students, size_t *count, size_t *capacity, int id, int score)
{
    if (students == NULL || count == NULL)
        return -1;
    if (*count > *capacity)
        return -1;
    if (*count < *capacity)
    {
        (*students + *count)->id = id;
        (*students + *count)->score = score;
        (*count)++;
        return 0;
    }
    else
    {
        size_t new_capacity;
        if (capacity == 0)
            new_capacity = 4;
        else
            new_capacity = 2 * (*capacity);
        Student *p = realloc(*students, new_capacity * sizeof(*p));
        if (p == NULL)
            return -1;
        *students = p;
        // 使用二级指针是因为realloc可能指向一块新的heap，因此需要修改结构体变量的地址
        (p + *count)->id = id;
        (p + *count)->score = score;
        (*count)++;
        *capacity = new_capacity;
        return 0;
    }
}
Student *find_student(Student *students, size_t count, int id)
{
    Student *p = students;
    for (p; p < students + count; p++)
    {
        if (p->id == id)
        {
            return p;
        }
    }
    if (p == students + count - 1)
    {
        printf("not found\n");
        return NULL;
    }
}
int update_score(Student *students, size_t count, int id, int new_score)
{
}