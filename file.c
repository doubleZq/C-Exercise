#include <stdio.h>
#define stage 2
typedef struct
{
    int id;
    int score;
} Student;
#if stage == 1
int main()
{
    FILE *fp = fopen("students.txt", "w");
    if (fp == NULL)
    {
        printf("open failed\n");
        return -1;
    }
    Student stus[] = {
        {1001, 90},
        {1002, 85},
        {1003, 95}};
    for (int i = 0; i < sizeof(stus) / sizeof(stus[0]); i++)
    {
        fprintf(fp, "id =%d, score = %d\n", stus[i].id, stus[i].score);
    }
    if (fclose(fp) == EOF)
    {
        printf("close failed\n");
        return -1;
    }
    else
        return 0;
}
#endif
#if stage == 2
int main()
{
    Student stus[] = {
        {1001, 90},
        {1002, 85},
        {1003, 95}};
    size_t count = sizeof(stus) / sizeof(stus[0]);

    FILE *fp = fopen("students.dat", "wb");
    if (fp == NULL)
    {
        printf("open failed\n");
        return -1;
    }
    size_t n_w = fwrite(stus, sizeof(stus[0]), 3, fp);
    if (fclose(fp) == EOF || n_w != count)
        return -1;

    fp = fopen("students.dat", "rb");
    if (fp == NULL)
    {
        printf("open failed\n");
        return -1;
    }
    Student loaded;
    if (fseek(fp, 1 * count, SEEK_SET) != 0)
        return -1;
    size_t n_r = fread(&loaded, sizeof(stus[0]), 1, fp);
    if (n_r != 0)
        printf("id =%d, score = %d\n", loaded.id, loaded.score);

    if (fclose(fp) == EOF || n_r != count)
        return -1;
    // for (int i = 0; i < sizeof(stus) / sizeof(stus[0]); i++)
    // {
    //     printf("id =%d, score = %d\n", loaded[i].id, loaded[i].score);
    // }
}
#endif