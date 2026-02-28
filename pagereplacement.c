#include <stdio.h>

/* ================= FIFO ================= */
void fifo() {
    int pages[50], frames[10], n, f, i, j, index = 0, faults = 0, flag;

    printf("\n--- FIFO Page Replacement ---\n");
    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter page reference string:\n");
    for(i=0;i<n;i++)
        scanf("%d",&pages[i]);

    printf("Enter number of frames: ");
    scanf("%d",&f);

    for(i=0;i<f;i++)
        frames[i] = -1;

    for(i=0;i<n;i++) {
        flag = 0;

        for(j=0;j<f;j++)
            if(frames[j] == pages[i])
                flag = 1;

        if(flag == 0) {
            frames[index] = pages[i];
            index = (index + 1) % f;
            faults++;
        }
    }

    printf("Total Page Faults = %d\n", faults);
}


/* ================= LRU ================= */
void lru() {
    int pages[50], frames[10], time[10];
    int n, f, i, j, count = 0, faults = 0, min, pos, flag;

    printf("\n--- LRU Page Replacement ---\n");
    printf("Enter number of pages: ");
    scanf("%d",&n);

    printf("Enter page reference string:\n");
    for(i=0;i<n;i++)
        scanf("%d",&pages[i]);

    printf("Enter number of frames: ");
    scanf("%d",&f);

    for(i=0;i<f;i++)
        frames[i] = -1;

    for(i=0;i<n;i++) {
        flag = 0;

        for(j=0;j<f;j++) {
            if(frames[j] == pages[i]) {
                count++;
                time[j] = count;
                flag = 1;
                break;
            }
        }

        if(flag == 0) {
            if(i < f) {
                frames[i] = pages[i];
                count++;
                time[i] = count;
            }
            else {
                min = time[0];
                pos = 0;

                for(j=1;j<f;j++)
                    if(time[j] < min) {
                        min = time[j];
                        pos = j;
                    }

                frames[pos] = pages[i];
                count++;
                time[pos] = count;
            }
            faults++;
        }
    }

    printf("Total Page Faults = %d\n", faults);
}


/* ================= LFU ================= */
void lfu() {
    int pages[50], frames[10], freq[10];
    int n, f, i, j, faults = 0, min, pos, flag;

    printf("\n--- LFU Page Replacement ---\n");
    printf("Enter number of pages: ");
    scanf("%d",&n);

    printf("Enter page reference string:\n");
    for(i=0;i<n;i++)
        scanf("%d",&pages[i]);

    printf("Enter number of frames: ");
    scanf("%d",&f);

    for(i=0;i<f;i++) {
        frames[i] = -1;
        freq[i] = 0;
    }

    for(i=0;i<n;i++) {
        flag = 0;

        for(j=0;j<f;j++) {
            if(frames[j] == pages[i]) {
                freq[j]++;
                flag = 1;
                break;
            }
        }

        if(flag == 0) {
            min = freq[0];
            pos = 0;

            for(j=1;j<f;j++)
                if(freq[j] < min) {
                    min = freq[j];
                    pos = j;
                }

            frames[pos] = pages[i];
            freq[pos] = 1;
            faults++;
        }
    }

    printf("Total Page Faults = %d\n", faults);
}


/* ================= MAIN SWITCH ================= */
int main() {

    int choice;

    printf("\nPage Replacement Algorithms");
    printf("\n1. FIFO");
    printf("\n2. LRU");
    printf("\n3. LFU");
    printf("\nEnter your choice: ");
    scanf("%d",&choice);

    switch(choice) {
        case 1:
            fifo();
            break;
        case 2:
            lru();
            break;
        case 3:
            lfu();
            break;
        default:
            printf("Invalid Choice!");
    }

    return 0;
}