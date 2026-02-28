#include <stdio.h>
#include <stdlib.h>

#define SIZE 5

int buffer[SIZE];
int in = 0, out = 0;
int count = 0;

void produce(int item) {
    if(count == SIZE) {
        printf("Buffer is Full! Cannot Produce\n");
        return;
    }

    buffer[in] = item;
    in = (in + 1) % SIZE;
    count++;

    printf("Produced: %d\n", item);
}

void consume() {
    if(count == 0) {
        printf("Buffer is Empty! Cannot Consume\n");
        return;
    }

    int item = buffer[out];
    out = (out + 1) % SIZE;
    count--;

    printf("Consumed: %d\n", item);
}

int main() {
    int choice, item;

    do {
        printf("\n--- Producer Consumer Menu ---\n");
        printf("1. Produce\n");
        printf("2. Consume\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter item to produce: ");
                scanf("%d", &item);
                produce(item);
                break;

            case 2:
                consume();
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