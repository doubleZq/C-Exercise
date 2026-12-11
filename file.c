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
        {1003, 95},
        {1004, 88},
        {1005, 92}};
    size_t count = sizeof(stus) / sizeof(stus[0]);
    Student stus_new[count];
    FILE *fp = fopen("students.dat", "r+b");
    if (fp == NULL)
    {
        printf("open failed\n");
        return -1;
    }
    if (fwrite(stus, sizeof(Student), count, fp) != count)
        goto cleanup;
    Student loaded;
    long offset = 1L * sizeof(loaded);
    if (fseek(fp, offset, SEEK_SET) != 0)
        goto cleanup;
    if (fread(&loaded, sizeof(loaded), 1, fp) != 1)
        goto cleanup;
    loaded.score = 100;
    if (fseek(fp, offset, SEEK_SET) != 0)
        goto cleanup;
    if (fwrite(&loaded, sizeof(loaded), 1, fp) != 1)
        goto cleanup;
    if (fseek(fp, 0, SEEK_SET) != 0)
        goto cleanup; // 此时要把指针归位
    if (fread(stus_new, sizeof(Student), count, fp) != count)
        goto cleanup;
    for (int i = 0; i < count; i++)
    {
        printf("id =%d, score = %d\n", stus_new[i].id, stus_new[i].score);
    }
cleanup:
    if (fclose(fp) == EOF)
    {
        printf("close failed\n");
        return -1;
    }
}
#endif