#include <stdio.h>
#include <string.h>
#include "../include/scheduler.h"

void sortByArrival(Process processes[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (processes[j].arrival_time > processes[j + 1].arrival_time) {
                Process temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }
}

void fcfs(Process processes[], int n) {
    sortByArrival(processes, n);
    int current_time = 0;
    
    for (int i = 0; i < n; i++) {
        if (current_time < processes[i].arrival_time) {
            current_time = processes[i].arrival_time;
        }
        
        processes[i].start_time = current_time;
        processes[i].completion_time = current_time + processes[i].burst_time;
        current_time = processes[i].completion_time;
    }
}

int findShortestJob(Process processes[], int n, int current_time) {
    int shortest = -1;
    int min_burst = 9999;
    
    for (int i = 0; i < n; i++) {
        if (processes[i].arrival_time <= current_time && 
            !processes[i].is_completed && 
            processes[i].burst_time < min_burst) {
            min_burst = processes[i].burst_time;
            shortest = i;
        }
    }
    return shortest;
}

void sjf(Process processes[], int n) {
    int completed = 0;
    int current_time = 0;
    
    while (completed < n) {
        int shortest = findShortestJob(processes, n, current_time);
        
        if (shortest == -1) {
            current_time++;
            continue;
        }
        
        processes[shortest].start_time = current_time;
        processes[shortest].completion_time = current_time + processes[shortest].burst_time;
        processes[shortest].is_completed = 1;
        current_time = processes[shortest].completion_time;
        completed++;
    }
}

void srtf(Process processes[], int n) {
    int completed = 0;
    int current_time = 0;
    int gantt_chart[1000];
    int gantt_pids[1000];
    int gantt_size = 0;
    
    for (int i = 0; i < n; i++) {
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].first_run = 1;
    }
    
    while (completed < n) {
        int shortest = -1;
        int min_remaining = 9999;
        
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= current_time && 
                !processes[i].is_completed && 
                processes[i].remaining_time < min_remaining) {
                min_remaining = processes[i].remaining_time;
                shortest = i;
            }
        }
        
        if (shortest == -1) {
            current_time++;
            continue;
        }
        
        if (processes[shortest].first_run) {
            processes[shortest].start_time = current_time;
            processes[shortest].first_run = 0;
        }
        
        gantt_chart[gantt_size] = current_time;
        gantt_pids[gantt_size] = processes[shortest].pid;
        gantt_size++;
        
        processes[shortest].remaining_time--;
        current_time++;
        
        if (processes[shortest].remaining_time == 0) {
            processes[shortest].completion_time = current_time;
            processes[shortest].is_completed = 1;
            completed++;
        }
    }
    
    gantt_chart[gantt_size] = current_time;
    displayGanttChart(gantt_chart, gantt_pids, gantt_size);
}

int findHighestPriority(Process processes[], int n, int current_time) {
    int highest = -1;
    int max_priority = -1;
    
    for (int i = 0; i < n; i++) {
        if (processes[i].arrival_time <= current_time && 
            !processes[i].is_completed && 
            processes[i].priority > max_priority) {
            max_priority = processes[i].priority;
            highest = i;
        }
    }
    return highest;
}

void priority_scheduling(Process processes[], int n) {
    int completed = 0;
    int current_time = 0;
    
    while (completed < n) {
        int highest = findHighestPriority(processes, n, current_time);
        
        if (highest == -1) {
            current_time++;
            continue;
        }
        
        processes[highest].start_time = current_time;
        processes[highest].completion_time = current_time + processes[highest].burst_time;
        processes[highest].is_completed = 1;
        current_time = processes[highest].completion_time;
        completed++;
    }
}

void round_robin(Process processes[], int n, int quantum) {
    Queue* readyQueue = createQueue();
    int current_time = 0;
    int completed = 0;
    int gantt_chart[1000];
    int gantt_pids[1000];
    int gantt_size = 0;
    
    for (int i = 0; i < n; i++) {
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].first_run = 1;
    }
    
    int process_index = 0;
    while (process_index < n && processes[process_index].arrival_time <= current_time) {
        enqueue(readyQueue, processes[process_index]);
        process_index++;
    }
    
    while (completed < n || !isEmpty(readyQueue)) {
        if (isEmpty(readyQueue)) {
            current_time++;
            while (process_index < n && processes[process_index].arrival_time <= current_time) {
                enqueue(readyQueue, processes[process_index]);
                process_index++;
            }
            continue;
        }
        
        Process current_process = dequeue(readyQueue);
        
        if (current_process.first_run) {
            for (int i = 0; i < n; i++) {
                if (processes[i].pid == current_process.pid) {
                    processes[i].start_time = current_time;
                    processes[i].first_run = 0;
                    break;
                }
            }
        }
        
        int execution_time = (current_process.remaining_time < quantum) ? 
                           current_process.remaining_time : quantum;
        
        gantt_chart[gantt_size] = current_time;
        gantt_pids[gantt_size] = current_process.pid;
        gantt_size++;
        
        current_process.remaining_time -= execution_time;
        current_time += execution_time;
        
        while (process_index < n && processes[process_index].arrival_time <= current_time) {
            enqueue(readyQueue, processes[process_index]);
            process_index++;
        }
        
        if (current_process.remaining_time == 0) {
            for (int i = 0; i < n; i++) {
                if (processes[i].pid == current_process.pid) {
                    processes[i].completion_time = current_time;
                    processes[i].is_completed = 1;
                    break;
                }
            }
            completed++;
        } else {
            enqueue(readyQueue, current_process);
        }
    }
    
    gantt_chart[gantt_size] = current_time;
    displayGanttChart(gantt_chart, gantt_pids, gantt_size);
    destroyQueue(readyQueue);
}

void calculateMetrics(Process processes[], int n) {
    for (int i = 0; i < n; i++) {
        processes[i].turnaround_time = processes[i].completion_time - processes[i].arrival_time;
        processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
        processes[i].response_time = processes[i].start_time - processes[i].arrival_time;
    }
}

void displayResults(Process processes[], int n, const char* algorithm) {
    printf("\n===== %s SCHEDULING =====\n", algorithm);
    printf("PID\tAT\tBT\tCT\tTAT\tWT\tRT\n");
    printf("--------------------------------------------\n");
    
    float total_tat = 0, total_wt = 0, total_rt = 0;
    
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               processes[i].pid, processes[i].arrival_time, processes[i].burst_time,
               processes[i].completion_time, processes[i].turnaround_time,
               processes[i].waiting_time, processes[i].response_time);
        
        total_tat += processes[i].turnaround_time;
        total_wt += processes[i].waiting_time;
        total_rt += processes[i].response_time;
    }
    
    printf("\nAverage Turnaround Time: %.2f\n", total_tat / n);
    printf("Average Waiting Time: %.2f\n", total_wt / n);
    printf("Average Response Time: %.2f\n", total_rt / n);
}

void displayGanttChart(int gantt_chart[], int gantt_pids[], int gantt_size) {
    printf("\nGantt Chart:\n");
    printf(" ");
    for (int i = 0; i < gantt_size; i++) {
        printf("----");
    }
    printf("\n|");
    
    for (int i = 0; i < gantt_size; i++) {
        printf(" P%d |", gantt_pids[i]);
    }
    printf("\n ");
    
    for (int i = 0; i < gantt_size; i++) {
        printf("----");
    }
    printf("\n");
    
    for (int i = 0; i <= gantt_size; i++) {
        printf("%d", gantt_chart[i]);
        if (i < gantt_size) printf("    ");
    }
    printf("\n\n");
}
