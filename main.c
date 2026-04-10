#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

// ================= STRUCT =================
typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int priority;
    int waiting_time;
    int turnaround_time;
} Process;

// ================= FUNCTION PROTOTYPES =================

// Input & Utility
void input_processes(Process p[], int n);
void print_results(Process p[], int n);
void calculate_averages(Process p[], int n);

// Scheduling Algorithms
void fifo(Process p[], int n);
void sjf(Process p[], int n);
void round_robin(Process p[], int n, int quantum);
void priority_sched(Process p[], int n);

// Process Simulation
void create_processes(Process p[], int n);
void simulate_execution(Process p[], int n);

// ================= MAIN FUNCTION =================
int main() {
    int n, choice, quantum;

    printf("===== CPU Scheduling Simulator =====\n");

    printf("Enter number of processes: ");
    scanf("%d", &n);

    Process original[n];
    Process p[n];

    // Step 1: Input processes ONCE
    input_processes(original, n);

    // Step 2: Create OS processes (fork simulation ONCE)
    create_processes(original, n);

    while(1) {

        // Copy original processes each time (IMPORTANT RESET)
        for(int i = 0; i < n; i++) {
            p[i] = original[i];

            // reset fields before each algorithm run
            p[i].waiting_time = 0;
            p[i].turnaround_time = 0;
            p[i].remaining_time = p[i].burst_time;
        }

        printf("\n\n===== CPU Scheduling Menu =====\n");
        printf("1. FIFO (FCFS)\n");
        printf("2. SJF\n");
        printf("3. Round Robin\n");
        printf("4. Priority Scheduling (Preemptive)\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if(choice == 5) {
            printf("Exiting simulator...\n");
            break;
        }

        // Apply selected algorithm
        switch(choice) {

            case 1:
                fifo(p, n);
                break;

            case 2:
                sjf(p, n);
                break;

            case 3:
                printf("Enter Time Quantum: ");
                scanf("%d", &quantum);
                round_robin(p, n, quantum);
                break;

            case 4:
                priority_sched(p, n);
                break;

            default:
                printf("Invalid choice!\n");
                continue;
        }

        // Show execution simulation
        simulate_execution(p, n);

        // Show results
        print_results(p, n);
        calculate_averages(p, n);
    }

    return 0;
}

void input_processes(Process p[], int n) {
    printf("\n===== Enter Process Details =====\n");

    for(int i = 0; i < n; i++) {
        p[i].pid = i + 1;

        printf("\nProcess %d\n", p[i].pid);

        printf("Arrival Time: ");
        scanf("%d", &p[i].arrival_time);

        printf("Burst Time: ");
        scanf("%d", &p[i].burst_time);

        printf("Priority: ");
        scanf("%d", &p[i].priority);

        // Initialize values
        p[i].remaining_time = p[i].burst_time;
        p[i].waiting_time = 0;
        p[i].turnaround_time = 0;
    }
}

void print_results(Process p[], int n) {
    printf("\n\n===== Scheduling Results =====\n");

    printf("--------------------------------------------------\n");
    printf("PID\tAT\tBT\tPR\tWT\tTAT\n");
    printf("--------------------------------------------------\n");

    for(int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n",
            p[i].pid,
            p[i].arrival_time,
            p[i].burst_time,
            p[i].priority,
            p[i].waiting_time,
            p[i].turnaround_time
        );
    }

    printf("--------------------------------------------------\n");
}

void calculate_averages(Process p[], int n) {
    float total_wt = 0, total_tat = 0;

    for(int i = 0; i < n; i++) {
        total_wt += p[i].waiting_time;
        total_tat += p[i].turnaround_time;
    }

    float avg_wt = total_wt / n;
    float avg_tat = total_tat / n;

    printf("\n===== Performance Metrics =====\n");
    printf("Average Waiting Time     = %.2f\n", avg_wt);
    printf("Average Turnaround Time  = %.2f\n", avg_tat);
}

void fifo(Process p[], int n) {
    int time = 0;

    for(int i = 0; i < n; i++) {

        // If CPU is idle
        if(time < p[i].arrival_time) {
            time = p[i].arrival_time;
        }

        p[i].waiting_time = time - p[i].arrival_time;

        time += p[i].burst_time;

        p[i].turnaround_time =
            p[i].waiting_time + p[i].burst_time;
    }
}

void sjf(Process p[], int n) {
    int completed = 0, time = 0;
    int visited[n];

    for(int i = 0; i < n; i++)
        visited[i] = 0;

    while(completed < n) {
        int idx = -1;
        int min_bt = 99999;

        // Find shortest job available at current time
        for(int i = 0; i < n; i++) {
            if(p[i].arrival_time <= time && !visited[i]) {
                if(p[i].burst_time < min_bt) {
                    min_bt = p[i].burst_time;
                    idx = i;
                }
            }
        }

        if(idx != -1) {
            visited[idx] = 1;

            p[idx].waiting_time = time - p[idx].arrival_time;
            if(p[idx].waiting_time < 0)
                p[idx].waiting_time = 0;

            time += p[idx].burst_time;

            p[idx].turnaround_time =
                p[idx].waiting_time + p[idx].burst_time;

            completed++;
        } else {
            time++; // CPU idle
        }
    }
}

void round_robin(Process p[], int n, int quantum) {
    int time = 0;
    int completed = 0;

    // Initialize remaining time
    for(int i = 0; i < n; i++) {
        p[i].remaining_time = p[i].burst_time;
        p[i].waiting_time = 0;
        p[i].turnaround_time = 0;
    }

    while(completed < n) {
        int done = 1;

        for(int i = 0; i < n; i++) {

            if(p[i].remaining_time > 0 &&
               p[i].arrival_time <= time) {

                done = 0;

                if(p[i].remaining_time > quantum) {
                    time += quantum;
                    p[i].remaining_time -= quantum;
                }
                else {
                    time += p[i].remaining_time;

                    p[i].waiting_time =
                        time - p[i].burst_time - p[i].arrival_time;

                    if(p[i].waiting_time < 0)
                        p[i].waiting_time = 0;

                    p[i].remaining_time = 0;
                    completed++;
                }
            }
        }

        if(done)
            time++; // CPU idle
    }

    // Turnaround time calculation
    for(int i = 0; i < n; i++) {
        p[i].turnaround_time =
            p[i].waiting_time + p[i].burst_time;
    }
}

void priority_sched(Process p[], int n) {
    int time = 0;
    int completed = 0;

    // Initialize remaining time
    for(int i = 0; i < n; i++) {
        p[i].remaining_time = p[i].burst_time;
        p[i].waiting_time = 0;
        p[i].turnaround_time = 0;
    }

    while(completed < n) {
        int idx = -1;
        int best_priority = 99999;

        // Select highest priority process available at current time
        for(int i = 0; i < n; i++) {
            if(p[i].arrival_time <= time && p[i].remaining_time > 0) {
                if(p[i].priority < best_priority) {
                    best_priority = p[i].priority;
                    idx = i;
                }
            }
        }

        if(idx != -1) {
            // Execute for 1 time unit (PREEMPTION)
            p[idx].remaining_time--;
            time++;

            // If process finishes
            if(p[idx].remaining_time == 0) {
                completed++;

                p[idx].turnaround_time =
                    time - p[idx].arrival_time;

                p[idx].waiting_time =
                    p[idx].turnaround_time - p[idx].burst_time;

                if(p[idx].waiting_time < 0)
                    p[idx].waiting_time = 0;
            }
        }
        else {
            // CPU idle
            time++;
        }
    }
}

void create_processes(Process p[], int n) {
    int fd[n][2];  // one pipe per process

    printf("\n===== Creating Processes (fork + pipe) =====\n");

    for(int i = 0; i < n; i++) {

        if(pipe(fd[i]) == -1) {
            printf("Pipe failed!\n");
            exit(1);
        }

        pid_t pid = fork();

        if(pid < 0) {
            printf("Fork failed!\n");
            exit(1);
        }

        // CHILD PROCESS (Job)
        if(pid == 0) {
            close(fd[i][0]); // close read end

            printf("Child Process %d created (PID: %d)\n", i+1, getpid());

            // Send burst time to parent (scheduler)
            write(fd[i][1], &p[i].burst_time, sizeof(int));

            close(fd[i][1]);
            exit(0);
        }

        // PARENT PROCESS (Scheduler)
        else {
            close(fd[i][1]); // close write end

            int burst;
            read(fd[i][0], &burst, sizeof(int));

            printf("Scheduler received Process %d burst time: %d\n",
                   i+1, burst);

            close(fd[i][0]);

            wait(NULL); // wait for child
        }
    }

    printf("All processes created and registered.\n");
}

void simulate_execution(Process p[], int n) {
    printf("\n===== Simulated Execution =====\n");

    int time = 0;
    int completed = 0;
    int done[n];

    for(int i = 0; i < n; i++)
        done[i] = 0;

    printf("Time\tProcess Running\n");

    while(completed < n) {
        int idx = -1;

        // Find next available process (simple FCFS view)
        for(int i = 0; i < n; i++) {
            if(!done[i] && p[i].arrival_time <= time) {
                idx = i;
                break;
            }
        }

        if(idx != -1) {
            printf("%d\tP%d\n", time, p[idx].pid);

            time += p[idx].burst_time;
            done[idx] = 1;
            completed++;
        }
        else {
            printf("%d\tIDLE\n", time);
            time++;
        }
    }

    printf("Execution complete.\n");
}