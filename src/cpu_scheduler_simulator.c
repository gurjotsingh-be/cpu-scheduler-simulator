#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/scheduler.h"

void resetProcesses(Process original[], Process copy[], int n) {
    for (int i = 0; i < n; i++) {
        copy[i] = original[i];
        copy[i].is_completed = 0;
        copy[i].first_run = 1;
        copy[i].completion_time = 0;
        copy[i].turnaround_time = 0;
        copy[i].waiting_time = 0;
        copy[i].response_time = 0;
        copy[i].start_time = 0;
        copy[i].remaining_time = copy[i].burst_time;
    }
}

void inputProcesses(Process processes[], int n) {
    printf("Enter process details:\n");
    for (int i = 0; i < n; i++) {
        printf("Process %d:\n", i + 1);
        processes[i].pid = i + 1;
        printf("Arrival Time: ");
        scanf("%d", &processes[i].arrival_time);
        printf("Burst Time: ");
        scanf("%d", &processes[i].burst_time);
        printf("Priority (higher number = higher priority): ");
        scanf("%d", &processes[i].priority);
        
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].is_completed = 0;
        processes[i].first_run = 1;
        printf("\n");
    }
}

void displayMenu() {
    printf("\n======= OS SCHEDULER SIMULATION =======\n");
    printf("1. First Come First Serve (FCFS)\n");
    printf("2. Shortest Job First (SJF)\n");
    printf("3. Shortest Remaining Time First (SRTF)\n");
    printf("4. Priority Scheduling\n");
    printf("5. Round Robin (RR)\n");
    printf("6. Compare All Algorithms\n");
    printf("7. Input New Process Set\n");
    printf("8. Exit\n");
    printf("=======================================\n");
    printf("Choose an option: ");
}

void compareAlgorithms(Process original[], int n) {
    Process temp[100];
    
    printf("\n\n===== ALGORITHM COMPARISON =====\n");
    
    resetProcesses(original, temp, n);
    fcfs(temp, n);
    calculateMetrics(temp, n);
    displayResults(temp, n, "FCFS");
    
    resetProcesses(original, temp, n);
    sjf(temp, n);
    calculateMetrics(temp, n);
    displayResults(temp, n, "SJF");
    
    resetProcesses(original, temp, n);
    srtf(temp, n);
    calculateMetrics(temp, n);
    displayResults(temp, n, "SRTF");
    
    resetProcesses(original, temp, n);
    priority_scheduling(temp, n);
    calculateMetrics(temp, n);
    displayResults(temp, n, "PRIORITY");
    
    resetProcesses(original, temp, n);
    printf("\n===== ROUND ROBIN SCHEDULING (Quantum = 2) =====\n");
    round_robin(temp, n, 2);
    calculateMetrics(temp, n);
    displayResults(temp, n, "ROUND ROBIN");
}

int main() {
    Process processes[100];
    Process temp[100];
    int n = 0;
    int choice;
    int quantum;
    
    printf("Welcome to OS Scheduler Simulation!\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);
    
    inputProcesses(processes, n);
    
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                resetProcesses(processes, temp, n);
                fcfs(temp, n);
                calculateMetrics(temp, n);
                displayResults(temp, n, "FCFS");
                break;
                
            case 2:
                resetProcesses(processes, temp, n);
                sjf(temp, n);
                calculateMetrics(temp, n);
                displayResults(temp, n, "SJF");
                break;
                
            case 3:
                resetProcesses(processes, temp, n);
                srtf(temp, n);
                calculateMetrics(temp, n);
                displayResults(temp, n, "SRTF");
                break;
                
            case 4:
                resetProcesses(processes, temp, n);
                priority_scheduling(temp, n);
                calculateMetrics(temp, n);
                displayResults(temp, n, "PRIORITY");
                break;
                
            case 5:
                printf("Enter time quantum: ");
                scanf("%d", &quantum);
                resetProcesses(processes, temp, n);
                round_robin(temp, n, quantum);
                calculateMetrics(temp, n);
                displayResults(temp, n, "ROUND ROBIN");
                break;
                
            case 6:
                compareAlgorithms(processes, n);
                break;
                
            case 7:
                printf("Enter number of processes: ");
                scanf("%d", &n);
                inputProcesses(processes, n);
                break;
                
            case 8:
                printf("Thank you for using OS Scheduler Simulation!\n");
                exit(0);
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
        
        printf("\nPress Enter to continue...");
        getchar();
        getchar();
    }
    
    return 0;
}
