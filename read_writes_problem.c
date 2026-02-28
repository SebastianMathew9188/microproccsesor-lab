#include <stdio.h>

int readCount = 0;
int data = 100;

void reader() {
    readCount++;
    printf("\nReader is reading data = %d\n", data);
    readCount--;
}

void writer() {
    int value;
    printf("\nEnter new data to write: ");
    scanf("%d", &value);

    data = value;
    printf("Writer updated data to %d\n", data);
}

int main() {
    int choice;

    do {
        printf("\n--- Readers Writers Menu ---\n");
        printf("1. Reader\n");
        printf("2. Writer\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                reader();
                break;

            case 2:
                writer();
                break;

            case 3:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 3);

    return 0;
}