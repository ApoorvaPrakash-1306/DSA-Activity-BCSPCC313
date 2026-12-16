
#include <stdio.h>

#define SIZE 10

int hashTable[SIZE];

void insert(int value)
{
    int index = value % SIZE;
    int i = 0;

    while (i < SIZE)
    {
        int newIndex = (index + i * i) % SIZE;

        if (hashTable[newIndex] == -1)
        {
            hashTable[newIndex] = value;
            return;
        }

        i++;
    }

    printf("Hash table is full\n");
}

void display()
{
    printf("Hash Table:\n");

    for (int i = 0; i < SIZE; i++)
        printf("%d : %d\n", i, hashTable[i]);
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
