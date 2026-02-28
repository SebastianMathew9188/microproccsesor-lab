#include <stdio.h>

void sequential() {
    int start, length, i;

    printf("\n--- Sequential File Allocation ---\n");
    printf("Enter starting block: ");
    scanf("%d", &start);

    printf("Enter length of file: ");
    scanf("%d", &length);

    printf("Allocated blocks: ");
    for(i = 0; i < length; i++)
        printf("%d ", start + i);

    printf("\n");
}

void linked() {
    int n, blocks[50], i;

    printf("\n--- Linked File Allocation ---\n");
    printf("Enter number of blocks: ");
    scanf("%d", &n);

    printf("Enter block numbers:\n");
    for(i = 0; i < n; i++)
        scanf("%d", &blocks[i]);

    printf("File is allocated in blocks: ");
    for(i = 0; i < n; i++)
        printf("%d -> ", blocks[i]);

    printf("NULL\n");
}

void indexed() {
    int index, n, blocks[50], i;

    printf("\n--- Indexed File Allocation ---\n");
    printf("Enter index block: ");
    scanf("%d", &index);

    printf("Enter number of blocks: ");
    scanf("%d", &n);

    printf("Enter block numbers:\n");
    for(i = 0; i < n; i++)
        scanf("%d", &blocks[i]);

    printf("Index Block %d contains: ", index);
    for(i = 0; i < n; i++)
        printf("%d ", blocks[i]);

    printf("\n");
}

int main() {
    int choice;

    do {
        printf("\n--- File Allocation Menu ---\n");
        printf("1. Sequential\n");
        printf("2. Linked\n");
        printf("3. Indexed\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: sequential(); break;
            case 2: linked(); break;
            case 3: indexed(); break;
            case 4: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while(choice != 4);

    return 0;
}