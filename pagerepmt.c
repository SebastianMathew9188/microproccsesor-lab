#include <stdio.h>

int search(int key, int frame[], int f) {
    for(int i=0;i<f;i++)
        if(frame[i]==key)
            return 1;
    return 0;
}

void fifo() {
    int pages[50], frame[10];
    int n, f, i, j=0, faults=0;

    printf("\n--- FIFO Page Replacement ---\n");
    printf("Enter number of pages: ");
    scanf("%d",&n);

    printf("Enter page reference string:\n");
    for(i=0;i<n;i++)
        scanf("%d",&pages[i]);

    printf("Enter number of frames: ");
    scanf("%d",&f);

    for(i=0;i<f;i++) frame[i]=-1;

    for(i=0;i<n;i++) {
        if(!search(pages[i],frame,f)) {
            frame[j]=pages[i];
            j=(j+1)%f;
            faults++;
        }
    }

    printf("Total Page Faults = %d\n",faults);
}

void lru() {
    int pages[50], frame[10], time[10];
    int n,f,i,j,flag,faults=0,counter=0,pos,min;

    printf("\n--- LRU Page Replacement ---\n");
    printf("Enter number of pages: ");
    scanf("%d",&n);

    printf("Enter page reference string:\n");
    for(i=0;i<n;i++)
        scanf("%d",&pages[i]);

    printf("Enter number of frames: ");
    scanf("%d",&f);

    for(i=0;i<f;i++) {
        frame[i]=-1;
        time[i]=0;
    }

    for(i=0;i<n;i++) {
        flag=0;

        for(j=0;j<f;j++)
            if(frame[j]==pages[i]) {
                counter++;
                time[j]=counter;
                flag=1;
                break;
            }

        if(!flag) {
            min=time[0];
            pos=0;
            for(j=1;j<f;j++)
                if(time[j]<min) {
                    min=time[j];
                    pos=j;
                }

            frame[pos]=pages[i];
            counter++;
            time[pos]=counter;
            faults++;
        }
    }

    printf("Total Page Faults = %d\n",faults);
}

void optimal() {
    int pages[50], frame[10];
    int n,f,i,j,k,pos,farthest, faults=0,flag;

    printf("\n--- Optimal Page Replacement ---\n");
    printf("Enter number of pages: ");
    scanf("%d",&n);

    printf("Enter page reference string:\n");
    for(i=0;i<n;i++)
        scanf("%d",&pages[i]);

    printf("Enter number of frames: ");
    scanf("%d",&f);

    for(i=0;i<f;i++) frame[i]=-1;

    for(i=0;i<n;i++) {
        if(search(pages[i],frame,f))
            continue;

        pos=-1;
        farthest=i+1;

        for(j=0;j<f;j++) {
            flag=0;
            for(k=i+1;k<n;k++)
                if(frame[j]==pages[k]) {
                    if(k>farthest) {
                        farthest=k;
                        pos=j;
                    }
                    flag=1;
                    break;
                }
            if(!flag) {
                pos=j;
                break;
            }
        }

        if(pos==-1) pos=0;
        frame[pos]=pages[i];
        faults++;
    }

    printf("Total Page Faults = %d\n",faults);
}

int main() {
    int choice;

    do {
        printf("\n--- Page Replacement Menu ---\n");
        printf("1. FIFO\n2. LRU\n3. Optimal\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d",&choice);

        switch(choice) {
            case 1: fifo(); break;
            case 2: lru(); break;
            case 3: optimal(); break;
            case 4: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(choice!=4);

    return 0;
}