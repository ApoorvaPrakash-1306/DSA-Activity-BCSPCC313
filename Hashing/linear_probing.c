
#include <stdio.h>

#define SIZE 10

int hashTable[SIZE];

void insert(int value)
{
    int index = value % SIZE;

    while (hashTable[index] != -1)
    {
        index = (index + 1) % SIZE;
    }

    hashTable[index] = value;
}

void display()
{
    printf("Hash Table:\n");

    for (int i = 0; i < SIZE; i++)
    {
        printf("%d : %d\n", i, hashTable[i]);
    }
}

int main()
{
    int values[] = {25, 35, 45, 15};

    for (int i = 0; i < SIZE; i++)
        hashTable[i] = -1;

    for (int i = 0; i < 4; i++)
        insert(values[i]);

    display();

    return 0;
}
