#include <stdio.h>

int main() {

    int p, r;
    int alloc[10][10], max[10][10], need[10][10];
    int avail[10];
    int finish[10] = {0};
    int safe[10];
    int i, j, k = 0, count;

    printf("\n--- Banker's Algorithm ---\n");

    printf("Enter number of processes: ");
    scanf("%d", &p);

    printf("Enter number of resources: ");
    scanf("%d", &r);

    printf("\nEnter Allocation Matrix:\n");
    for(i = 0; i < p; i++) {
        for(j = 0; j < r; j++) {
            scanf("%d", &alloc[i][j]);
        }
    }

    printf("\nEnter Maximum Matrix:\n");
    for(i = 0; i < p; i++) {
        for(j = 0; j < r; j++) {
            scanf("%d", &max[i][j]);
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    printf("\nEnter Available Resources:\n");
    for(i = 0; i < r; i++) {
        scanf("%d", &avail[i]);
    }

    for(count = 0; count < p; count++) {
        for(i = 0; i < p; i++) {
            if(finish[i] == 0) {

                int flag = 0;
                for(j = 0; j < r; j++) {
                    if(need[i][j] > avail[j]) {
                        flag = 1;
                        break;
                    }
                }

                if(flag == 0) {
                    safe[k++] = i;
                    for(j = 0; j < r; j++)
                        avail[j] += alloc[i][j];

                    finish[i] = 1;
                }
            }
        }
    }

    if(k == p) {
        printf("\nSystem is in SAFE state\nSafe Sequence: ");
        for(i = 0; i < p; i++)
            printf("P%d ", safe[i]);
        printf("\n");
    }
    else {
        printf("\nSystem is NOT in safe state\n");
    }

    return 0;
}