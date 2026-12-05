#include <stdio.h>
typedef struct
{
    int id;
    int score;
} Student;
int main()
{
    Student stu1 = {123, 80};
    Student stu2 = {456, 81};
    printf("%i,%i\n", stu1.id, stu1.score);
    printf("%i,%i\n", stu2.id, stu2.score);
}