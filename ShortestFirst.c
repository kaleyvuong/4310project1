#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_JOBS 30

void findWaitingTime(int processes[], int n,  
                          int bt[], int wt[]) 
{ 
    // waiting time for first process is 0 
    wt[0] = 0; 
  
    // calculating waiting time 
    for (int  i = 1; i < n ; i++ ) 
        wt[i] =  bt[i-1] + wt[i-1] ; 
} 
  
// Function to calculate turn around time 
void findTurnAroundTime( int processes[], int n,  
                  int bt[], int wt[], int tat[]) 
{ 
    // calculating turnaround time by adding 
    // bt[i] + wt[i] 
    for (int  i = 0; i < n ; i++) 
        tat[i] = bt[i] + wt[i]; 
} 

void sortByBurstTime(int processes[], int n, int bt[]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (bt[j] > bt[j + 1]) {
                // Swap burst times
                int temp_bt = bt[j];
                bt[j] = bt[j + 1];
                bt[j + 1] = temp_bt;

                // Swap process IDs to maintain consistency
                int temp_proc = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp_proc;
            }
        }
    }
}
  
//Function to calculate average time 
void findavgTime( int processes[], int n, int bt[]) 
{ 
    int *wt = (int*)malloc(n * sizeof(int));
    int *tat = (int*)malloc(n * sizeof(int));
    int total_wt = 0, total_tat = 0;
  
    // Sort processes by burst time for SJF
    sortByBurstTime(processes, n, bt);

    //Function to find waiting time of all processes 
    findWaitingTime(processes, n, bt, wt); 
  
    //Function to find turn around time for all processes 
    findTurnAroundTime(processes, n, bt, wt, tat); 
  
    //Display processes along with all details 
    printf("Processes   Burst time   Waiting time   Turn around time\n"); 
  
    // Calculate total waiting time and total turn  
    // around time 
    for (int  i=0; i<n; i++) 
    { 
        total_wt = total_wt + wt[i]; 
        total_tat = total_tat + tat[i]; 
        printf("   %d ",(i+1));
        printf("      %d ", bt[i] );
        printf("             %d",wt[i] );
        printf("             %d\n",tat[i] ); 
    } 
    float s=(float)total_wt / (float)n;
    float t=(float)total_tat / (float)n;
    printf("Average waiting time = %f",s);
    printf("\n");
    printf("Average turn around time = %f ",t); 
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
            filename = "jobs/job1.txt";
            break;
        case 2:
            filename = "jobs/job2.txt";
            break;
        case 3:
            filename = "jobs/job3.txt";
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

    int numJobs = readJobs(&job, processes);
    if (numJobs < 0) return 1;

    int burst_times[MAX_JOBS];
    int proc_ids[MAX_JOBS];

    for (int i = 0; i < numJobs; i++) {
        burst_times[i] = processes[i].burst_time;
        proc_ids[i] = i + 1; // Process IDs start from 1
    }

    findavgTime(proc_ids, numJobs, burst_times);
    return 0;
} 