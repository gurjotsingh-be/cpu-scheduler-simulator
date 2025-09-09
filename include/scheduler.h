#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "process.h"

void fcfs(Process processes[], int n);
void sjf(Process processes[], int n);
void srtf(Process processes[], int n);
void priority_scheduling(Process processes[], int n);
void round_robin(Process processes[], int n, int quantum);
void calculateMetrics(Process processes[], int n);
void displayResults(Process processes[], int n, const char* algorithm);
void displayGanttChart(int gantt_chart[], int gantt_pids[], int gantt_size);
void sortByArrival(Process processes[], int n);
int findShortestJob(Process processes[], int n, int current_time);
int findHighestPriority(Process processes[], int n, int current_time);

#endif
