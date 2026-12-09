#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
/*global parameter*/
typedef struct
{
    int id;
    int score;
} Student;
/*declaration*/
Student *create_students(size_t capacity);
int add_student(Student **students, size_t *count, size_t *capacity, int id, int score);
Student *find_student(Student *students, size_t count, int id);
int update_score(Student *students, size_t count, int id, int new_score);
int delete_student(Student *students, size_t *count, int id);
void display_student(Student *students, size_t count);
int sort_students(Student *students, size_t count);
/*main*/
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
    if (add_student(&stus, &count, &capacity, 1001, 100) != 0 ||
        add_student(&stus, &count, &capacity, 1002, 109) != 0 ||
        add_student(&stus, &count, &capacity, 1003, 130) != 0 ||
        add_student(&stus, &count, &capacity, 1004, 132) != 0 ||
        add_student(&stus, &count, &capacity, 1005, 133) != 0)
    {
        printf("add failed\n");
        return EXIT_FAILURE;
    }

    update_score(stus, count, 1003, 100);
    delete_student(stus, &count, 1003);
    printf("count:%zu\n", count);
    printf("capacity:%zu\n", capacity);
    sort_students(stus, count);
    display_student(stus, count);
    Student *p = find_student(stus, count, 1003);
    if (p == NULL)
        printf("Not found\n");
    else
        printf("Find out:id = %d,score = %d\n", p->id, p->score);
    free(stus);
}
/*create_students*/
Student *create_students(size_t capacity)
{
    if (capacity == 0 || capacity > SIZE_MAX / sizeof(Student))
        return NULL;
    Student *p = malloc(capacity * sizeof(*p));
    if ((p == NULL))
        return NULL;
    return p;
}
/*add_student*/
int add_student(Student **students, size_t *count, size_t *capacity, int id, int score)
{
    if (students == NULL || count == NULL || capacity == NULL || *students == NULL || *capacity == 0)
        return -1;
    if (*count > *capacity)
        return -1; // overflow
    if (*count == *capacity)
    {
        if (*capacity > SIZE_MAX / (2 * sizeof(Student)))
            return -1;
        size_t new_capacity = 2 * (*capacity);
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
    else
    {
        (*students + *count)->id = id;
        (*students + *count)->score = score;
        (*count)++;
        return 0;
    }
}
/*find_student*/
Student *find_student(Student *students, size_t count, int id)
{
    if ((students == NULL) || (count == 0))
        return NULL;
    for (Student *p = students; p < students + count; p++)
    {
        if (p->id == id)
        {
            return p;
        }
    }
    return NULL;
}
/*update_score*/
int update_score(Student *students, size_t count, int id, int new_score)
{
    if (students == NULL || count == 0)
        return -1;
    Student *p = find_student(students, count, id);
    if (p == NULL)
        return -1;
    p->score = new_score;
    return 0;
}
/*delete_student*/
int delete_student(Student *students, size_t *count, int id)
{
    if (students == NULL || count == NULL)
        return -1;
    Student *p = find_student(students, *count, id);
    if (p == NULL)
        return -1;
    for (Student *q = p; q < students + *count - 1; q++)
    {
        *q = *(q + 1);
    }
    (*count)--;
    return 0;
}
/*display_student*/
void display_student(Student *students, size_t count)
{
    for (int i = 0; i < count; i++)
    {
        printf("stu%d:id = %d,score = %d\n", i + 1, (students + i)->id, (students + i)->score);
    }
}
/*sort_students*/
int sort_students(Student *students, size_t count)
{
    Student t;
    if (students == NULL)
        return -1;
    if (count < 2)
        return 0;
    for (size_t i = 0; i < count - 1; i++)
    {
        for (Student *q = students; q < students + count - i - 1; q++)
        {
            if (q->score < (q + 1)->score)
            {
                t = *q;
                *q = *(q + 1);
                *(q + 1) = t;
            }
        }
    }
    return 0;
}