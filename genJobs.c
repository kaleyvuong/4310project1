#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/stat.h>

void generateJobFile(const char* filename, int numJobs) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Could not create file %s\n", filename);
        return;
    }

    for (int i = 1; i <= numJobs; i++) {
        int burst = (rand() % 20) + 1; // Random burst time between 1 and 20
        fprintf(file, "Job%d\n%d\n", i, burst);
    }

    fclose(file);
    printf("Created: %s (%d jobs)\n", filename, numJobs);
}

int main() {
    srand(time(NULL)); // Seed random number generator

    // Create output folders
    system("mkdir jobs\\5jobs");
    system("mkdir jobs\\10jobs");
    system("mkdir jobs\\15jobs");


    int jobCounts[] = {5, 10, 15};
    char* folders[] = {"jobs\\5jobs", "jobs\\10jobs", "jobs\\15jobs"};

    for (int j = 0; j < 3; j++) {
        int numJobs = jobCounts[j];
        char* folder = folders[j];

        printf("\n--- Generating %d-job files ---\n", numJobs);
        for (int trial = 1; trial <= 20; trial++) {
            char filename[300];
            sprintf(filename, "%s/job%d.txt", folder, trial);
            generateJobFile(filename, numJobs);
        }
    }

    printf("\nDone! Generated 60 total files.\n");
    printf("  jobs/5jobs/job1.txt  ... job20.txt\n");
    printf("  jobs/10jobs/job1.txt ... job20.txt\n");
    printf("  jobs/15jobs/job1.txt ... job20.txt\n");

    return 0;
}