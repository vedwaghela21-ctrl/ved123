#include<stdio.h>

typedef struct{
    int pid;
    int priority;
    int at;
    int bt;
    int ct;
    int tat;
    int wt;
}Process;

void sort_by_at_and_priority(Process p[],int n)
{
    for(int i=0;i<n-1;i++)
    {
        for(int j=0;j<n-i-1;j++)
        {
            if(p[j].at>p[j+1].at || (p[j].at==p[j+1].at && p[j].priority>p[j+1].priority))
            {
                Process temp=p[j];
                p[j]=p[j+1];
                p[j+1]=temp;
            }
        }
    }
}


void calculate_times(Process p[],int n)
{
    int current_time=0;
    for(int i=0;i<n;i++)
    {
        if(p[i].at > current_time)
        {
            current_time=p[i].at;
        }
        p[i].ct = current_time + p[i].bt;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
        current_time += p[i].bt;
    }
}

void print_gantt_chart(Process p[],int n)
{
    printf("GANTT CHART!\n");
    printf("PID\tPr.\tAT\tBT\tCT\tTAT\tWT\n");
    for(int i=0;i<n;i++)
    {
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t\n",p[i].pid,p[i].priority,p[i].at,p[i].bt,p[i].ct,p[i].tat,p[i].wt);
    }
}


int main()
{
    int n;
    printf("Enter the number of processes : ");
    scanf("%d",&n);
    Process p[n];

    for(int i=0;i<n;i++)
    {
        printf("Enter the AT , BT and Priority for process %d : ",i+1);
        p[i].pid=i+1;
        scanf("%d %d %d",&p[i].at,&p[i].bt,&p[i].priority);
    }


    sort_by_at_and_priority(p,n);
    calculate_times(p,n);
    print_gantt_chart(p,n);
    return 0;
}
