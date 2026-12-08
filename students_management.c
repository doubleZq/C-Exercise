#include <stdio.h>
#include <stdlib.h>
typedef struct
{
    int id;
    int score;
} Student;
Student *create_students(size_t capacity);
int add_student(Student **students, size_t *count, size_t *capacity, int id, int score);
// int add_student(Student **students, size_t *count, int id, int score);
//  Student *find_student(Student *students, size_t count, int id);
//  int update_score(Student *students, size_t count, int id, int new_score);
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
    size_t count = 1; // 当前系统中学生数量
    add_student(&stus, &count, &capacity, 1001, 100);
    add_student(&stus, &count, &capacity, 1002, 109);
    add_student(&stus, &count, &capacity, 1003, 130);
    add_student(&stus, &count, &capacity, 1004, 132);
    add_student(&stus, &count, &capacity, 1005, 133);
    printf("stu1:id = %d,score = %d\n", stus->id, stus->score);
    printf("stu2:id = %d,score = %d\n", (stus + 1)->id, (stus + 1)->score);
    printf("stu3:id = %d,score = %d\n", (stus + 2)->id, (stus + 2)->score);
    printf("stu4:id = %d,score = %d\n", (stus + 3)->id, (stus + 3)->score);
    printf("stu5:id = %d,score = %d\n", (stus + 4)->id, (stus + 4)->score);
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
// int add_student(Student **students, size_t *count, int id, int score)
int add_student(Student **students, size_t *count, size_t *capacity, int id, int score)
{
    if (students == NULL || count == NULL)
        return -1;
    if (*count <= *capacity)
    {
        size_t new_count = *count + 1;
        (*students + *count - 1)->id = id;
        (*students + *count - 1)->score = score;
        *count = new_count;
        return 0;
    }
    else
    {
        size_t new_count = *count + 1;
        Student *p = realloc(*students, new_count * sizeof(*p));
        if (p == NULL)
            return -1;
        *students = p;
        // 使用二级指针是因为realloc可能指向一块新的heap，因此需要修改结构体变量的地址
        (p + *count - 1)->id = id;
        (p + *count - 1)->score = score;
        *count = new_count;
        return 0;
    }
}
