#include <stdio.h>

int main() {
    int bt[20], p[20], wt[20], tat[20], i, j, n, total_wt = 0, total_tat = 0, pos, temp;
    float avg_wt, avg_tat;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("\\nEnter Burst Time:\\n");
    for (i = 0; i < n; i++) {
        printf("P[%d]:", i + 1);
        scanf("%d", &bt[i]);
        p[i] = i + 1; // Assign process ID
    }

    // Sort processes by burst time in ascending order using selection sort
    for (i = 0; i < n; i++) {
        pos = i;
        for (j = i + 1; j < n; j++) {
            if (bt[j] < bt[pos]) {
                pos = j;
            }
        }
        // Swap burst times
        temp = bt[i];
        bt[i] = bt[pos];
        bt[pos] = temp;
        // Swap process IDs
        temp = p[i];
        p[i] = p[pos];
        p[pos] = temp;
    }

    // Calculate waiting time for the first process (always 0)
    wt[0] = 0;
    // Calculate waiting time for subsequent processes
    for (i = 1; i < n; i++) {
        wt[i] = 0;
        for (j = 0; j < i; j++) {
            wt[i] += bt[j];
        }
        total_wt += wt[i];
    }

    // Calculate turnaround time and total turnaround time
    printf("\\nProcess\\t\\tBurst Time\\tWaiting Time\\tTurnaround Time");
    for (i = 0; i < n; i++) {
        tat[i] = bt[i] + wt[i];
        total_tat += tat[i];
        printf("\\nP[%d]\\t\\t%d\\t\\t%d\\t\\t%d", p[i], bt[i], wt[i], tat[i]);
    }

    // Calculate and print average waiting and turnaround times
    avg_wt = (float)total_wt / n;
    avg_tat = (float)total_tat / n;

    printf("\\n\\nAverage Waiting Time = %f", avg_wt);
    printf("\\nAverage Turnaround Time = %f\\n", avg_tat);

    return 0;
}
