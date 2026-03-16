#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_JOBS 30
#define NUM_TRIALS 20

void findWaitingTime(char names[][20], int n, int bt[], int wt[], int quantum) 
{ 
    int rem_bt[MAX_JOBS];
    for (int i = 0; i < n; i++) {
        rem_bt[i] = bt[i];
    }

    int t = 0; // Current time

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
void findavgTime(char names[][20], int n, int bt[], int quantum, float* final_tat, float* final_wt) 
{ 
    int *wt = (int*)malloc(n * sizeof(int));
    int *tat = (int*)malloc(n * sizeof(int));
    int total_wt = 0, total_tat = 0;

    // zero out wt first
    for (int i = 0; i < n; i++) wt[i] = 0;
  
    findWaitingTime(names, n, bt, wt, quantum); 
    findTurnAroundTime(NULL, n, bt, wt, tat); 
  
    for (int i = 0; i < n; i++) { 
        total_wt  += wt[i]; 
        total_tat += tat[i]; 
    }

    // Add to final totals for averaging across trials
    *final_wt += (float)total_wt / n;
    *final_tat += (float)total_tat / n;

    free(wt);
    free(tat);
}

typedef struct {
    char name[20];
    int burst_time;
} Process;

int readJobs(const char* filename, Process processes[]) {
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
    float final_wt = 0;
    float final_tat = 0;
    int job;

    printf("Which job do you want to run (5, 10, 15)?\n");
    scanf("%d",&job);

    char* prefix;
    switch (job) {
        case 5:  prefix = "jobs\\5jobs\\";  break;
        case 10: prefix = "jobs\\10jobs\\"; break;
        case 15: prefix = "jobs\\15jobs\\"; break;
        default:
            printf("Invalid. Please enter 5, 10, or 15.\n");
            return -1;
    }

    //Input time slot
    int quantum;
    printf("Enter Time Quantum:");
    scanf("%d", &quantum);


    // Loop through all 20 trials for the selected job count
    for (int i = 1; i <= NUM_TRIALS; i ++) {
        char filename[100];
        sprintf(filename, "%sjob%d.txt", prefix, i);

        int numJobs = readJobs(filename, processes);
        if (numJobs < 0) continue;

        char names[MAX_JOBS][20];
        int burst_times[MAX_JOBS];

        for (int i = 0; i < numJobs; i++) {
            strcpy(names[i], processes[i].name);
            burst_times[i] = processes[i].burst_time;   
        }

        findavgTime(names, numJobs, burst_times, quantum, &final_tat, &final_wt);
    }

    printf("\nResults over %d trials (%d jobs each):\n", NUM_TRIALS, job);
    printf("Average waiting time    = %.2f\n", final_wt  / NUM_TRIALS);
    printf("Average turnaround time = %.2f\n", final_tat / NUM_TRIALS); 

    return 0;
} 