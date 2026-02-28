#include <stdio.h>

void firstFit() {
    int block[50], process[50];
    int b, p, i, j;

    printf("\n--- First Fit ---\n");

    printf("Enter number of memory blocks: ");
    scanf("%d", &b);

    printf("Enter block sizes:\n");
    for(i = 0; i < b; i++)
        scanf("%d", &block[i]);

    printf("Enter number of processes: ");
    scanf("%d", &p);

    printf("Enter process sizes:\n");
    for(i = 0; i < p; i++)
        scanf("%d", &process[i]);

    for(i = 0; i < p; i++) {
        for(j = 0; j < b; j++) {
            if(block[j] >= process[i]) {
                printf("Process %d allocated in Block %d\n", i+1, j+1);
                block[j] -= process[i];
                break;
            }
        }
        if(j == b)
            printf("Process %d not allocated\n", i+1);
    }
}

void bestFit() {
    int block[50], process[50];
    int b, p, i, j, best;

    printf("\n--- Best Fit ---\n");

    printf("Enter number of memory blocks: ");
    scanf("%d", &b);

    printf("Enter block sizes:\n");
    for(i = 0; i < b; i++)
        scanf("%d", &block[i]);

    printf("Enter number of processes: ");
    scanf("%d", &p);

    printf("Enter process sizes:\n");
    for(i = 0; i < p; i++)
        scanf("%d", &process[i]);

    for(i = 0; i < p; i++) {
        best = -1;

        for(j = 0; j < b; j++) {
            if(block[j] >= process[i]) {
                if(best == -1 || block[j] < block[best])
                    best = j;
            }
        }

        if(best != -1) {
            printf("Process %d allocated in Block %d\n", i+1, best+1);
            block[best] -= process[i];
        } else
            printf("Process %d not allocated\n", i+1);
    }
}

void worstFit() {
    int block[50], process[50];
    int b, p, i, j, worst;

    printf("\n--- Worst Fit ---\n");

    printf("Enter number of memory blocks: ");
    scanf("%d", &b);

    printf("Enter block sizes:\n");
    for(i = 0; i < b; i++)
        scanf("%d", &block[i]);

    printf("Enter number of processes: ");
    scanf("%d", &p);

    printf("Enter process sizes:\n");
    for(i = 0; i < p; i++)
        scanf("%d", &process[i]);

    for(i = 0; i < p; i++) {
        worst = -1;

        for(j = 0; j < b; j++) {
            if(block[j] >= process[i]) {
                if(worst == -1 || block[j] > block[worst])
                    worst = j;
            }
        }

        if(worst != -1) {
            printf("Process %d allocated in Block %d\n", i+1, worst+1);
            block[worst] -= process[i];
        } else
            printf("Process %d not allocated\n", i+1);
    }
}

int main() {
    int choice;

    do {
        printf("\n--- Memory Allocation Menu ---\n");
        printf("1. First Fit\n");
        printf("2. Best Fit\n");
        printf("3. Worst Fit\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: firstFit(); break;
            case 2: bestFit(); break;
            case 3: worstFit(); break;
            case 4: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while(choice != 4);

    return 0;
}