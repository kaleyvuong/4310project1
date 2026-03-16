#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_JOBS 30

void findWaitingTime(char names[][20], int n, int bt[], int wt[], int quantum) 
{ 
    int rem_bt[MAX_JOBS];
    for (int i = 0; i < n; i++) {
        rem_bt[i] = bt[i];
    }

    int t = 0; // Current time

    printf("\n--- Round Robin (Quantum = %d) Execution Order ---\n", quantum);
    printf("%-10s %-15s %-10s %-10s\n", "Processes", "Start Time", "Burst Run", "End Time");

    int remaining = n;
    while (remaining > 0) {
        for (int i = 0; i < n; i++) {
            if (rem_bt[i] > 0) {
                int start = t;
                int burst_run;

                if (rem_bt[i] > quantum) {
                    burst_run = quantum;
                    t += quantum;
                    rem_bt[i] -= quantum;
                } else {
                    burst_run = rem_bt[i];
                    t += rem_bt[i];
                    rem_bt[i] = 0;
                    wt[i] = t - bt[i];
                    remaining--;
                }

                printf("%-10s %-15d %-10d %-10d\n", names[i], start, burst_run, t);
            }
        }
    }
} 
  
// Function to calculate turn around time 
void findTurnAroundTime(int processes[], int n,  
                  int bt[], int wt[], int tat[]) 
{ 
    // calculating turnaround time by adding 
    // bt[i] + wt[i] 
    for (int  i = 0; i < n ; i++) 
        tat[i] = bt[i] + wt[i]; 
} 
  
//Function to calculate average time 
void findavgTime(char names[][20], int n, int bt[], int quantum) 
{ 
    int *wt = (int*)malloc(n * sizeof(int));
    int *tat = (int*)malloc(n * sizeof(int));
    int total_wt = 0, total_tat = 0;

    // zero out wt first
    for (int i = 0; i < n; i++) wt[i] = 0;
  
    findWaitingTime(names, n, bt, wt, quantum); 
    findTurnAroundTime(NULL, n, bt, wt, tat); 
  
    printf("\n%-10s %-12s %-14s %-16s\n", 
           "Processes", "Burst Time", "Waiting Time", "Turnaround Time"); 
  
    for (int i = 0; i < n; i++) { 
        total_wt  += wt[i]; 
        total_tat += tat[i]; 
        printf("%-10s %-12d %-14d %-16d\n", names[i], bt[i], wt[i], tat[i]); 
    } 

    printf("\nAverage waiting time    = %.2f\n", (float)total_wt / n);
    printf("Average turnaround time = %.2f\n",  (float)total_tat / n); 
    free(wt);
    free(tat);
}

typedef struct {
    char name[20];
    int burst_time;
} Process;

int readJobs(const int* job, Process processes[]) {
    char* filename;
    switch (*job) {
        case 1:
            filename = "jobs/5jobs/job1.txt";
            break;
        case 2:
            filename = "jobs/10jobs/job1.txt";
            break;
        case 3:
            filename = "jobs/15jobs/job1.txt";
            break;
        default:
            printf("Invalid job number. Please enter 1, 2, or 3.\n");
            return -1;
    }


    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return -1;
    }

    int count = 0;
    char line[100];

    while (fgets(line, sizeof(line), file) != NULL && count < MAX_JOBS) {
        // Remove newline/whitespace
        line[strcspn(line, "\n")] = 0;
        
        // Skip empty lines
        if (strlen(line) == 0) continue;

        // If line starts with 'J', it's a job name
        if (line[0] == 'J') {
            strcpy(processes[count].name, line);
        }
        // Otherwise it's a burst time
        else {
            processes[count].burst_time = atoi(line);
            count++;  // Only increment after we have both name AND burst time
        }
    }

    fclose(file);
    return count;  // Returns how many jobs were read
}
  
// Driver code 
int main() 
{ 
    Process processes[MAX_JOBS];
    int job;
    printf("Which job do you want to run (1, 2, 3)?\n");
    scanf("%d",&job);

    //Input time slot
    int quantum;
    printf("Enter Time Quantum:");
    scanf("%d", &quantum);

    int numJobs = readJobs(&job, processes);
    if (numJobs < 0) return 1;

    // Extract names and burst times
    char names[MAX_JOBS][20];
    int burst_times[MAX_JOBS];

    for (int i = 0; i < numJobs; i++) {
        strcpy(names[i], processes[i].name);
        burst_times[i] = processes[i].burst_time;
    }

    findavgTime(names, numJobs, burst_times, quantum);
    return 0;
} 