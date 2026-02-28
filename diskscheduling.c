#include <stdio.h>
#include <stdlib.h>

void fcfs() {
    int n, head, i;
    int req[50];
    int seek = 0;

    printf("\n--- FCFS Disk Scheduling ---\n");
    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter request sequence:\n");
    for(i = 0; i < n; i++)
        scanf("%d", &req[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    for(i = 0; i < n; i++) {
        seek += abs(req[i] - head);
        head = req[i];
    }

    printf("Total Seek Time = %d\n", seek);
}

void sstf() {
    int n, head, i, j, min, pos;
    int req[50], visited[50] = {0};
    int seek = 0;

    printf("\n--- SSTF Disk Scheduling ---\n");
    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter request sequence:\n");
    for(i = 0; i < n; i++)
        scanf("%d", &req[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    for(i = 0; i < n; i++) {
        min = 9999;

        for(j = 0; j < n; j++) {
            if(!visited[j] && abs(req[j] - head) < min) {
                min = abs(req[j] - head);
                pos = j;
            }
        }

        seek += min;
        head = req[pos];
        visited[pos] = 1;
    }

    printf("Total Seek Time = %d\n", seek);
}

void scan() {
    int n, head, size, dir;
    int req[50], temp, seek = 0, i, j;

    printf("\n--- SCAN Disk Scheduling ---\n");
    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter request sequence:\n");
    for(i = 0; i < n; i++)
        scanf("%d", &req[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter disk size: ");
    scanf("%d", &size);

    printf("Enter direction (0=left, 1=right): ");
    scanf("%d", &dir);

    // sort requests
    for(i = 0; i < n; i++)
        for(j = i+1; j < n; j++)
            if(req[i] > req[j]) {
                temp = req[i];
                req[i] = req[j];
                req[j] = temp;
            }

    int index;
    for(i = 0; i < n; i++)
        if(head < req[i]) {
            index = i;
            break;
        }

    if(dir == 1) {
        for(i = index; i < n; i++) {
            seek += abs(req[i] - head);
            head = req[i];
        }
        seek += abs(size - head - 1);
    }
    else {
        for(i = index-1; i >= 0; i--) {
            seek += abs(req[i] - head);
            head = req[i];
        }
        seek += abs(head);
    }

    printf("Total Seek Time = %d\n", seek);
}

int main() {
    int choice;

    do {
        printf("\n--- Disk Scheduling Menu ---\n");
        printf("1. FCFS\n2. SSTF\n3. SCAN\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: fcfs(); break;
            case 2: sstf(); break;
            case 3: scan(); break;
            case 4: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 4);

    return 0;
}