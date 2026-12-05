#include <stdio.h>
#include <stdlib.h>
typedef struct
{
    int id;
    int score;
} Student;

Student *create_students(size_t count);
int add_student(Student **students, size_t *count, int id, int score);
Student *find_student(Student *students, size_t count, int id);
int update_score(Student *students, size_t count, int id, int new_score);
int delete_student(Student **students, size_t *count, int id);
int main()
{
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
int add_student(Student **students, size_t *count, int id, int score)
{
}