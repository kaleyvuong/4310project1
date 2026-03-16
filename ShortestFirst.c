#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_JOBS 30

void findWaitingTime(int n, int bt[], int wt[]) 
{ 
    // waiting time for first process is 0 
    wt[0] = 0; 
  
    // calculating waiting time 
    for (int  i = 1; i < n ; i++ ) 
        wt[i] =  bt[i-1] + wt[i-1] ; 
} 
  
// Function to calculate turn around time 
void findTurnAroundTime(int n, int bt[], int wt[], int tat[]) 
{ 
    // calculating turnaround time by adding 
    // bt[i] + wt[i] 
    for (int  i = 0; i < n ; i++) 
        tat[i] = bt[i] + wt[i]; 
} 

void sortByBurstTime(char names[][20], int n, int bt[]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (bt[j] > bt[j + 1]) {
                // Swap burst times
                int temp_bt = bt[j];
                bt[j] = bt[j + 1];
                bt[j + 1] = temp_bt;

                // Swap names to keep them aligned
                char temp_name[20];
                strcpy(temp_name, names[j]);
                strcpy(names[j], names[j+1]);
                strcpy(names[j+1], temp_name);
            }
        }
    }
}
  
//Function to calculate average time 
void findavgTime( char names[][20], int n, int bt[]) 
{ 
    int *wt = (int*)malloc(n * sizeof(int));
    int *tat = (int*)malloc(n * sizeof(int));
    int total_wt = 0, total_tat = 0;
  
    // Sort processes by burst time for SJF
    sortByBurstTime(names, n, bt);

    //Function to find waiting time of all processes 
    findWaitingTime(n, bt, wt); 
  
    //Function to find turn around time for all processes 
    findTurnAroundTime(n, bt, wt, tat); 
  
    //Display processes along with all details 
    printf("Processes   Burst time   Waiting time   Turn around time\n"); 
  
    // Calculate total waiting time and total turn  
    // around time 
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

    int numJobs = readJobs(&job, processes);
    if (numJobs < 0) return 1;

    char names[MAX_JOBS][20];
    int burst_times[MAX_JOBS];

    for (int i = 0; i < numJobs; i++) {
        strcpy(names[i], processes[i].name);
        burst_times[i] = processes[i].burst_time;
    }

    findavgTime(names, numJobs, burst_times);
    return 0;
} 