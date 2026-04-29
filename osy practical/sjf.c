#include <stdio.h>

int main() {
    int n, time = 0, completed = 0;
    int pid[10], at[10], bt[10], rt[10];
    int ct[10], tat[10], wt[10], st[10];

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("Enter AT BT for P%d: ", pid[i]);
        scanf("%d %d", &at[i], &bt[i]);
        rt[i] = bt[i];
        st[i] = -1;
    }

    printf("\nGantt Chart:\n|");

    while(completed < n) {
        int idx = -1, min = 999;

        // choose process with smallest remaining time
        for(int i = 0; i < n; i++) {
            if(at[i] <= time && rt[i] > 0 && rt[i] < min) {
                min = rt[i];
                idx = i;
            }
        }

        if(idx != -1) {
            if(st[idx] == -1)
                st[idx] = time;

            printf(" P%d |", pid[idx]);

            rt[idx]--;
            time++;

            if(rt[idx] == 0) {
                ct[idx] = time;
                tat[idx] = ct[idx] - at[idx];
                wt[idx] = tat[idx] - bt[idx];
                completed++;
            }
        } else {
            printf(" Idle |");
            time++;
        }
    }

    // timeline
    printf("\n0");
    for(int i = 1; i <= time; i++)
        printf("   %d", i);

    printf("\n\nPID AT BT CT TAT WT RT\n");
    for(int i = 0; i < n; i++) {
        int rt_time = st[i] - at[i];
        printf("P%d  %d  %d  %d  %d  %d  %d\n",
               pid[i], at[i], bt[i], ct[i], tat[i], wt[i], rt_time);
    }

    return 0;
}
