#include <stdio.h>

/* ================= FCFS ================= */
void fcfs() {
    int n, bt[20], wt[20], tat[20];

    printf("\n--- FCFS Scheduling ---\n");
    printf("Enter number of processes: ");
    scanf("%d",&n);

    for(int i=0;i<n;i++){
        printf("Enter Burst Time for P%d: ",i+1);
        scanf("%d",&bt[i]);
    }

    wt[0]=0;
    for(int i=1;i<n;i++)
        wt[i]=wt[i-1]+bt[i-1];

    printf("\nP\tBT\tWT\tTAT\n");
    for(int i=0;i<n;i++){
        tat[i]=wt[i]+bt[i];
        printf("P%d\t%d\t%d\t%d\n",i+1,bt[i],wt[i],tat[i]);
    }
}

/* ================= SJF ================= */
void sjf() {
    int n, bt[20], wt[20]={0}, tat[20];

    printf("\n--- SJF Scheduling ---\n");
    printf("Enter number of processes: ");
    scanf("%d",&n);

    for(int i=0;i<n;i++){
        printf("Enter Burst Time for P%d: ",i+1);
        scanf("%d",&bt[i]);
    }

    // Sorting Burst Times
    for(int i=0;i<n-1;i++)
        for(int j=i+1;j<n;j++)
            if(bt[i] > bt[j]){
                int temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;
            }

    for(int i=1;i<n;i++)
        wt[i]=wt[i-1]+bt[i-1];

    printf("\nWT\tTAT\n");
    for(int i=0;i<n;i++)
        printf("%d\t%d\n",wt[i],wt[i]+bt[i]);
}

/* ================= Round Robin ================= */
void roundRobin() {
    int n, bt[20], rem[20], wt[20]={0}, tat[20], tq;

    printf("\n--- Round Robin Scheduling ---\n");
    printf("Enter number of processes: ");
    scanf("%d",&n);

    for(int i=0;i<n;i++){
        printf("Enter Burst Time for P%d: ",i+1);
        scanf("%d",&bt[i]);
        rem[i]=bt[i];
    }

    printf("Enter Time Quantum: ");
    scanf("%d",&tq);

    int time=0, done;

    do{
        done=1;
        for(int i=0;i<n;i++){
            if(rem[i]>0){
                done=0;
                if(rem[i]>tq){
                    time+=tq;
                    rem[i]-=tq;
                } else {
                    time+=rem[i];
                    wt[i]=time-bt[i];
                    rem[i]=0;
                }
            }
        }
    }while(!done);

    printf("\nWT\tTAT\n");
    for(int i=0;i<n;i++){
        tat[i]=bt[i]+wt[i];
        printf("%d\t%d\n",wt[i],tat[i]);
    }
}

/* ================= Priority ================= */
void priority() {
    int n, bt[20], pr[20], wt[20]={0}, tat[20];

    printf("\n--- Priority Scheduling ---\n");
    printf("Enter number of processes: ");
    scanf("%d",&n);

    for(int i=0;i<n;i++){
        printf("Enter Burst Time for P%d: ",i+1);
        scanf("%d",&bt[i]);
        printf("Enter Priority for P%d (lower number = higher priority): ",i+1);
        scanf("%d",&pr[i]);
    }

    // Sort by Priority
    for(int i=0;i<n-1;i++)
        for(int j=i+1;j<n;j++)
            if(pr[i] > pr[j]){
                int temp;
                temp = pr[i]; pr[i] = pr[j]; pr[j] = temp;
                temp = bt[i]; bt[i] = bt[j]; bt[j] = temp;
            }

    for(int i=1;i<n;i++)
        wt[i]=wt[i-1]+bt[i-1];

    printf("\nWT\tTAT\n");
    for(int i=0;i<n;i++){
        tat[i]=bt[i]+wt[i];
        printf("%d\t%d\n",wt[i],tat[i]);
    }
}

/* ================= MAIN WITH SWITCH ================= */
int main() {

    int choice;

    printf("\nCPU Scheduling Programs");
    printf("\n1. FCFS");
    printf("\n2. SJF");
    printf("\n3. Round Robin");
    printf("\n4. Priority");
    printf("\nEnter your choice: ");
    scanf("%d",&choice);

    switch(choice){
        case 1:
            fcfs();
            break;
        case 2:
            sjf();
            break;
        case 3:
            roundRobin();
            break;
        case 4:
            priority();
            break;
        default:
            printf("Invalid Choice!");
    }

    return 0;
}