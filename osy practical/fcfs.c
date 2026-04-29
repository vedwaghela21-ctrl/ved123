#include <stdio.h>
int main(){
    int n, i, j;
    int pid[10], at[10], bt[10];
    int ct[10], wt[10], tat[10];
    int temp;
    float avg_wt = 0, avg_tat = 0;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    for(i = 0; i < n; i++){
        pid[i] = i + 1;
        printf("\nProcess P%d Arrival Time: ", pid[i]);
        scanf("%d", &at[i]);
        printf("Process P%d Burst Time: ", pid[i]);
        scanf("%d", &bt[i]);
    }
    // Sort processes by Arrival Time (FCFS)
    for(i = 0; i < n - 1; i++){
        for(j = i + 1; j < n; j++){
            if(at[i] > at[j]){
                temp = at[i]; at[i] = at[j]; at[j] = temp;
                temp = bt[i]; bt[i] = bt[j]; bt[j] = temp;
                temp = pid[i]; pid[i] = pid[j]; pid[j] = temp;
            }
        }
    }
    // Completion Time Calculation
    ct[0] = at[0] + bt[0];
    for(i = 1; i < n; i++){
        if(ct[i - 1] < at[i])
            ct[i] = at[i] + bt[i];   // CPU idle case
        else
            ct[i] = ct[i - 1] + bt[i];
    }
    // Turnaround & Waiting Time
    for(i = 0; i < n; i++){
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        avg_wt += wt[i];
        avg_tat += tat[i];
    }
    avg_wt /= n;
    avg_tat /= n;
    printf("\nProcess| AT| BT| CT| WT|TAT|\n");
    for(i = 0; i < n; i++){
        printf("  P%d   | %d | %d | %d | %d | %d |\n",pid[i], at[i], bt[i], ct[i], wt[i], tat[i]);
    }
    printf("\nAverage Waiting Time = %.2f", avg_wt);
    printf("\nAverage Turnaround Time = %.2f\n", avg_tat);
    return 0;
}
