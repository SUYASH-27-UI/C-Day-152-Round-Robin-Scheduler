
#include <stdio.h>

#define MAX 100

typedef struct {
    int id;
    int arrival;
    int burst;
    int remaining;
    int completion;
    int waiting;
    int turnaround;
} Process;

int main() {
    Process p[MAX];
    int n, quantum;
    int time = 0;
    int completed = 0;
    int queue[MAX * MAX];
    int front = 0, rear = 0;
    int added[MAX] = {0};

    printf("Enter number of processes: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid number of processes!\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;

        printf("Enter arrival and burst time for P%d: ", i + 1);
        scanf("%d %d", &p[i].arrival, &p[i].burst);

        if (p[i].arrival < 0 || p[i].burst <= 0) {
            printf("Invalid process values!\n");
            return 1;
        }

        p[i].remaining = p[i].burst;
    }

    printf("Enter time quantum: ");
    scanf("%d", &quantum);

    if (quantum <= 0) {
        printf("Time quantum must be positive!\n");
        return 1;
    }

    while (completed < n) {

        // Add newly arrived processes to the ready queue.
        for (int i = 0; i < n; i++) {
            if (!added[i] && p[i].arrival <= time) {
                queue[rear++] = i;
                added[i] = 1;
            }
        }

        // If queue is empty, move to the next arrival.
        if (front == rear) {
            time++;

            continue;
        }

        int index = queue[front++];

        int run_time =
            p[index].remaining < quantum
            ? p[index].remaining
            : quantum;

        printf("P%d runs from %d to %d\n",
               p[index].id, time, time + run_time);

        time += run_time;
        p[index].remaining -= run_time;

        // Add processes that arrived during execution.
        for (int i = 0; i < n; i++) {
            if (!added[i] && p[i].arrival <= time) {
                queue[rear++] = i;
                added[i] = 1;
            }
        }

        if (p[index].remaining > 0) {
            queue[rear++] = index;
        } else {
            p[index].completion = time;
            completed++;
        }
    }

    double total_waiting = 0;
    double total_turnaround = 0;

    printf("\nProcess\tAT\tBT\tCT\tWT\tTAT\n");

    for (int i = 0; i < n; i++) {

        p[i].turnaround =
            p[i].completion - p[i].arrival;

        p[i].waiting =
            p[i].turnaround - p[i].burst;

        total_waiting += p[i].waiting;
        total_turnaround += p[i].turnaround;

        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].id,
               p[i].arrival,
               p[i].burst,
               p[i].completion,
               p[i].waiting,
               p[i].turnaround);
    }

    printf("\nAverage Waiting Time: %.2f",
           total_waiting / n);

    printf("\nAverage Turnaround Time: %.2f\n",
           total_turnaround / n);

    return 0;
}
