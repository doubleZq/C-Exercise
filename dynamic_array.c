#include <stdio.h>
#include <stdlib.h>
typedef struct
{
    int *data;
    size_t size;
    size_t capacity;
} DA;
void Array_Init(DA *arr);
int Array_Pushback(DA *arr, int data);
int main()
{
    DA *arr = malloc(sizeof(DA));
    if (arr == NULL)
    {
        printf("malloc failed\n");
        return -1;
    }
    Array_Init(arr);
    Array_Pushback(arr, 1);
    Array_Pushback(arr, 2);
    Array_Pushback(arr, 3);
    Array_Pushback(arr, 10);
    for (int *p = arr->data; p < arr->data + arr->size; p++)
    {
        printf("%d ", *p);
    }

    free(arr);
    free(arr->data);
}
void Array_Init(DA *arr)
{
    arr->capacity = 0;
    arr->size = 0;
    arr->data = NULL;
}
int Array_Pushback(DA *arr, int data)
{
    size_t new_capacity;
    if (arr->size == arr->capacity)
    {
        if (arr->capacity == 0)
        {
            new_capacity = 4;
        }
        else
            new_capacity = 2 * arr->capacity;

        int *temp = realloc(arr->data, new_capacity * sizeof(int));
        if (temp == NULL)
            return -1;
        else
        {
            arr->data = temp;
            arr->capacity = new_capacity;
        }
    }
    arr->data[arr->size] = data;
    arr->size++;
    return 0;
}